/* Console commands and the frames that arrive on the same text channels. */
#pragma once

/* One line from serial or the BLE terminal: a protocol frame or a command. */
void app_cli_line(char *line);
