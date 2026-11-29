# OnStep Smart Hand Controller 简体中文版

本项目将 OnStep 手控器的简体中文界面和亮星、梅西耶、考德威尔星表的中文名称移植到新版固件。中文星表名称适用于 ESP32、Teensy 4.0 和 Teensy 4.1 使用的完整星表。

`Config.h` 中的 `DISPLAY_LANGUAGE` 默认设为 `L_cn`。将它改为 `L_en` 可使用英文界面和英文星表名称。

ESP32 默认使用立创 OnStep_SHC_Z v1.0.3 的按键接线。按键 `E`、`W`、`F`、`f` 分别接 GPIO 39、35、36、34。上游 ESP32 手控器可将 `Config.h` 中的 `ESP32_KEYPAD_JLC_SHC_Z` 改为 `OFF`。

功能键菜单中的手动移动速率用于调整方向键的移动速度。自动指向速度可在「设置 → 配置 → 自动指向速度」中调整。

设置本地时间时，按 `F` 或 `f` 向前或向后切换时、分、秒，下划线标出当前字段。按 `N` 减小，按 `S` 增大，长按可连续调整。按 `W` 确认，按 `E` 或 Shift 取消。

手控器默认关闭调焦器和旋转器控制。需要使用时，可将 `Config.h` 中对应的 `SHC_FOCUSER` 或 `SHC_ROTATOR` 改为 `ON`，重新编译并刷入手控器。

菜单默认可循环滚动。在末项按 `S` 回到首项，在首项按 `N` 跳到末项。

主菜单中的零位设置包含回零位、重置零位和查看零位状态。回零位发送 `:hC#`，也可从指向目标菜单进入。执行重置前，先将赤道仪移到物理零位。确认页提示将清除指向校准，默认选中取消。选中重置零位后按 `W`，手控器发送 `:hF#`。查看零位状态会读取赤道仪报告的位置状态。

需要在关机后恢复校准模型时，可使用停放和解除停放。停放位置可通过设定停放位修改。

# OnStep Smart Hand Controller
The SHC adds dedicated hand controller functionality to an OnStep or OnStepX telescope controller. 
This firmware is designed to run on ESP32 (recommended) or Teensy3.2 or Teensy4.0 hardware.
It can communicate with OnStep over the ST4 guiding port (which automatically reconfigures itself for synchronous serial communications when it detects an SHC,) a Serial port, or over WiFi/Bluetooth instead if running on an ESP32 (recommended.)

The SHC hardware provides physical buttons that are easy to work by feel in the dark and an OLED display for convenient telescope control. 

The SHC software was initially based on [Charles Lemaire](https://pixelstelescopes.wordpress.com/)'s [TeenAstro fork](https://groups.io/g/TeenAstro/wiki/home).

# Features
You can review the SHC capabilities in its [User Manual](https://onstep.groups.io/g/main/wiki/28605) Wiki.

# Documentation
You can review recommended hardware and flashing instructions in the [Smart Hand Controller](https://groups.io/g/onstep/wiki/Smart-Hand-Controller) Wiki.

# License
The Smart Hand Controller is open source free software, licensed under the GPL.

See [LICENSE.txt](./LICENSE.txt) file.

# Primary Author
[Howard Dutton](http://www.stellarjourney.com), Charles Lemaire, and [Khalid Baheyeldin](https://baheyeldin.com)
