/*

u8g2_selection_list.c

selection list with scroll option

Universal 8bit Graphics Library (https://github.com/olikraus/u8g2/)

Copyright (c) 2016, olikraus@gmail.com
All rights reserved.

Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

* Redistributions of source code must retain the above copyright notice, this list
of conditions and the following disclaimer.

* Redistributions in binary form must reproduce the above copyright notice, this
list of conditions and the following disclaimer in the documentation and/or other
materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#define MY_BORDER_SIZE 1
#include "u8g2_ext_selection.h"
#include "../../locales/Locale.h"

/*
selection list with string line
returns line height
*/
static void drawSelectionList(u8g2_t *u8g2, const u8sl_t &list, u8g2_uint_t y,
                              u8g2_uint_t lineHeight, const char *text)
{
  for (uint8_t i = 0; i < list.visible; i++, y += lineHeight) {
    uint8_t index = list.first_pos + i;
    bool selected = index == list.current_pos;
    const char *line = u8x8_GetStringLineStart(index, text);
    u8g2_DrawUTF8Line(u8g2, MY_BORDER_SIZE, y, u8g2_GetDisplayWidth(u8g2) - 2 * MY_BORDER_SIZE,
                      line, 0, selected);
  }
}


/*
title: 		NULL for no title, valid str for title line. Can contain mutliple lines, separated by '\n'
start_pos: 	default position for the cursor, first line is 1.
sl:			string list (list of strings separated by \n)
returns 0 if user has pressed the home key
returns the selected line if user has pressed the select key
side effects:
u8g2_SetFontDirection(u8g2, 0);
u8g2_SetFontPosBaseline(u8g2);

*/
uint8_t ext_UserInterfaceSelectionList(u8g2_t *u8g2, KeyPad *extPad, const char *title, uint8_t start_pos, const char *sl, bool wrap) {
  if (!sl || !sl[0]) return 0;
  uint8_t total = u8x8_GetStringLineCnt(sl);
  if (total == 0) return 0;

  u8g2_SetFont(u8g2, LF_STANDARD);
  // Chinese glyphs can extend above the Latin capital height used by default.
  #if DISPLAY_LANGUAGE == L_cn
    u8g2_SetFontRefHeightAll(u8g2);
  #endif
  u8g2_SetFontPosBaseline(u8g2);
  int fontHeight = u8g2_GetAscent(u8g2) - u8g2_GetDescent(u8g2);
  int lineHeight = fontHeight + MY_BORDER_SIZE;
  int displayHeight = u8g2_GetDisplayHeight(u8g2);
  uint8_t titleLines = title && title[0] ? u8x8_GetStringLineCnt(title) : 0;
  if (titleLines * lineHeight + 2 + fontHeight > displayHeight) titleLines = 0;
  int listTop = titleLines ? titleLines * lineHeight + 2 : 0;
  uint8_t visible = (displayHeight - listTop + MY_BORDER_SIZE) / lineHeight;
  if (visible > total) visible = total;
  if (visible == 0) visible = 1;
  uint8_t selected = start_pos > 0 ? start_pos - 1 : 0;
  if (selected >= total) selected = total - 1;
  uint8_t first = selected >= visible ? selected - visible + 1 : 0;
  u8sl_t list{};
  list.total = total;
  list.visible = visible;
  list.current_pos = selected;
  list.first_pos = first;
  uint8_t result = 0;
  bool done = false;

  while (!done)
  {
    u8g2_FirstPage(u8g2);
    do
    {
      if (titleLines > 0) {
        u8g2_DrawUTF8Lines(u8g2, 0, u8g2_GetAscent(u8g2), u8g2_GetDisplayWidth(u8g2), lineHeight, title);
        u8g2_DrawHLine(u8g2, 0, listTop - 2, u8g2_GetDisplayWidth(u8g2));
      }
      drawSelectionList(u8g2, list, listTop + u8g2_GetAscent(u8g2), lineHeight, sl);
    } while (u8g2_NextPage(u8g2));

    #ifdef U8G2_REF_MAN_PIC
      break;
    #endif
    for (;;)
    {
      uint8_t event = ext_GetMenuEvent(extPad);
      if (event == U8X8_MSG_GPIO_MENU_NEXT || event == U8X8_MSG_GPIO_MENU_PREV) {
        if (event == U8X8_MSG_GPIO_MENU_NEXT) result = list.current_pos + 1;
        done = true;
        break;
      }
      if (event == U8X8_MSG_GPIO_MENU_DOWN || event == MSG_MENU_DOWN_FAST) {
        if (wrap || list.current_pos + 1 < list.total) u8sl_Next(&list);
        break;
      } else
      if (event == U8X8_MSG_GPIO_MENU_UP || event == MSG_MENU_UP_FAST) {
        if (wrap || list.current_pos > 0) u8sl_Prev(&list);
        break;
      }
    }
  }
  #if DISPLAY_LANGUAGE == L_cn
    u8g2_SetFontRefHeightText(u8g2);
  #endif
  return result;
}
