#include "controllerpak.h"

u16 DecodeControllerPakFontCharacter(u8 character) {
    if ((u8)(character - PAK_FONT_ZERO) < '9' - '0' + 1) {
        return character + ('0' - PAK_FONT_ZERO);
    }
    if ((u8)(character - PAK_FONT_A) < 'Z' - 'A' + 1) {
        return character + ('A' - PAK_FONT_A);
    }
    switch (character) {
    case PAK_FONT_END:
        return 0;
    case PAK_FONT_SPACE:
        return ' ';
    case PAK_FONT_EXCLAMATION:
        return '!';
    case PAK_FONT_QUOTE:
        return '"';
    case PAK_FONT_HASH:
        return '#';
    case PAK_FONT_APOSTROPHE:
        return '\'';
    case PAK_FONT_ASTERISK:
        return '*';
    case PAK_FONT_PLUS:
        return '+';
    case PAK_FONT_COMMA:
        return ',';
    case PAK_FONT_MINUS:
        return '-';
    case PAK_FONT_PERIOD:
        return '.';
    case PAK_FONT_SLASH:
        return '/';
    case PAK_FONT_COLON:
        return ':';
    case PAK_FONT_EQUALS:
        return '=';
    case PAK_FONT_QUESTION:
        return '?';
    case PAK_FONT_AT:
        return '@';
    default:
        return '~';
    }
}
