"""Keep the sample's east IOs as fabric ports without attaching BRAM."""
from fabulous.plugins import hookimpl

FABULOUS_PLUGIN_API = 1


@hookimpl
def fabulous_after_fabric_loaded(api):
    api.fabric.number_of_brams = 0
