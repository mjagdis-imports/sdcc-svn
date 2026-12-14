/* Numeric string escapes specify code units, not UTF-8 source bytes. */
#include <testfwk.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>

#ifdef __SDCC
#pragma std_c2y
#define HAS_C11_LITERALS
#define HAS_TYPEOF_UNQUAL
#define HAS_DELIMITED_ESCAPES
#elif defined(__STDC_VERSION__)
#if __STDC_VERSION__ >= 201112L
#define HAS_C11_LITERALS
#endif
#if __STDC_VERSION__ >= 202311L
#define HAS_TYPEOF_UNQUAL
#endif
#if __STDC_VERSION__ > 202311L
#define HAS_DELIMITED_ESCAPES
#endif
#endif

#if defined(__SDCC_pdk13) || defined(__SDCC_pdk14) || defined(__SDCC_pdk15)
#define SMALL_PDK
#endif

#ifdef HAS_TYPEOF_UNQUAL
#define CHAR16_TYPE typeof_unqual(*u"")
#define CHAR32_TYPE typeof_unqual(*U"")
#else
#define CHAR16_TYPE uint_least16_t
#define CHAR32_TYPE uint_least32_t
#endif

#define CHECK_STRING(actual, expected) \
  do \
    { \
      ASSERT (sizeof (actual) / sizeof ((actual)[0]) == sizeof (expected) / sizeof ((expected)[0])); \
      for (unsigned int i = 0; i < sizeof (expected) / sizeof ((expected)[0]); i++) \
        { \
          ASSERT ((actual)[i] == (expected)[i]); \
        } \
    } \
  while (0)

void
testNumericWideEscapes (void)
{
#if defined(SMALL_PDK)
  /* Keep the original reproducer within the PDK program memory limit. */
  static const CHAR16_TYPE utf16[] = u"\x100";

  ASSERT (utf16[0] == 0x100);
  ASSERT (utf16[1] == 0);
#elif defined(HAS_C11_LITERALS)
  static const CHAR16_TYPE utf16[] = u"\x100\400\x7f\x80\xff\x7ff\x800\xd7ff\xe000\xffff\0X";
  static const CHAR32_TYPE utf32[] = U"\x100\400\x7f\x80\xff\x7ff\x800\xd7ff\xe000\xffff\0X";
  static const CHAR16_TYPE expected[] =
    {0x100, 0x100, 0x7f, 0x80, 0xff, 0x7ff, 0x800, 0xd7ff, 0xe000, 0xffff, 0, 'X', 0};
  static const CHAR16_TYPE surrogates[] = u"\xd800\xdc00";
  static const CHAR16_TYPE expected_surrogates[] = {0xd800, 0xdc00, 0};
  static const CHAR32_TYPE full_width[] = U"\x10000\x10ffff\x110000\x80000000\xffffffff";
  static const CHAR32_TYPE expected_full_width[] = {0x10000, 0x10ffff, 0x110000, 0x80000000, 0xffffffff, 0};
  CHECK_STRING (utf16, expected);
  CHECK_STRING (utf32, expected);
  CHECK_STRING (surrogates, expected_surrogates);
  CHECK_STRING (full_width, expected_full_width);
#endif
}

void
testLocalAndAdjacentLiterals (void)
{
#if defined(HAS_C11_LITERALS) && !defined(SMALL_PDK)
  CHAR16_TYPE local[] = u"A" u"\x100" u"\0" u"B";
  const CHAR16_TYPE *pointer = u"\x100";
  static const CHAR16_TYPE expected_local[] = {'A', 0x100, 0, 'B', 0};
  CHECK_STRING (local, expected_local);
  ASSERT (pointer[0] == 0x100);
  ASSERT (pointer[1] == 0);
#endif
}

void
testUniversalEscapeControls (void)
{
#if defined(HAS_C11_LITERALS) && !defined(SMALL_PDK)
  static const CHAR16_TYPE control16[] = u"A\u0100\u0800\ue000";
  static const CHAR32_TYPE control32[] = U"A\u0100\u0800\ue000";
  static const CHAR16_TYPE expected_control[] = {'A', 0x100, 0x800, 0xe000, 0};
  CHECK_STRING (control16, expected_control);
  CHECK_STRING (control32, expected_control);
#endif
}

void
testWideCharacterPrefix (void)
{
#ifndef SMALL_PDK
  static const wchar_t wide[] = L"\x100\400\x800\0X";
  static const wchar_t expected_wide[] = {0x100, 0x100, 0x800, 0, 'X', 0};
  CHECK_STRING (wide, expected_wide);
#if WCHAR_MAX >= INT32_MAX
  {
    static const wchar_t full_width_wide[] = L"\x80000000\xffffffff";
    static const wchar_t expected_wide_full[] = {(wchar_t)0x80000000, (wchar_t)0xffffffff, 0};
    CHECK_STRING (full_width_wide, expected_wide_full);
  }
#endif
#endif
}

void
testByteStringControls (void)
{
  static const unsigned char ordinary[] = "\x80\xff\377\0X";
  ASSERT (sizeof (ordinary) == 6);
  ASSERT (ordinary[0] == 0x80);
  ASSERT (ordinary[1] == 0xff);
  ASSERT (ordinary[2] == 0xff);
  ASSERT (ordinary[3] == 0);
  ASSERT (ordinary[4] == 'X');
  ASSERT (ordinary[5] == 0);
#ifdef HAS_C11_LITERALS
  ASSERT ((unsigned char)u8"\x80\xff"[0] == 0x80);
  ASSERT ((unsigned char)u8"\x80\xff"[1] == 0xff);
  ASSERT (u8"\x80\xff"[2] == 0);
#endif
}

void
testDelimitedNumericEscapes (void)
{
#if defined(HAS_DELIMITED_ESCAPES) && !defined(SMALL_PDK)
  static const CHAR16_TYPE delimited16[] = u"\x{100}\o{400}\x{ffff}\0X";
  static const CHAR32_TYPE delimited32[] = U"\x{100}\o{400}\x{ffffffff}\0X";
  static const CHAR16_TYPE expected16[] = {0x100, 0x100, 0xffff, 0, 'X', 0};
  static const CHAR32_TYPE expected32[] = {0x100, 0x100, 0xffffffff, 0, 'X', 0};
  CHECK_STRING (delimited16, expected16);
  CHECK_STRING (delimited32, expected32);
#endif
}
