# LCARS Button

A double-width red pill tile for Tessera that runs a selected Home Assistant script.

## Install a test build

1. In Tessera, open **Plugins → Add with a link** and enter this repository's URL.
2. Select a screen and install the plugin. Tessera builds and updates that screen's firmware.
3. In **Layout**, add **LCARS Button**, name it, select a Home Assistant script, and choose **Save & send**.

The GitHub build uses Tessera's Headline font. Use an uppercase label such as **RED ALERT**.

## Use Tungsten Book in a local build

Copy `plugin.tungsten.yaml.example` over `plugin.yaml` in your local plugin folder. Set `file` to the absolute path to your font on the machine that runs the ESPHome build, then rebuild the firmware. The example compiles printable ASCII for the labels.
