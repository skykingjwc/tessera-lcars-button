import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import font, smart_display
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display"]

lcars_button_ns = cg.esphome_ns.namespace("lcars_button")
LcarsButton = lcars_button_ns.class_("LcarsButton", cg.Component)
CONF_LABEL_FONT = "label_font"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(LcarsButton),
        cv.Optional(CONF_LABEL_FONT): cv.use_id(font.Font),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    if CONF_LABEL_FONT in config:
        label_font = await cg.get_variable(config[CONF_LABEL_FONT])
        cg.add(var.set_label_font(label_font.get_lv_font()))
    await smart_display.register_plugin(var, __file__)
