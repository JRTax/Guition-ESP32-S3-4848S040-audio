"""NS4168 speaker: the sounds of the speaker plugin.

The speaker itself is ESPHome's i2s_audio speaker of plugin.yaml, with the feature's id ts_speaker, and the volume is
the template number there. This component builds in every WAV file of sounds/ beside this file, under the file's
name, and plays them on the speaker: from the text "Play sound" of plugin.yaml (a Home Assistant automation) and
from the screen's settings page.

A sound is any WAV file of 16-bit samples, mono or stereo, at any rate: it is made mono at 48 kHz (the speaker's own
rate) here, when the screen is built, so a file needs no preparing beyond being a WAV. The samples go into flash the
way smart_display.sound() puts a file there (plugin API 0.8), from memory instead of from a file, because a
plugin's Python writes nothing. register_plugin() takes the id, version and the screen's texts from the manifest and
translations/ beside this folder.
"""
import re
import struct
from pathlib import Path

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import number, smart_display, speaker, text_sensor
from esphome.const import CONF_ID
from esphome.core import ID, HexInt

DEPENDENCIES = ["smart_display", "speaker", "number", "text_sensor"]

CONF_SPEAKER = "speaker"
CONF_VOLUME = "volume"
CONF_STATUS = "status"

SOUNDS = Path(__file__).parent / "sounds"
RATE = 48000  # the speaker's rate in plugin.yaml
MAX_SECONDS = 10  # one sound
MAX_TOTAL_SECONDS = 30  # all of them: a second of sound is 96 KB of flash, and the 16 MB screen has about 7.7 MB per app

ns4168_speaker_ns = cg.esphome_ns.namespace("ns4168_speaker")
Ns4168Speaker = ns4168_speaker_ns.class_("Ns4168Speaker", cg.Component)


def sound_name(text):
    """What a sound is called: lowercase letters and digits, runs of anything else one `_`. The C++ does the same to
    what it is asked to play, so "Door bell" finds door_bell.wav."""
    return re.sub(r"[^a-z0-9]+", "_", text.lower()).strip("_")


def ffmpeg(file_name):
    """The command that makes a WAV file the build takes of any sound file (not over the file itself)."""
    return f"ffmpeg -i {file_name} -ac 1 -ar 48000 -c:a pcm_s16le {Path(file_name).stem}-new.wav"


def read_mono(file_name):
    """(samples, rate) of a WAV file of sounds/: a list of 16-bit numbers, mono (stereo is averaged), and its rate."""
    data = (SOUNDS / file_name).read_bytes()
    problem = f"{file_name}: a sound is a WAV file of 16-bit samples, mono or stereo. Make one with: {ffmpeg(file_name)}"
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        raise cv.Invalid(problem)
    fmt, pcm, position = None, None, 12
    while position + 8 <= len(data):
        tag, size = data[position : position + 4], struct.unpack_from("<I", data, position + 4)[0]
        body = data[position + 8 : position + 8 + size]
        if tag == b"fmt " and len(body) >= 16:
            fmt = struct.unpack_from("<HHIIHH", body)
            if fmt[0] == 0xFFFE and len(body) >= 26:  # WAVE_FORMAT_EXTENSIBLE: the real format is in the sub-format
                fmt = (struct.unpack_from("<H", body, 24)[0],) + fmt[1:]
        elif tag == b"data":
            pcm = body  # a size that is too large (a streamed file) is cut to what is there
            break
        position += 8 + size + (size & 1)
    if fmt is None or pcm is None or fmt[0] != 1 or fmt[1] not in (1, 2) or fmt[5] != 16:
        raise cv.Invalid(problem)
    channels, rate = fmt[1], fmt[2]
    frame = 2 * channels
    pcm = pcm[: len(pcm) - len(pcm) % frame]
    samples = struct.unpack(f"<{len(pcm) // 2}h", pcm)
    if channels == 2:
        samples = [(left + right) // 2 for left, right in zip(samples[0::2], samples[1::2])]
    else:
        samples = list(samples)
    if rate < 1000:
        raise cv.Invalid(problem)
    return samples, rate


def at_speaker_rate(samples, rate):
    """The samples at 48 kHz: a plain average first when the file is faster, so nothing folds back, then a straight
    line between neighbours. Sounds are short, so this is quick enough."""
    if rate == RATE or not samples:
        return samples
    if rate > RATE:
        width = max(1, round(rate / RATE))
        total = [0]
        for sample in samples:
            total.append(total[-1] + sample)
        count = len(samples)
        samples = [(total[min(count, i + width)] - total[i]) // width for i in range(count)]
    count = len(samples)
    step = rate / RATE
    out = []
    for i in range(int(count * RATE / rate)):
        position = i * step
        j = int(position)
        a = samples[j]
        b = samples[j + 1] if j + 1 < count else a
        out.append(int(a + (b - a) * (position - j)))
    return out


def load_sounds():
    """[(name, samples at 48 kHz mono)] of every WAV file in sounds/, in the order of their names; refuses what does
    not fit with the reason, when the configuration is read."""
    found, seen, total = [], {}, 0.0
    for path in sorted(SOUNDS.glob("*")) if SOUNDS.is_dir() else []:
        if path.suffix.lower() != ".wav":
            continue
        name = sound_name(path.stem)
        if not name:
            raise cv.Invalid(f"{path.name}: the name has no letters or digits")
        if name in seen:
            raise cv.Invalid(f"{path.name} and {seen[name]} are both called '{name}': rename one of them")
        seen[name] = path.name
        samples, rate = read_mono(path.name)
        if not samples:
            raise cv.Invalid(f"{path.name}: this sound is empty")
        seconds = len(samples) / rate
        if seconds > MAX_SECONDS:
            raise cv.Invalid(f"{path.name} lasts {seconds:.1f} s; a sound may take {MAX_SECONDS} s (a second is 96 KB of flash)")
        total += seconds
        found.append((name, at_speaker_rate(samples, rate)))
    if total > MAX_TOTAL_SECONDS:
        raise cv.Invalid(f"The sounds in the sounds folder last {total:.1f} s together; the most is {MAX_TOTAL_SECONDS} s: leave some out")
    return found


def check_sounds(config):
    load_sounds()
    return config


def built_in(owner, name, samples):
    """A tessera::Sound in flash, as smart_display.sound() makes one (the same ids and fields), from samples."""
    pcm = struct.pack(f"<{len(samples)}h", *samples)
    data = cg.progmem_array(ID(f"{owner}_{name}_sound", is_declaration=True, type=cg.uint8), [HexInt(b) for b in pcm])
    return cg.StructInitializer(
        cg.global_ns.namespace("tessera").struct("Sound"),
        ("data", data),
        ("length", len(pcm)),
        ("rate", RATE),
        ("channels", 1),
    )


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(Ns4168Speaker),
            cv.Required(CONF_SPEAKER): cv.use_id(speaker.Speaker),
            cv.Required(CONF_VOLUME): cv.use_id(number.Number),
            cv.Required(CONF_STATUS): cv.use_id(text_sensor.TextSensor),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    check_sounds,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    cg.add(var.set_speaker(await cg.get_variable(config[CONF_SPEAKER])))
    cg.add(var.set_volume(await cg.get_variable(config[CONF_VOLUME])))
    cg.add(var.set_status(await cg.get_variable(config[CONF_STATUS])))
    for name, samples in load_sounds():
        cg.add(var.add_sound(name, built_in(config[CONF_ID], name, samples)))
