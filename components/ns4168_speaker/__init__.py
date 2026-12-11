"""NS4168 speaker: the volume row and the test sound of the speaker plugin.

The speaker itself is ESPHome's i2s_audio speaker of plugin.yaml, with the feature's id ts_speaker. The volume is the template number of plugin.yaml,
which sets the speaker's volume itself. This component shows that number on the screen's settings page, and plays
sounds/test.wav on the speaker from a row there, so the speaker can be tried on the glass.
register_plugin() takes the id, version and the screen's texts from the manifest and translations/ beside this folder.
"""
from pathlib import Path

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import number, smart_display, speaker
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display", "speaker"]

CONF_SPEAKER = "speaker"
CONF_VOLUME = "volume"
TEST = Path(__file__).parent / "sounds" / "test.wav"

ns4168_speaker_ns = cg.esphome_ns.namespace("ns4168_speaker")
Ns4168Speaker = ns4168_speaker_ns.class_("Ns4168Speaker", cg.Component)


def check_test(config):
    smart_display.read_sound(TEST)
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(Ns4168Speaker),
            cv.Required(CONF_SPEAKER): cv.use_id(speaker.Speaker),
            cv.Required(CONF_VOLUME): cv.use_id(number.Number),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    check_test,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    cg.add(var.set_speaker(await cg.get_variable(config[CONF_SPEAKER])))
    cg.add(var.set_volume(await cg.get_variable(config[CONF_VOLUME])))
    cg.add(var.set_test(smart_display.sound(config[CONF_ID], "test", TEST)))
