#ifndef _CUESDKINJECTION_H_
#define _CUESDKINJECTION_H_

#define CUESDK_SDK_VERSION "2.10.91"
#define CUESDK_SERVER_VERSION "1.0.0.1"
#define CUESDK_SDK_PROTOCOL 3
#define CUESDK_SERVER_PROTOCOL 1

#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <stdexcept>
#include <cmath>
#include <map>

#include <OpenRGB/Client.hpp>
#include "CUESDK/include/CUESDK.h"

#include "OpenRGB.h"
#include "mapper.h"

using namespace orgb;

/**
 * - Keys have to be in the same order as given by OpenRGB SDK
 * - Dynamic mapping removed because Terraria initialization crashes
 *   if it takes too much time to load
 */
CorsairLedPosition basicLayout[] = {
    {CLK_Escape,                      0.0, 0.0, 10.0, 10.0},
    {CLK_GraveAccentAndTilde,         15.0, 0.0, 10.0, 10.0},
    {CLK_Tab,                         25.0, 0.0, 15.0, 10.0},
    {CLK_CapsLock,                    35.0, 0.0, 17.0, 10.0},
    {CLK_LeftShift,                   45.0, 0.0, 12.0, 10.0},
    {CLK_LeftCtrl,                    55.0, 0.0, 12.0, 10.0},

    {CLK_1,                           0.0, 10.0, 10.0, 10.0},
    {CLK_NonUsBackslash,              45.0, 12.0, 10.0, 10.0},
    {CLK_LeftGui,                     55.0, 12.0, 12.0, 10.0},

    {CLK_F1,                          0.0, 20.0, 10.0, 10.0},
    {CLK_2,                           15.0, 20.0, 10.0, 10.0},
    {CLK_A,                           25.0, 15.0, 10.0, 10.0},
    {CLK_Q,                           35.0, 17.0, 10.0, 10.0},
    {CLK_W,                           45.0, 22.0, 10.0, 10.0},
    {CLK_LeftAlt,                     55.0, 24.0, 10.0, 10.0},

    {CLK_F2,                          0.0, 30.0, 10.0, 10.0},
    {CLK_3,                           15.0, 30.0, 10.0, 10.0},
    {CLK_Z,                           25.0, 25.0, 10.0, 10.0},
    {CLK_S,                           35.0, 27.0, 10.0, 10.0},
    {CLK_X,                           45.0, 32.0, 10.0, 10.0},

    {CLK_F3,                          0.0, 40.0, 10.0, 10.0},
    {CLK_4,                           15.0, 40.0, 10.0, 10.0},
    {CLK_E,                           25.0, 35.0, 10.0, 10.0},
    {CLK_D,                           35.0, 37.0, 10.0, 10.0},
    {CLK_C,                           45.0, 42.0, 10.0, 10.0},

    {CLK_F4,                          0.0, 50.0, 10.0, 10.0},
    {CLK_5,                           15.0, 50.0, 10.0, 10.0},
    {CLK_R,                           25.0, 45.0, 10.0, 10.0},
    {CLK_F,                           35.0, 47.0, 10.0, 10.0},
    {CLK_V,                           45.0, 52.0, 10.0, 10.0},
    {CLK_Space,                       55.0, 37.0, 10.0, 10.0},

    {CLK_6,                           15.0, 60.0, 10.0, 10.0},
    {CLK_T,                           25.0, 55.0, 10.0, 10.0},
    {CLK_G,                           35.0, 57.0, 10.0, 10.0},
    {CLK_B,                           45.0, 62.0, 10.0, 10.0},
    {CLK_Space,                       55.0, 63.0, 10.0, 10.0},

    {CLK_F5,                          0.0, 65.0, 10.0, 10.0},
    {CLK_7,                           15.0, 70.0, 10.0, 10.0},
    {CLK_Y,                           25.0, 65.0, 10.0, 10.0},
    {CLK_H,                           35.0, 67.0, 10.0, 10.0},
    {CLK_N,                           45.0, 72.0, 10.0, 10.0},
    {CLK_Space,                       55.0, 87.0, 10.0, 10.0},

    {CLK_F6,                          0.0, 75.0, 10.0, 10.0},
    {CLK_8,                           15.0, 80.0, 10.0, 10.0},
    {CLK_U,                           25.0, 75.0, 10.0, 10.0},
    {CLK_J,                           35.0, 77.0, 10.0, 10.0},
    {CLK_SemicolonAndColon,           45.0, 82.0, 10.0, 10.0},

    {CLK_F7,                          0.0, 85.0, 10.0, 10.0},
    {CLK_9,                           15.0, 90.0, 10.0, 10.0},
    {CLK_I,                           25.0, 85.0, 10.0, 10.0},
    {CLK_K,                           35.0, 87.0, 10.0, 10.0},
    {CLK_CommaAndLessThan,            45.0, 92.0, 10.0, 10.0},

    {CLK_F8,                          0.0, 95.0, 10.0, 10.0},
    {CLK_0,                           15.0, 100.0, 10.0, 10.0},
    {CLK_O,                           25.0, 95.0, 10.0, 10.0},
    {CLK_L,                           35.0, 97.0, 10.0, 10.0},
    {CLK_PeriodAndBiggerThan,         45.0, 102.0, 10.0, 10.0},
    {CLK_RightAlt,                    55.0, 100.0, 10.0, 12.0},

    {CLK_F9,                          0.0, 110.0, 10.0, 10.0},
    {CLK_MinusAndUnderscore,          15.0, 110.0, 10.0, 10.0},
    {CLK_P,                           25.0, 105.0, 10.0, 10.0},
    {CLK_M,                           35.0, 107.0, 10.0, 10.0},
    {CLK_SlashAndQuestionMark,        45.0, 112.0, 10.0, 10.0},
    {CLK_LeftGui,                     55.0, 113.0, 10.0, 12.0},

    {CLK_F10,                         0.0, 120.0, 10.0, 10.0},
    {CLK_EqualsAndPlus,               15.0, 120.0, 10.0, 10.0},
    {CLK_BracketRight,                25.0, 115.0, 10.0, 10.0},
    {CLK_ApostropheAndDoubleQuote,    35.0, 117.0, 10.0, 10.0},
    {CLK_Application,                 55.0, 126.0, 10.0, 12.0},

    {CLK_F11,                         0.0, 130.0, 10.0, 10.0},
    {CLK_Backspace,                   15.0, 130.0, 10.0, 20.0},
    {CLK_BracketLeft,                 25.0, 125.0, 10.0, 10.0},
    {CLK_Backslash,                   35.0, 127.0, 10.0, 10.0},
    {CLK_RightShift,                  45.0, 120.0, 10.0, 25.0},

    {CLK_F12,                         0.0, 140.0, 10.0, 10.0},
    {CLK_Enter,                       25.0, 135.0, 20.0, 15.0},
    {CLK_RightCtrl,                   55.0, 138.0, 10.0, 12.0},

    {CLK_PrintScreen,                 0.0, 155.0, 10.0, 10.0},
    {CLK_Insert,                      15.0, 155.0, 10.0, 10.0},
    {CLK_Delete,                      25.0, 155.0, 10.0, 10.0},
    {CLK_LeftArrow,                   55.0, 155.0, 10.0, 10.0},

    {CLK_ScrollLock,                  0.0, 165.0, 10.0, 10.0},
    {CLK_Home,                        15.0, 165.0, 10.0, 10.0},
    {CLK_End,                         25.0, 165.0, 10.0, 10.0},
    {CLK_UpArrow,                     45.0, 165.0, 10.0, 10.0},
    {CLK_DownArrow,                   55.0, 165.0, 10.0, 10.0},

    {CLK_PauseBreak,                  0.0, 175.0, 10.0, 10.0},
    {CLK_PageUp,                      15.0, 175.0, 10.0, 10.0},
    {CLK_PageDown,                    25.0, 175.0, 10.0, 10.0},
    {CLK_RightArrow,                  55.0, 175.0, 10.0, 10.0},

    {CLK_NumLock,                     15.0, 180.0, 10.0, 10.0},
    {CLK_Keypad7,                     25.0, 180.0, 10.0, 10.0},
    {CLK_Keypad4,                     35.0, 180.0, 10.0, 10.0},
    {CLK_Keypad1,                     45.0, 180.0, 10.0, 10.0},
    {CLK_Keypad0,                     55.0, 180.0, 10.0, 20.0},

    {CLK_Logo,                        0.0, 188.0, 10.0, 32.0},
    {CLK_KeypadSlash,                 15.0, 190.0, 10.0, 10.0},
    {CLK_Keypad8,                     25.0, 190.0, 10.0, 10.0},
    {CLK_Keypad5,                     35.0, 190.0, 10.0, 10.0},
    {CLK_Keypad2,                     45.0, 190.0, 10.0, 10.0},

    {CLK_KeypadAsterisk,              15.0, 200.0, 10.0, 10.0},
    {CLK_Keypad9,                     25.0, 200.0, 10.0, 10.0},
    {CLK_Keypad6,                     35.0, 200.0, 10.0, 10.0},
    {CLK_Keypad3,                     45.0, 200.0, 10.0, 10.0},
    {CLK_KeypadComma,                 55.0, 200.0, 10.0, 10.0},

    {CLK_KeypadMinus,                 15.0, 210.0, 10.0, 10.0},
    {CLK_KeypadPlus,                  25.0, 210.0, 20.0, 10.0},
    {CLK_KeypadEnter,                 45.0, 210.0, 20.0, 10.0}
};

#endif