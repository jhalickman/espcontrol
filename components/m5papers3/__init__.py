"""ESPHome display component for the M5Stack PaperS3 (ED047TC1 e-paper via M5Unified)."""

from esphome.components import display
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_FULL_UPDATE_EVERY

CODEOWNERS = ["@jhalickman"]

m5papers3_ns = cg.esphome_ns.namespace("m5papers3")
M5PaperS3Display = m5papers3_ns.class_("M5PaperS3Display", display.Display, cg.PollingComponent)

CONFIG_SCHEMA = display.FULL_DISPLAY_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(M5PaperS3Display),
        cv.Optional(CONF_FULL_UPDATE_EVERY, default=30): cv.positive_int,
    }
).extend(cv.polling_component_schema("never"))


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await display.register_display(var, config)

    if CONF_FULL_UPDATE_EVERY in config:
        cg.add(var.set_full_update_every(config[CONF_FULL_UPDATE_EVERY]))

    # M5Unified provides the M5GFX display abstraction for the ED047TC1 panel.
    cg.add_library("m5stack/M5Unified", None)
