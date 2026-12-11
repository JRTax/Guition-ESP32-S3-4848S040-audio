"""NS4168 speaker: the test sound of the speaker plugin.

The speaker itself is ESPHome's i2s_audio speaker of plugin.yaml, with the feature's id ts_speaker. This component only
plays sounds/test.wav on it from a row of the screen's settings page, so the speaker can be tried on the glass.
register_plugin() takes the id, version and the screen's texts from the manifest and translations/ beside this folder.
"""
from pathlib import Path

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import smart_display, speaker
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display", "speaker"]

CONF_SPEAKER = "speaker"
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
        }
    ).extend(cv.COMPONENT_SCHEMA),
    check_test,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
    cg.add(var.set_speaker(await cg.get_variable(config[CONF_SPEAKER])))
    cg.add(var.set_test(smart_display.sound(config[CONF_ID], "test", TEST)))
