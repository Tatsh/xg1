#include "n64/pak/controllerpak.h"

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

u8 EncodeControllerPakNameGlyph(u16 character) {
    if ((u16)(character - '0') < '9' - '0' + 1) {
        return character + (PAK_FONT_ZERO - '0');
    }
    if ((u16)(character - 'A') < 'Z' - 'A' + 1) {
        return character + (PAK_FONT_A - 'A');
    }
    if ((u16)(character - 'a') < 'z' - 'a' + 1) {
        return character + (PAK_FONT_A - 'a');
    }
    switch (character) {
    case '\0':
        return PAK_FONT_END;
    default:
    case ' ':
        return PAK_FONT_SPACE;
    case '!':
        return PAK_FONT_EXCLAMATION;
    case '"':
        return PAK_FONT_QUOTE;
    case '#':
        return PAK_FONT_HASH;
    case '\'':
        return PAK_FONT_APOSTROPHE;
    case '*':
        return PAK_FONT_ASTERISK;
    case '+':
        return PAK_FONT_PLUS;
    case ',':
        return PAK_FONT_COMMA;
    case '-':
        return PAK_FONT_MINUS;
    case '.':
        return PAK_FONT_PERIOD;
    case '/':
        return PAK_FONT_SLASH;
    case ':':
        return PAK_FONT_COLON;
    case '=':
        return PAK_FONT_EQUALS;
    case '?':
        return PAK_FONT_QUESTION;
    case '@':
        return PAK_FONT_AT;
    }
}
