"""ESPHome touchscreen component for the M5Stack PaperS3 (GT911 via M5Unified)."""

from esphome.components import touchscreen
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@jhalickman"]
DEPENDENCIES = ["touchscreen", "m5papers3"]

m5papers3_touch_ns = cg.esphome_ns.namespace("m5papers3_touch")
M5PaperS3Touchscreen = m5papers3_touch_ns.class_(
    "M5PaperS3Touchscreen", touchscreen.Touchscreen, cg.PollingComponent
)

CONFIG_SCHEMA = touchscreen.TOUCHSCREEN_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(M5PaperS3Touchscreen),
    }
).extend(cv.polling_component_schema("20ms"))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await touchscreen.register_touchscreen(var, config)
