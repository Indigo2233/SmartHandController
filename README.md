# OnStep Smart Hand Controller 简体中文版

本项目将 OnStep 手控器的简体中文界面和亮星、梅西耶、考德威尔星表的中文名称移植到新版固件。中文星表名称适用于 ESP32、Teensy 4.0 和 Teensy 4.1 使用的完整星表。

`Config.h` 中的 `DISPLAY_LANGUAGE` 默认设为 `L_cn`。将它改为 `L_en` 可使用英文界面和英文星表名称。

菜单默认可循环滚动。在末项按 `S` 回到首项，在首项按 `N` 跳到末项。

主菜单和指向目标菜单均可执行回零位。手控器发送 `:hC#`，赤道仪固件负责回零位。校准菜单中的重置零位使用 `:hF#`，确认时会提示清除校准模型。需要在关机后恢复校准模型时，请使用停放和解除停放。停放位置可通过设定停放位修改。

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
