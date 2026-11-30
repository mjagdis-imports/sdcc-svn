/*-------------------------------------------------------------------------
   This program is free software; you can redistribute it and/or modify it
   under the terms of the GNU General Public License as published by the
   Free Software Foundation; either version 2, or (at your option) any
   later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.

   In other words, you are welcome to use, share and improve this program.
   You are forbidden to forbid anyone else to use, share and improve
   what you give them.   Help stamp out software-hoarding!
-------------------------------------------------------------------------*/

#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <vector>
#include <utility>
#include <set>
#include <map>
#include <iostream>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <random>

#include <sys/random.h>
#include <sys/stat.h>

#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <boost/serialization/map.hpp>
#include <boost/serialization/vector.hpp>

#define NUM_OPCODES 256

const char *opcodenames_verilog[NUM_OPCODES] = {
	"OPCODE_TRAP",
	"OPCODE_SUB_XL_DIR",
	"OPCODE_SUB_XL_SPREL",
	"OPCODE_SUB_XL_ZREL",
	"OPCODE_SUB_XL_ZL",
	"OPCODE_SUB_XL_XH",
	"OPCODE_SUB_XL_YL",
	"OPCODE_SUB_XL_YH",
	"OPCODE_NOP",
	"OPCODE_SBC_XL_DIR",
	"OPCODE_SBC_XL_SPREL",
	"OPCODE_SBC_XL_ZREL",
	"OPCODE_SBC_XL_ZL",
	"OPCODE_SBC_XL_XH",
	"OPCODE_SBC_XL_YL",
	"OPCODE_SBC_XL_YH",
	"OPCODE_ADD_XL_IMMD",
	"OPCODE_ADD_XL_DIR",
	"OPCODE_ADD_XL_SPREL",
	"OPCODE_ADD_XL_ZREL",
	"OPCODE_ADD_XL_ZL",
	"OPCODE_ADD_XL_XH",
	"OPCODE_ADD_XL_YL",
	"OPCODE_ADD_XL_YH",
	"OPCODE_ADC_XL_IMMD",
	"OPCODE_ADC_XL_DIR",
	"OPCODE_ADC_XL_SPREL",
	"OPCODE_ADC_XL_ZREL",
	"OPCODE_ADC_XL_ZL",
	"OPCODE_ADC_XL_XH",
	"OPCODE_ADC_XL_YL",
	"OPCODE_ADC_XL_YH",
	"OPCODE_CP_XL_IMMD",
	"OPCODE_CP_XL_DIR",
	"OPCODE_CP_XL_SPREL",
	"OPCODE_CP_XL_ZREL",
	"OPCODE_CP_XL_ZL",
	"OPCODE_CP_XL_XH",
	"OPCODE_CP_XL_YL",
	"OPCODE_CP_XL_YH",
	"OPCODE_OR_XL_IMMD",
	"OPCODE_OR_XL_DIR",
	"OPCODE_OR_XL_SPREL",
	"OPCODE_OR_XL_ZREL",
	"OPCODE_OR_XL_ZL",
	"OPCODE_OR_XL_XH",
	"OPCODE_OR_XL_YL",
	"OPCODE_OR_XL_YH",
	"OPCODE_AND_XL_IMMD",
	"OPCODE_AND_XL_DIR",
	"OPCODE_AND_XL_SPREL",
	"OPCODE_AND_XL_ZREL",
	"OPCODE_AND_XL_ZL",
	"OPCODE_AND_XL_XH",
	"OPCODE_AND_XL_YL",
	"OPCODE_AND_XL_YH",
	"OPCODE_XOR_XL_IMMD",
	"OPCODE_XOR_XL_DIR",
	"OPCODE_XOR_XL_SPREL",
	"OPCODE_XOR_XL_ZREL",
	"OPCODE_XOR_XL_ZL",
	"OPCODE_XOR_XL_XH",
	"OPCODE_XOR_XL_YL",
	"OPCODE_XOR_XL_YH",
	"OPCODE_SRL_DIR",
	"OPCODE_SRL_SPREL",
	"OPCODE_SRL_XL",
	"OPCODE_SRL_YREL",
	"OPCODE_SLL_DIR",
	"OPCODE_SLL_SPREL",
	"OPCODE_SLL_XL",
	"OPCODE_SLL_YREL",
	"OPCODE_RRC_DIR",
	"OPCODE_RRC_SPREL",
	"OPCODE_RRC_XL",
	"OPCODE_RRC_YREL",
	"OPCODE_RLC_DIR",
	"OPCODE_RLC_SPREL",
	"OPCODE_RLC_XL",
	"OPCODE_RLC_YREL",
	"OPCODE_INC_DIR",
	"OPCODE_INC_SPREL",
	"OPCODE_INC_XL",
	"OPCODE_INC_YREL",
	"OPCODE_DEC_DIR",
	"OPCODE_DEC_SPREL",
	"OPCODE_DEC_XL",
	"OPCODE_DEC_YREL",
	"OPCODE_CLR_DIR",
	"OPCODE_CLR_SPREL",
	"OPCODE_CLR_XL",
	"OPCODE_CLR_YREL",
	"OPCODE_TST_DIR",
	"OPCODE_TST_SPREL",
	"OPCODE_TST_XL",
	"OPCODE_TST_YREL",
	"OPCODE_PUSH_DIR",
	"OPCODE_PUSH_SPREL",
	"OPCODE_PUSH_XL",
	"OPCODE_PUSH_YREL",
	"OPCODE_JP_IMMD",
	"OPCODE_JP_Y",
	"OPCODE_CALL_IMMD",
	"OPCODE_CALL_Y",
	"OPCODE_XCHB_XL_MM_0",
	"OPCODE_XCHB_XL_MM_1",
	"OPCODE_XCHB_XL_MM_2",
	"OPCODE_XCHB_XL_MM_3",
	"OPCODE_XCHB_XL_MM_4",
	"OPCODE_XCHB_XL_MM_5",
	"OPCODE_XCHB_XL_MM_6",
	"OPCODE_XCHB_XL_MM_7",
	"OPCODE_LDW_Y_SP",
	"OPCODE_SUBW_Y_DIR",
	"OPCODE_SUBW_Y_SPREL",
	"OPCODE_SUBW_Y_X",
	"OPCODE_LDW_ISPREL_Y",
	"OPCODE_SBCW_Y_DIR",
	"OPCODE_SBCW_Y_SPREL",
	"OPCODE_SBCW_Y_X",
	"OPCODE_ADDW_Y_IMMD",
	"OPCODE_ADDW_Y_DIR",
	"OPCODE_ADDW_Y_SPREL",
	"OPCODE_ADDW_Y_X",
	"OPCODE_ADCW_Y_IMMD",
	"OPCODE_ADCW_Y_DIR",
	"OPCODE_ADCW_Y_SPREL",
	"OPCODE_ADCW_Y_X",
	"OPCODE_LD_XL_IMMD",
	"OPCODE_LD_XL_DIR",
	"OPCODE_LD_XL_SPREL",
	"OPCODE_LD_XL_ZREL",
	"OPCODE_LD_XL_IY",
	"OPCODE_LD_XL_YREL",
	"OPCODE_LD_XL_XH",
	"OPCODE_LD_XL_YL",
	"OPCODE_LD_XL_YH",
	"OPCODE_LD_XL_ZL",
	"OPCODE_LD_XL_ZH",
	"OPCODE_LD_DIR_XL",
	"OPCODE_LD_SPREL_XL",
	"OPCODE_LD_ZREL_XL",
	"OPCODE_LD_IY_XL",
	"OPCODE_LD_YREL_XL",
	"OPCODE_PUSH_IMMD",
	"OPCODE_XCH_XL_SPREL",
	"OPCODE_XCH_XL_IY",
	"OPCODE_XCH_YL_YH",
	"OPCODE_ALTACC4",
	"OPCODE_ROT_XL_IMMD",
	"OPCODE_SRA_XL",
	"OPCODE_DA_XL",
	"OPCODE_BOOL_XL",
	"OPCODE_POP_XL",
	"OPCODE_THRD_XL",
	"OPCODE_CAX_IY_ZL_XL",
	"OPCODE_SWAPOP",
	"OPCODE_ALTACC1",
	"OPCODE_ALTACC2",
	"OPCODE_ALTACC3",
	"OPCODE_CLRW_DIR",
	"OPCODE_CLRW_SPREL",
	"OPCODE_CLRW_ZREL",
	"OPCODE_CLRW_Y",
	"OPCODE_INCW_DIR",
	"OPCODE_INCW_SPREL",
	"OPCODE_INCW_ZREL",
	"OPCODE_INCW_Y",
	"OPCODE_ADCW_DIR",
	"OPCODE_ADCW_SPREL",
	"OPCODE_ADCW_ZREL",
	"OPCODE_ADCW_Y",
	"OPCODE_SBCW_DIR",
	"OPCODE_SBCW_SPREL",
	"OPCODE_SBCW_ZREL",
	"OPCODE_SBCW_Y",
	"OPCODE_PUSHW_DIR",
	"OPCODE_PUSHW_SPREL",
	"OPCODE_PUSHW_ZREL",
	"OPCODE_PUSHW_Y",
	"OPCODE_TSTW_DIR",
	"OPCODE_TSTW_SPREL",
	"OPCODE_TSTW_ZREL",
	"OPCODE_TSTW_Y",
	"OPCODE_MSK_IY_XL_IMMD",
	"OPCODE_MUL_Y",
	"OPCODE_RET",
	"OPCODE_RETI",
	"OPCODE_MAD_X_DIR_YL",
	"OPCODE_MAD_X_SPREL_YL",
	"OPCODE_MAD_X_ZREL_YL",
	"OPCODE_MAD_X_IZ_YL",
	"OPCODE_LDW_Y_IMMD",
	"OPCODE_LDW_Y_DIR",
	"OPCODE_LDW_Y_SPREL",
	"OPCODE_LDW_Y_ZREL",
	"OPCODE_LDW_Y_YREL",
	"OPCODE_LDW_Y_IY",
	"OPCODE_LDW_Y_X",
	"OPCODE_LDW_Y_D",
	"OPCODE_LDW_DIR_Y",
	"OPCODE_LDW_SPREL_Y",
	"OPCODE_LDW_ZREL_Y",
	"OPCODE_LDW_X_Y",
	"OPCODE_LDW_Z_Y",
	"OPCODE_LDW_IY_X",
	"OPCODE_LDW_YREL_X",
	"OPCODE_LDWI_YREL_IZ",
	"OPCODE_JR_D",
	"OPCODE_DNJNZ_YH_D",
	"OPCODE_JRZ_D",
	"OPCODE_JRNZ_D",
	"OPCODE_JRC_D",
	"OPCODE_JRNC_D",
	"OPCODE_JRN_D",
	"OPCODE_JRNN_D",
	"OPCODE_ALTACC5",
	"OPCODE_JRNO_D",
	"OPCODE_JRSGE_D",
	"OPCODE_JRSLT_D",
	"OPCODE_LDW_Y_Z",
	"OPCODE_JRSLE_D",
	"OPCODE_LDW_X_IY",
	"OPCODE_JRLE_D",
	"OPCODE_SRLW_Y",
	"OPCODE_SLLW_Y",
	"OPCODE_RRCW_Y",
	"OPCODE_RLCW_Y",
	"OPCODE_SRAW_Y",
	"OPCODE_SLLW_Y_XL",
	"OPCODE_RRCW_SPREL",
	"OPCODE_RLCW_SPREL",
	"OPCODE_PUSHW_IMMD",
	"OPCODE_POPW_Y",
	"OPCODE_ADDW_SP_D",
	"OPCODE_ADDW_Y_D",
	"OPCODE_XCH_F_SPREL",
	"OPCODE_LDI_YREL_IZ",
	"OPCODE_SEX_Y_XL",
	"OPCODE_ZEX_Y_XL",
	"OPCODE_ORW_Y_IMMD",
	"OPCODE_ORW_Y_DIR",
	"OPCODE_ORW_Y_SPREL",
	"OPCODE_ORW_Y_X",
	"OPCODE_XCHW_X_IY",
	"OPCODE_XCHW_Y_SPREL",
	"OPCODE_INCNW_Y",
	"OPCODE_DECW_SPREL",
	"OPCODE_CPW_Y_IMMD",
	"OPCODE_CAXW_IY_Z_X",
	"OPCODE_NEGW_Y",
	"OPCODE_BOOLW_Y",
	"OPCODE_XORW_Y_IMMD",
	"OPCODE_XORW_Y_DIR",
	"OPCODE_XORW_Y_SPREL",
	"OPCODE_XORW_Y_X",
	};

const char *opcodenames_tex[NUM_OPCODES] = {
	"trap",
	"sub xl, mm",
	"sub xl, (n, sp)",
	"sub xl, (nn, z)",
	"sub xl, zl",
	"sub xl, xh",
	"sub xl, yl",
	"sub xl, yh",
	"",
	"sbc xl, mm",
	"sbc xl, (n, sp)",
	"sbc xl, (nn, z)",
	"sbc xl, zl",
	"sbc xl, xh",
	"sbc xl, yl",
	"sbc xl, yh",

	"add xl, \\#i",
	"add xl, mm",
	"add xl, (n, sp)",
	"add xl, (nn, z)",
	"add xl, zl",
	"add xl, xh",
	"add xl, yl",
	"add xl, yh",
	"adc xl, \\#i",
	"adc xl, mm",
	"adc xl, (n, sp)",
	"adc xl, (nn, z)",
	"adc xl, zl",
	"adc xl, xh",
	"adc xl, yl",
	"adc xl, yh",

	"cp xl, \\#i",
	"cp xl, mm",
	"cp xl, (n, sp)",
	"cp xl, (nn, z)",
	"cp xl, zl",
	"cp xl, xh",
	"cp xl, yl",
	"cp xl, yh",
	"or xl, \\#i",
	"or xl, mm",
	"or xl, (n, sp)",
	"or xl, (nn, z)",
	"or xl, zl",
	"or xl, xh",
	"or xl, yl",
	"or xl, yh",

	"and xl, \\#i",
	"and xl, mm",
	"and xl, (n, sp)",
	"and xl, (nn, z)",
	"and xl, zl",
	"and xl, xh",
	"and xl, yl",
	"and xl, yh",
	"xor xl, \\#i",
	"xor xl, mm",
	"xor xl, (n, sp)",
	"xor xl, (nn, z)",
	"xor xl, zl",
	"xor xl, xh",
	"xor xl, yl",
	"xor xl, yh",

	"srl mm",
	"srl (n, sp)",
	"srl xl",
	"srl (n, y)",
	"sll mm",
	"sll (n, sp)",
	"sll xl",
	"sll (n, y)",
	"rrc mm",
	"rrc (n, sp)",
	"rrc xl",
	"rrc (n, y)",
	"rlc mm",
	"rlc (n, sp)",
	"rlc xl",
	"rlc (n, y)",

	"inc mm",
	"inc (n, sp)",
	"inc xl",
	"inc (n, y)",
	"dec mm",
	"dec (n, sp)",
	"dec xl",
	"dec (n, y)",
	"clr mm",
	"clr (n, sp)",
	"clr xl",
	"clr (n, y)",
	"tst mm",
	"tst (n, sp)",
	"tst xl",
	"tst (n, y)",

	"push mm",
	"push (n, sp)",
	"push xl",
	"push (n, y)",
	"jp \\#ii",
	"jp y",
	"call \\#ii",
	"call y",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw y, sp",
	"subw y, mm",
	"subw y, (n, sp)",
	"subw y, x",
	"ldw ((n,sp)), y",
	"sbcw y, mm",
	"sbcw y, (n, sp)",
	"sbcw y, x",
	"addw y, \\#ii",
	"addw y, mm",
	"addw y, (n, sp)",
	"addw y, x",
	"adcw y, \\#ii",
	"adcw y, mm",
	"adcw y, (n, sp)",
	"adcw y, x",

	"ld xl, \\#i",
	"ld xl, mm",
	"ld xl, (n, sp)",
	"ld xl, (nn, z)",
	"ld xl, (y)",
	"ld xl, (n, y)",
	"ld xl, xh",
	"ld xl, yl",
	"ld xl, yh",
	"ld xl, zl",
	"ld xl, zh",
	"ld mm, xl",
	"ld (n, sp), xl",
	"ld (nn, z), xl",
	"ld (y), xl",
	"ld (n, y), xl",

	"push \\#i",
	"xch xl, (n, sp)",
	"xch xl, (y)",
	"xch yl, yh",
	"altacc4",
	"rot xl, \\#i",
	"sra xl",
	"da xl",
	"bool xl",
	"pop xl",
	"thrd xl",
	"cax (y), zl, xl",
	"swapop",
	"altacc1",
	"altacc2",
	"altacc3",

	"clrw mm",
	"clrw (n, sp)",
	"clrw (nn, z)",
	"clrw y",
	"incw mm",
	"incw (n, sp)",
	"incw (nn, z)",
	"incw y",
	"adcw mm",
	"adcw (n, sp)",
	"adcw (nn, z)",
	"adcw y",
	"sbcw mm",
	"sbcw (n, sp)",
	"sbcw (nn, z)",
	"sbcw y",

	"pushw mm",
	"pushw (n, sp)",
	"pushw (nn, z)",
	"pushw y",
	"tstw mm",
	"tstw (n, sp)",
	"tstw (nn, z)",
	"tstw y",
	"msk (y), xl, \\#i",
	"mul y",
	"ret",
	"reti",
	"mad x, mm, yl",
	"mad x, (n, sp), yl",
	"mad x, (nn, z), yl",
	"mad x, (z), yl",

	"ldw y, \\#ii",
	"ldw y, mm",
	"ldw y, (n, sp)",
	"ldw y, (nn, z)",
	"ldw y, (n, y)",
	"ldw y, (y)",
	"ldw y, x",
	"ldw y, \\#d",
	"ldw mm, y",
	"ldw (n, sp), y",
	"ldw (nn, z), y",
	"ldw x, y",
	"ldw z, y",
	"ldw (y), x",
	"ldw (n, y), x",
	"ldwi (n, y), (z)",

	"jr \\#d",
	"dnjnz yh, \\#d",
	"jrz \\#d",
	"jrnz \\#d",
	"jrc \\#d",
	"jrnc \\#d",
	"jrn \\#d",
	"jrnn \\#d",
	"altacc5",
	"jrno \\#d",
	"jrsge \\#d",
	"jrslt \\#d",
	"ldw y, z",
	"jrsle \\#d",
	"ldw x, (y)",
	"jrle \\#d",

	"srlw y",
	"sllw y",
	"rrcw y",
	"rlcw y",
	"sraw y",
	"sllw y, xl",
	"rrcw (n, sp)",
	"rlcw (n, sp)",
	"pushw \\#ii",
	"popw y",
	"addw sp, \\#d",
	"addw y, \\#d",
	"xch f, (n, sp)",
	"ldi (n, y), (z)",
	"sex y, xl",
	"zex y, xl",

	"orw y, \\#ii",
	"orw y, mm",
	"orw y, (n, sp)",
	"orw y, x",
	"xchw x, (y)",
	"xchw y, (n, sp)",
	"incnw y",
	"decw (n, sp)",
	"cpw y, \\#ii",
	"caxw (y), z, x",
	"negw y",
	"boolw y",
	"xorw y, \\#ii",
	"xorw y, mm",
	"xorw y, (n, sp)",
	"xorw y, x",
	};

const char *opcodenames_swapop_tex[NUM_OPCODES] = {
	"",
	"sub mm, xl",
	"sub (n, sp), xl",
	"sub (nn, z), xl",
	"sub zl, xl",
	"sub xh, xl",
	"sub yl, xl",
	"sub yh, xl",
	"",
	"sbc mm, xl",
	"sbc (n, sp), xl",
	"sbc (nn, z), xl",
	"sbc zl, xl",
	"sbc xh, xl",
	"sbc yl, xl",
	"sbc yh, xl",

	"",
	"add mm, xl",
	"add (n, sp), xl",
	"add (nn, z), xl",
	"add zl, xl",
	"add xh, xl",
	"add yl, xl",
	"add yh, xl",
	"",
	"adc mm, xl",
	"adc (n, sp), xl",
	"adc (nn, z), xl",
	"adc zl, xl",
	"adc xh, xl",
	"adc yl, xl",
	"adc yh, xl",

	"cp \\#i, xl",
	"cp mm, xl",
	"cp (n, sp), xl",
	"cp (nn, z), xl",
	"cp zl, xl",
	"cp xh, xl",
	"cp yl, xl",
	"cp yh, xl",
	"",
	"or mm, xl",
	"or (n, sp), xl",
	"or (nn, z), xl",
	"or zl, xl",
	"or xh, xl",
	"or yl, xl",
	"or yh, xl",

	"",
	"and mm, xl",
	"and (n, sp), xl",
	"and (nn, z), xl",
	"and zl, xl",
	"and xh, xl",
	"and yl, xl",
	"and yh, xl",
	"",
	"xor mm, xl",
	"xor (n, sp), xl",
	"xor (nn, z), xl",
	"xor zl, xl",
	"xor xh, xl",
	"xor yl, xl",
	"xor yh, xl",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw sp, y",
	"subw mm, y",
	"subw (n, sp), y",
	"subw x, y",
	"",
	"sbcw mm, y",
	"sbcw (n, sp), y",
	"sbcw x, y",
	"",
	"addw mm, y",
	"addw (n, sp), y",
	"addw x, y",
	"",
	"adcw mm, y",
	"adcw (n, sp), y",
	"adcw x, y",

	"",
	"",
	"",
	"",
	"",
	"",
	"ld xh, xl",
	"ld yl, xl",
	"ld yh, xl",
	"ld zl, xl",
	"ld zh, xl",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"jro \\#d",
	"",
	"",
	"",
	"jrsgt \\#d",
	"",
	"jrgt \\#d",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"orw mm, y",
	"orw (n, sp), y",
	"orw x, y",
	"",
	"",
	"",
	"",
	"cpw \\#ii, y",
	"",
	"",
	"",
	"",
	"xorw mm, y",
	"xorw (n, sp), y",
	"xorw x, y",
	};

const char *opcodenames_altacc1_tex[NUM_OPCODES] = {
	"",
	"sub xh, mm",
	"sub xh, (n, sp)",
	"sub xh, (nn, z)",
	"sub xh, zl",
	"",
	"sub xh, yl",
	"sub xh, yh",
	"",
	"sbc xh, mm",
	"sbc xh, (n, sp)",
	"sbc xh, (nn, z)",
	"sbc xh, zl",
	"",
	"sbc xh, yl",
	"sbc xh, yh",

	"add xh, \\#i",
	"add xh, mm",
	"add xh, (n, sp)",
	"add xh, (nn, z)",
	"add xh, zl",
	"add xh, xh",
	"add xh, yl",
	"add xh, yh",
	"adc xh, \\#i",
	"adc xh, mm",
	"adc xh, (n, sp)",
	"adc xh, (nn, z)",
	"adc xh, zl",
	"",
	"adc xh, yl",
	"adc xh, yh",

	"cp xh, \\#i",
	"cp xh, mm",
	"cp xh, (n, sp)",
	"cp xh, (nn, z)",
	"cp xh, zl",
	"",
	"cp xh, yl",
	"cp xh, yh",
	"or xh, \\#i",
	"or xh, mm",
	"or xh, (n, sp)",
	"or xh, (nn, z)",
	"or xh, zl",
	"",
	"or xh, yl",
	"or xh, yh",

	"and xh, \\#i",
	"and xh, mm",
	"and xh, (n, sp)",
	"and xh, (nn, z)",
	"and xh, zl",
	"",
	"and xh, yl",
	"and xh, yh",
	"xor xh, \\#i",
	"xor xh, mm",
	"xor xh, (n, sp)",
	"xor xh, (nn, z)",
	"xor xh, zl",
	"",
	"xor xh, yl",
	"xor xh, yh",

	"",
	"",
	"srl xh",
	"",
	"",
	"",
	"sll xh",
	"",
	"",
	"",
	"rrc xh",
	"",
	"",
	"",
	"rlc xh",
	"",

	"",
	"",
	"inc xh",
	"",
	"",
	"",
	"dec xh",
	"",
	"",
	"",
	"clr xh",
	"",
	"",
	"",
	"tst xh",
	"",

	"",
	"",
	"push xh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ld xh, \\#i",
	"ld xh, mm",
	"ld xh, (n, sp)",
	"ld xh, (nn, z)",
	"ld xh, (y)",
	"ld xh, (n, y)",
	"",
	"ld xh, yl",
	"ld xh, yh",
	"ld xh, zl",
	"ld xh, zh",
	"ld mm, xh",
	"ld (n, sp), xh",
	"ld (nn, z), xh",
	"ld (y), xh",
	"ld (n, y), xh",

	"",
	"xch xh, (n, sp)",
	"xch xh, (y)",
	"",
	"",
	"rot xh, \\#i",
	"sra xh",
	"da xh",
	"bool xh",
	"pop xh",
	"thrd xh",
	"cax (y), zl, xh",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"msk (y), xh, \\#i",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"sllw y, xh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"sex y, xh",
	"zex y, xh",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	};

const char *opcodenames_altacc2_tex[NUM_OPCODES] = {
	"",
	"sub yl, mm",
	"sub yl, (n, sp)",
	"sub yl, (nn, z)",
	"sub yl, zl",
	"sub yl, xh",
	"",
	"sub yl, yh",
	"",
	"sbc yl, mm",
	"sbc yl, (n, sp)",
	"sbc yl, (nn, z)",
	"sbc yl, zl",
	"sbc yl, xh",
	"",
	"sbc yl, yh",

	"add yl, \\#i",
	"add yl, mm",
	"add yl, (n, sp)",
	"add yl, (nn, z)",
	"add yl, zl",
	"add yl, xh",
	"",
	"add yl, yh",
	"adc yl, \\#i",
	"adc yl, mm",
	"adc yl, (n, sp)",
	"adc yl, (nn, z)",
	"adc yl, zl",
	"adc yl, xh",
	"",
	"adc yl, yh",

	"cp yl, \\#i",
	"cp yl, mm",
	"cp yl, (n, sp)",
	"cp yl, (nn, z)",
	"cp yl, zl",
	"cp yl, xh",
	"",
	"cp yl, yh",
	"or yl, \\#i",
	"or yl, mm",
	"or yl, (n, sp)",
	"or yl, (nn, z)",
	"or yl, zl",
	"or yl, xh",
	"",
	"or yl, yh",

	"and yl, \\#i",
	"and yl, mm",
	"and yl, (n, sp)",
	"and yl, (nn, z)",
	"and yl, zl",
	"and yl, xh",
	"",
	"and yl, yh",
	"xor yl, \\#i",
	"xor yl, mm",
	"xor yl, (n, sp)",
	"xor yl, (nn, z)",
	"xor yl, zl",
	"xor yl, xh",
	"",
	"xor yl, yh",

	"",
	"",
	"srl yl",
	"",
	"",
	"",
	"sll yl",
	"",
	"",
	"",
	"rrc yl",
	"",
	"",
	"",
	"rlc yl",
	"",

	"",
	"",
	"inc yl",
	"",
	"",
	"",
	"dec yl",
	"",
	"",
	"",
	"clr yl",
	"",
	"",
	"",
	"tst yl",
	"",

	"",
	"",
	"push yl",
	"",
	"",
	"jp z",
	"",
	"call z",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw z, sp",
	"subw z, mm",
	"subw z, (n, sp)",
	"subw z, y",
	"ldw ((n,sp)), z",
	"sbcw z, mm",
	"sbcw z, (n, sp)",
	"sbcw z, y",
	"addw z, \\#ii",
	"addw z, mm",
	"addw z, (n, sp)",
	"addw z, y",
	"adcw z, \\#ii",
	"adcw z, mm",
	"adcw z, (n, sp)",
	"adcw z, y",

	"ld yl, \\#i",
	"ld yl, mm",
	"ld yl, (n, sp)",
	"ld yl, (nn, z)",
	"ld yl, (z)",
	"ld yl, (n, y)",
	"ld yl, xh",
	"",
	"ld yl, yh",
	"ld yl, zl",
	"ld yl, zh",
	"ld mm, yl",
	"ld (n, sp), yl",
	"ld (nn, z), yl",
	"ld (z), yl",
	"",

	"",
	"xch yl, (n, sp)",
	"xch yl, (z)",
	"xch zl, zh",
	"",
	"rot yl, \\#i",
	"sra yl",
	"da yl",
	"bool yl",
	"pop yl",
	"thrd yl",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"clrw z",
	"",
	"",
	"",
	"incw z",
	"",
	"",
	"",
	"adcw z",
	"",
	"",
	"",
	"sbcw z",

	"",
	"",
	"",
	"pushw z",
	"",
	"",
	"",
	"tstw z",
	"msk (z), yl, \\#i",
	"mul z",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw z, \\#ii",
	"ldw z, mm",
	"ldw z, (n, sp)",
	"ldw z, (nn, z)",
	"ldw z, (n, y)",
	"ldw z, (z)",
	"ldw z, x",
	"ldw z, \\#d",
	"ldw mm, z",
	"ldw (n, sp), z",
	"",
	"ldw x, z?",
	"",
	"ldw (z), y",
	"",
	"",

	"",
	"dnjnz zh, \\#d",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"ldw y, (z)",
	"",

	"srlw z",
	"sllw z",
	"rrcw z",
	"rlcw z",
	"sraw z",
	"sllw z, yl",
	"",
	"",
	"",
	"popw z",
	"",
	"addw z, \\#d",
	"",
	"",
	"sex z, yl",
	"zex z, yl",

	"orw z, \\#ii",
	"orw z, mm",
	"orw z, (n, sp)",
	"orw z, x",
	"xchw y, (z)",
	"xchw z, (n, sp)",
	"incnw z",
	"",
	"cpw z, \\#ii",
	"",
	"negw z",
	"boolw z",
	"xorw z, \\#ii",
	"xorw z, mm",
	"xorw z, (n, sp)",
	"xorw z, y",
	};

const char *opcodenames_altacc3_tex[NUM_OPCODES] = {
	"",
	"sub zl, mm",
	"sub zl, (n, sp)",
	"sub zl, (nn, z)",
	"",
	"sub zl, xh",
	"sub zl, yl",
	"sub zl, yh",
	"",
	"sbc zl, mm",
	"sbc zl, (n, sp)",
	"sbc zl, (nn, z)",
	"",
	"sbc zl, xh",
	"sbc zl, yl",
	"sbc zl, yh",

	"add zl, \\#i",
	"add zl, mm",
	"add zl, (n, sp)",
	"add zl, (nn, z)",
	"",
	"add zl, xh",
	"add zl, yl",
	"add zl, yh",
	"adc zl, \\#i",
	"adc zl, mm",
	"adc zl, (n, sp)",
	"adc zl, (nn, z)",
	"",
	"adc zl, xh",
	"adc zl, yl",
	"adc zl, yh",

	"cp zl, \\#i",
	"cp zl, mm",
	"cp zl, (n, sp)",
	"cp zl, (nn, z)",
	"",
	"cp zl, xh",
	"cp zl, yl",
	"cp zl, yh",
	"or zl, \\#i",
	"or zl, mm",
	"or zl, (n, sp)",
	"or zl, (nn, z)",
	"",
	"or zl, xh",
	"or zl, yl",
	"or zl, yh",

	"and zl, \\#i",
	"and zl, mm",
	"and zl, (n, sp)",
	"and zl, (nn, z)",
	"",
	"and zl, xh",
	"and zl, yl",
	"and zl, yh",
	"xor zl, \\#i",
	"xor zl, mm",
	"xor zl, (n, sp)",
	"xor zl, (nn, z)",
	"",
	"xor zl, xh",
	"xor zl, yl",
	"xor zl, yh",

	"",
	"",
	"srl zl",
	"",
	"",
	"",
	"sll zl",
	"",
	"",
	"",
	"rrc zl",
	"",
	"",
	"",
	"rlc zl",
	"",

	"",
	"",
	"inc zl",
	"",
	"",
	"",
	"dec zl",
	"",
	"",
	"",
	"clr zl",
	"",
	"",
	"",
	"tst zl",
	"",

	"",
	"",
	"push zl",
	"",
	"",
	"jp x",
	"",
	"call x",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw x, sp",
	"subw x, mm",
	"subw x, (n, sp)",
	"subw x, z",
	"ldw ((n,sp)), x",
	"sbcw x, mm",
	"sbcw x, (n, sp)",
	"sbcw x, z",
	"addw x, \\#ii",
	"addw x, mm",
	"addw x, (n, sp)",
	"addw x, z",
	"adcw x, \\#ii",
	"adcw x, mm",
	"adcw x, (n, sp)",
	"adcw x, z",

	"ld zl, \\#i",
	"ld zl, mm",
	"ld zl, (n, sp)",
	"ld zl, (nn, z)",
	"ld zl, (x)",
	"ld zl, (n, y)",
	"ld zl, xh",
	"",
	"ld zl, yh",
	"ld zl, zl",
	"ld zl, zh",
	"ld mm, zl",
	"ld (n, sp), zl",
	"",
	"ld (x), zl",
	"ld (n, y), zl",

	"",
	"xch zl, (n, sp)",
	"xch zl, (y)",
	"xch xl, xh",
	"altacc4",
	"rot zl, \\#i",
	"sra zl",
	"da zl",
	"bool zl",
	"pop zl",
	"thrd zl",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"clrw x",
	"",
	"",
	"",
	"incw z",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"sbcw z",

	"",
	"",
	"",
	"pushw x",
	"",
	"",
	"",
	"tstw x",
	"msk (x), zl, \\#i",
	"mul x",
	"",
	"",
	"",
	"",
	"",
	"",

	"ldw x, \\#ii",
	"ldw x, mm",
	"ldw x, (n, sp)",
	"ldw x, (nn, z)",
	"ldw x, (n, y)",
	"ldw x, (x)",
	"",
	"ldw x, \\#d",
	"ldw mm, x",
	"ldw (n, sp), x",
	"ldw (nn, z), x",
	"",
	"",
	"ldw (x), z",
	"ldw (n, y), z",
	"",

	"",
	"dnjnz xh, \\#d",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"ldw z, (x)",
	"",

	"srlw x",
	"sllw x",
	"rrcw x",
	"rlcw x",
	"sraw x",
	"sllw x, zl",
	"",
	"",
	"",
	"popw x",
	"",
	"addw x, \\#d",
	"",
	"",
	"sex x, zl",
	"zex x, zl",

	"orw x, \\#ii",
	"orw x, mm",
	"orw x, (n, sp)",
	"orw x, x",
	"xchw z, (x)",
	"xchw x, (n, sp)",
	"incnw x",
	"",
	"cpw x, \\#ii",
	"",
	"negw x",
	"boolw x",
	"xorw x, \\#ii",
	"xorw x, mm",
	"xorw x, (n, sp)",
	"xorw x, z",
	};

const char *opcodenames_altacc4_tex[NUM_OPCODES] = {
	"",
	"sub yh, mm",
	"sub yh, (n, sp)",
	"sub yh, (nn, z)",
	"sub yh, zl",
	"sub yh, xh",
	"sub yh, yl",
	"",
	"",
	"sbc yh, mm",
	"sbc yh, (n, sp)",
	"sbc yh, (nn, z)",
	"sbc yh, zl",
	"sbc yh, xh",
	"sbc yh, yl",
	"",

	"add yh, \\#i",
	"add yh, mm",
	"add yh, (n, sp)",
	"add yh, (nn, z)",
	"add yh, zl",
	"add yh, xh",
	"add yh, yl",
	"",
	"adc yh, \\#i",
	"adc yh, mm",
	"adc yh, (n, sp)",
	"adc yh, (nn, z)",
	"adc yh, zl",
	"adc yh, xh",
	"adc yh, yl",
	"",

	"cp yh, \\#i",
	"cp yh, mm",
	"cp yh, (n, sp)",
	"cp yh, (nn, z)",
	"cp yh, zl",
	"cp yh, xh",
	"cp yh, yl",
	"",
	"or yh, \\#i",
	"or yh, mm",
	"or yh, (n, sp)",
	"or yh, (nn, z)",
	"or yh, zl",
	"or yh, xh",
	"or yh, yl",
	"",

	"and yh, \\#i",
	"and yh, mm",
	"and yh, (n, sp)",
	"and yh, (nn, z)",
	"and yh, zl",
	"and yh, xh",
	"and yh, yl",
	"",
	"xor yh, \\#i",
	"xor yh, mm",
	"xor yh, (n, sp)",
	"xor yh, (nn, z)",
	"xor yh, zl",
	"xor yh, xh",
	"xor yh, yl",
	"",

	"",
	"",
	"srl yh",
	"",
	"",
	"",
	"sll yh",
	"",
	"",
	"",
	"rrc yh",
	"",
	"",
	"",
	"rlc yh",
	"",

	"",
	"",
	"inc yh",
	"",
	"",
	"",
	"dec yh",
	"",
	"",
	"",
	"clr yh",
	"",
	"",
	"",
	"tst yh",
	"",

	"",
	"",
	"push yh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"ld yh, \\#i",
	"ld yh, mm",
	"ld yh, (n, sp)",
	"ld yh, (nn, z)",
	"ld yh, (y)",
	"ld yh, (n, y)",
	"ld yh, xh",
	"ld yh, yl",
	"",
	"ld yh, zl",
	"ld yh, zh",
	"ld mm, yh",
	"ld (n, sp), yh",
	"ld (nn, z), yh",
	"ld (y), yh",
	"ld (n, y), yh",

	"",
	"xch yh, (n, sp)",
	"xch yh, (z)",
	"",
	"",
	"rot yh, \\#i",
	"sra yh",
	"da yh",
	"bool yh",
	"pop yh",
	"thrd yh",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"msk (z), yh, \\#i",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"sllw z, yh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"sex z, yh",
	"zex z, yh",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	};

const char *opcodenames_altacc5_tex[NUM_OPCODES] = {
	"",
	"sub zh, mm",
	"sub zh, (n, sp)",
	"sub zh, (nn, z)",
	"sub zh, zl",
	"sub zh, xh",
	"sub zh, yl",
	"sub zh, yh",
	"",
	"sbc zh, mm",
	"sbc zh, (n, sp)",
	"sbc zh, (nn, z)",
	"sbc zh, zl",
	"sbc zh, xh",
	"sbc zh, yl",
	"sbc zh, yh",

	"add zh, \\#i",
	"add zh, mm",
	"add zh, (n, sp)",
	"add zh, (nn, z)",
	"add zh, zl",
	"add zh, xh",
	"add zh, yl",
	"add zh, yh",
	"adc zh, \\#i",
	"adc zh, mm",
	"adc zh, (n, sp)",
	"adc zh, (nn, z)",
	"adc zh, zl",
	"adc zh, xh",
	"adc zh, yl",
	"adc zh, yh",

	"cp zh, \\#i",
	"cp zh, mm",
	"cp zh, (n, sp)",
	"cp zh, (nn, z)",
	"cp zh, zl",
	"cp zh, xh",
	"cp zh, yl",
	"cp zh, yh",
	"or zh, \\#i",
	"or zh, mm",
	"or zh, (n, sp)",
	"or zh, (nn, z)",
	"or zh, zl",
	"or zh, xh",
	"or zh, yl",
	"or zh, yh",

	"and zh, \\#i",
	"and zh, mm",
	"and zh, (n, sp)",
	"and zh, (nn, z)",
	"and zh, zl",
	"and zh, xh",
	"and zh, yl",
	"and zh, yh",
	"xor zh, \\#i",
	"xor zh, mm",
	"xor zh, (n, sp)",
	"xor zh, (nn, z)",
	"xor zh, zl",
	"xor zh, xh",
	"xor zh, yl",
	"xor zh, yh",

	"",
	"",
	"srl zh",
	"",
	"",
	"",
	"sll zh",
	"",
	"",
	"",
	"rrc zh",
	"",
	"",
	"",
	"rlc zh",
	"",

	"",
	"",
	"inc zh",
	"",
	"",
	"",
	"dec zh",
	"",
	"",
	"",
	"clr zh",
	"",
	"",
	"",
	"tst zh",
	"",

	"",
	"",
	"push zh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"subw y, z",
	"",
	"",
	"",
	"sbcw y, z",
	"",
	"",
	"",
	"addw y, z",
	"",
	"",
	"",
	"adcw y, z",

	"ld zh, \\#i",
	"ld zh, mm",
	"ld zh, (n, sp)",
	"ld zh, (nn, z)",
	"ld zh, (y)",
	"ld zh, (n, y)",
	"ld zh, xh",
	"ld zh, yl",
	"ld zh, yh",
	"ld zh, zl",
	"",
	"ld mm, zh",
	"ld (n, sp), zh",
	"",
	"ld (y), zh",
	"ld (n, y), zh",

	"",
	"xch zh, (n, sp)",
	"xch zh, (y)",
	"",
	"",
	"rot zh, \\#i",
	"sra zh",
	"da zh",
	"bool zh",
	"pop zh",
	"thrd zh",
	"cax (y), zl, zh",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"msk (y), zh, \\#i",
	"",
	"",
	"",
	"",
	"",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"ldw (y), z",
	"",
	"",

	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"ldw z, (y)",
	"",

	"",
	"",
	"",
	"",
	"",
	"sllw y, zh",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"sex y, zh",
	"zex y, zh",

	"",
	"",
	"",
	"orw y, z",
	"xchw z, (y)",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"xorw y, z",
	};

struct {int bytes; int cycles; const char *prefixes; int f8l; const char *macro; const char *name;} opcodenames_ucsim[NUM_OPCODES] = {
	{1, 0, "PN", 1, "TRAP", "trap"},

	{3, 3, "PA", 2, "SUB_M", "sub %a,'a16_8'" },	
	{2, 2, "PA", 2, "SUB_NSP", "sub %a,('nsp_8')" },
	{3, 3, "PA", 2, "SUB_NNZ","sub %a,('nnz_8')" },
	{1, 1, "PA", 2, "SUB_ZL","sub %a,zl" },
	{1, 1, "PA", 2, "SUB_XH","sub %a,xh" },
	{1, 1, "PA", 2, "SUB_YL","sub %a,yl" },
	{1, 1, "PA", 2, "SUB_YH","sub %a,yh" },

	{0, 0, "PN", 0, "", ""},

	{3, 3, "PA", 2, "SBC_M", "sbc %a,'a16_8'" },
	{2, 2, "PA", 2, "SBC_NSP", "sbc %a,('nsp_8')" },
	{3, 3, "PA", 2, "SBC_NNZ", "sbc %a,('nnz_8')" },
	{1, 1, "PA", 2, "SBC_ZL", "sbc %a,zl" },
	{1, 1, "PA", 2, "SBC_XH", "sbc %a,xh" },
	{1, 1, "PA", 2, "SBC_YL", "sbc %a,yl" },
	{1, 1, "PA", 2, "SBC_YH", "sbc %a,yh" },
  
	{2, 1, "PD", 1, "ADD_I", "add %a,#'i8'" },
	{3, 3, "PA", 1, "ADD_M", "add %a,'a16_8'" },
	{2, 2, "PA", 1, "ADD_NSP", "add %a,('nsp_8')" },
	{3, 3, "PA", 1, "ADD_NNZ", "add %a,('nnz_8')" },
	{1, 1, "PA", 1, "ADD_ZL", "add %a,zl" },
	{1, 1, "PA", 1, "ADD_XH", "add %a,xh" },
	{1, 1, "PA", 1, "ADD_YL", "add %a,yl" },
	{1, 1, "PA", 1, "ADD_YH", "add %a,yh" },

	{2, 1, "PD", 1, "ADC_I", "adc %a,#'i8'" },
	{3, 3, "PA", 1, "ADC_M", "adc %a,'a16_8'" },
	{2, 2, "PA", 1, "ADC_NSP", "adc %a,('nsp_8')" },
	{3, 3, "PA", 1, "ADC_NNZ", "adc %a,('nnz_8')" },
	{1, 1, "PA", 1, "ADC_ZL", "adc %a,zl" },
	{1, 1, "PA", 1, "ADC_XH", "adc %a,xh" },
	{1, 1, "PA", 1, "ADC_YL", "adc %a,yl" },
	{1, 1, "PA", 1, "ADC_YH", "adc %a,yh" },
      
	{2, 1, "PD", 2, "CP_I", "cp %a,#'i8'" },
	{3, 3, "PA", 2, "CP_M", "cp %a,'a16_8'" },
	{2, 2, "PA", 2, "CP_NSP", "cp %a,('nsp_8')" },
	{3, 3, "PA", 2, "CP_NNZ", "cp %a,('nnz_8')" },
	{1, 1, "PA", 2, "CP_ZL", "cp %a,zl" },
	{1, 1, "PA", 2, "CP_XH", "cp %a,xh" },
	{1, 1, "PA", 2, "CP_YL", "cp %a,yl" },
	{1, 1, "PA", 2, "CP_YH", "cp %a,yh" },

	{2, 1, "PD", 1, "OR_I", "or %a,#'i8'" },
	{3, 3, "PA", 1, "OR_M", "or %a,'a16_8'" },
	{2, 2, "PA", 1, "OR_NSP", "or %a,('nsp_8')" },
	{3, 3, "PA", 1, "OR_NNZ", "or %a,('nnz_8')" },
	{1, 1, "PA", 1, "OR_ZL", "or %a,zl" },
	{1, 1, "PA", 1, "OR_XH", "or %a,xh" },
	{1, 1, "PA", 1, "OR_YL", "or %a,yl" },
	{1, 1, "PA", 1, "OR_YH", "or %a,yh" },
    
	{2, 1, "PD", 1, "AND_I", "and %a,#'i8'" },
	{3, 3, "PA", 1, "AND_M", "and %a,'a16_8'" },
	{2, 2, "PA", 1, "AND_NSP", "and %a,('nsp_8')" },
	{3, 3, "PA", 1, "AND_NNZ", "and %a,('nnz_8')" },
	{1, 1, "PA", 1, "AND_ZL", "and %a,zl" },
	{1, 1, "PA", 1, "AND_XH", "and %a,xh" },
	{1, 1, "PA", 1, "AND_YL", "and %a,yl" },
	{1, 1, "PA", 1, "AND_YH", "and %a,yh" },

	{2, 1, "PD", 1, "XOR_I", "xor %a,#'i8'" },
	{3, 3, "PA", 1, "XOR_M", "xor %a,'a16_8'" },
	{2, 2, "PA", 1, "XOR_NSP", "xor %a,('nsp_8')" },
	{3, 3, "PA", 1, "XOR_NNZ", "xor %a,('nnz_8')" },
	{1, 1, "PA", 1, "XOR_ZL", "xor %a,zl" },
	{1, 1, "PA", 1, "XOR_XH", "xor %a,xh" },
	{1, 1, "PA", 1, "XOR_YL", "xor %a,yl" },
	{1, 1, "PA", 1, "XOR_YH", "xor %a,yh" },

	{3, 3, "PN", 1, "SRL_M", "srl 'a16_8'" },
	{2, 2, "PN", 1, "SRL_NSP", "srl ('nsp_8')" },
	{1, 1, "PD", 1, "SRL_A", "srl %a" },
	{2, 2, "PN", 0,"SRL_NY", "srl ('ny_8')" },
	{3, 3, "PN", 1, "SLL_M", "sll 'a16_8'" },
	{2, 2, "PN", 1, "SLL_NSP", "sll ('nsp_8')" },
	{1, 1, "PD", 1, "SLL_A", "sll %a" },
	{2, 2, "PN", 0,"SLL_NY", "sll ('ny_8')" },
	{3, 3, "PN", 1, "RRC_M", "rrc 'a16_8'" },
	{2, 2, "PN", 1, "RRC_NSP", "rrc ('nsp_8')" },
	{1, 1, "PD", 1, "RRC_A", "rrc %a" },
	{2, 2, "PN", 0,"RRC_NY", "rrc ('ny_8')" },
	{3, 3, "PN", 1, "RLC_M", "rlc 'a16_8'" },
	{2, 2, "PN", 1, "RLC_NSP", "rlc ('nsp_8')" },
	{1, 1, "PD", 1, "RLC_A", "rlc %a" },
	{2, 2, "PN", 0,"RLC_NY", "rlc ('ny_8')" },

	{3, 3, "PN", 1, "INC_M", "inc 'a16_8'" },
	{2, 2, "PN", 1, "INC_NSP", "inc ('nsp_8')" },
	{1, 1, "PD", 1, "INC_A", "inc %a" },
	{2, 2, "PN", 0,"INC_NY", "inc ('ny_8')" },
	{3, 3, "PN", 1, "DEC_M", "dec 'a16_8'" },
	{2, 2, "PN", 1, "DEC_NSP", "dec ('nsp_8')" },
	{1, 1, "PD", 1, "DEC_A", "dec %a" },
	{2, 2, "PN", 0,"DEC_NY", "dec ('ny_8')" },

	{3, 3, "PN", 1, "CLR_M", "clr 'a16_8'" },
	{2, 2, "PN", 1, "CLR_NSP", "clr ('nsp_8')" },
	{1, 1, "PD", 1, "CLR_A", "clr %a" },
	{2, 2, "PN", 0,"CLR_NY", "clr ('ny_8')" },

	{3, 3, "PN", 1, "TST_M", "tst 'a16_8'" },
	{2, 2, "PN", 1, "TST_NSP", "tst ('nsp_8')" },
	{1, 1, "PD", 1, "TST_A", "tst %a" },
	{1, 1, "PN", 0,"TST_NY", "tst ('ny_8')" },

	{3, 3, "PN", 1, "PUSH_M", "push 'a16_8'" },
	{2, 2, "PN", 1, "PUSH_NSP", "push ('nsp_8')" },
	{1, 1, "PD", 1, "PUSH_A", "push %a" },
	{2, 2, "PN", 0,"PUSH_NY", "push ('ny_8')" },
    
	{3, 3, "PN", 1, "JP_I", "jp #'a16'" },
	{1, 1, "PW", 1, "JP_A", "jp %A" },
	{3, 3, "PN", 1, "CALL_I", "call #'a16'" },
	{1, 1, "PW", 1, "CALL_A", "call %A" },
    
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0,  "", ""},
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0, "", ""},
	{0, 0, "PN", 0, "", ""},

	{1, 1, "PA", 1, "LDW_A_SP", "ldw %A, sp" }, // PA too permissive

	{3, 3, "PA", 0, "SUBW_M", "subw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "SUBW_NSP", "subw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "SUBW_X", "subw %A,%R" }, // PA too permissive

	{2, 1, "PD", 0, "LDW_DSP_A", "ldw (('nsp_16')),%A" }, // PD too permissive

	{3, 3, "PA", 0, "SBCW_M", "sbcw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "SBCW_NSP", "sbcw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "SBCW_X", "sbcw %A,%R" }, // PA too permissive

	{3, 2, "PW", 0, "ADDW_I", "addw %A,#'i16'" },
	{3, 3, "PA", 0, "ADDW_M", "addw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "ADDW_NSP", "addw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "ADDW_X", "addw %A,%R" }, // PA too permissive
	{3, 2, "PW", 0, "ADCW_I", "adcw %A,#'i16'" },
	{3, 3, "PA", 0, "ADCW_M", "adcw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "ADCW_NSP", "adcw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "ADCW_X", "adcw %A,%R" }, // PA too permissive

	{2, 1, "PD", 1, "LD8_A_I", "ld %a,#'i8'" },
	{3, 3, "PD", 1, "LD8_A_M", "ld %a,'a16_8'" },
	{2, 2, "PD", 1, "LD8_A_NSP", "ld %a,('nsp_8')" },
	{3, 3, "PD", 1, "LD8_A_NNZ", "ld %a,('nnz_8')" },
	{1, 2, "PD", 1, "LD8_A_Y", "ld %a,('y_8')" },
	{2, 2, "PD", 0, "LD8_A_NY", "ld %a,('ny_8')" },
	{1, 1, "PA", 1, "LD8_A_XH", "ld %a,xh" },
	{1, 1, "PA", 1, "LD8_A_YL", "ld %a,yl" },
	{1, 1, "PA", 1, "LD8_A_YH", "ld %a,yh" },
	{1, 1, "PA", 1, "LD8_A_ZL", "ld %a,zl" },
	{1, 1, "PA", 1, "LD8_A_ZH", "ld %a,zh" },
	{3, 2, "PD", 1, "LD8_M_A", "ld 'a16_8',%a" },
	{2, 1, "PD", 1, "LD8_NSP_A", "ld ('nsp_8'),%a" },
	{3, 2, "PD", 1, "LD8_NNZ_A", "ld ('nnz_8'),%a" },
	{1, 1, "PD", 1, "LD8_Y_A", "ld ('y_8'),%a" },
	{2, 1, "PD", 0, "LD8_NY_A", "ld ('ny_8'),%a" },

       
	{2, 1, "PN", 1, "PUSH_I", "push #'i8'" },

	{2, 2, "PD", 0, "XCH_A_NSP", "xch %a,('nsp_8')" },
	{1, 2, "PD", 1, "XCH_A_Y", "xch %a,('y_8')" },
	{1, 1, "PW", 0, "XCH_A_A", "xch %L,%H" },

	{1, 1, "PN", 1, "PREF_ALT4", "altacc4" },

	{2, 1, "PD", 0, "ROT", "rot %a,#'i8'" },
	{1, 1, "PD", 1, "SRA", "sra %a" },
	{1, 1, "PD", 1, "DAA", "da %a" },
	{1, 1, "PD", 1, "BOOL_A", "bool %a" },

	{1, 1, "PD", 1, "POP_A", "pop %a" },

	{1, 1, "PD", 1, "THRD", "thrd %a" },
    
	{1, 1, "PD", 1, "CAX", "cax ('y_8'),xh,yl" }, // PD too permissive

	{1, 1, "PN", 1, "PREF_SWAPOP", "swapop" },
	{1, 1, "PN", 1, "PREF_ALT1", "altacc1" },
	{1, 1, "PN", 1, "PREF_ALT2", "altacc2" },
	{1, 1, "PN", 1, "PREF_ALT3", "altacc3" },

	{3, 3, "PN", 1, "CLRW_M", "clrw 'a16_16'" },
	{2, 2, "PN", 1, "CLRW_NSP", "clrw ('nsp_16')" },
	{3, 3, "PN", 1, "CLRW_NNZ", "clrw ('nnz_16')" },
	{1, 1, "PW", 1, "CLRW_A", "clrw %A" },

	{3, 3, "PN", 1, "INCW_M", "incw 'a16_16'" },
	{2, 2, "PN", 1, "INCW_NSP", "incw ('nsp_16')" },
	{3, 3, "PN", 1, "INCW_NNZ", "incw ('nnz_16')" },
	{1, 1, "PW", 1, "INCW_A", "incw %A" },
	{3, 3, "PN", 0, "ADCW1_M", "adcw 'a16_16'" },
	{2, 2, "PN", 0, "ADCW1_NSP", "adcw ('nsp_16')" },
	{3, 3, "PN", 0, "ADCW1_NNZ", "adcw ('nnz_16')" },
	{1, 1, "PW", 0, "ADCW1_A", "adcw %A" },
	{3, 3, "PN", 0, "SBCW1_M", "sbcw 'a16_16'" },
	{2, 2, "PN", 0, "SBCW1_NSP", "sbcw ('nsp_16')" },
	{3, 3, "PN", 0, "SBCW1_NNZ", "sbcw ('nnz_16')" },
	{1, 1, "PW", 0, "SBCW1_A", "sbcw %A" },

	{3, 3, "PN", 1, "PUSHW_M", "pushw 'a16_16'" },
	{2, 2, "PN", 1, "PUSHW_NSP", "pushw ('nsp_16')" },
	{3, 3, "PN", 1, "PUSHW_NNZ", "pushw ('nnz_16')" },
	{1, 1, "PW", 1, "PUSHW_A", "pushw %A" },

	{3, 3, "PN", 1, "TSTW1_M", "tstw 'a16_16'" },
	{2, 2, "PN", 1, "TSTW1_NSP", "tstw ('nsp_16')" },
	{3, 3, "PN", 1, "TSTW1_NNZ", "tstw ('nnz_16')" },
	{1, 1, "PW", 1, "TSTW1_A", "tstw %A" },

	{2, 2, "PD", 1, "MSK", "msk (%A),%a,#'i8'" },

	{1, 1, "PW", 0, "MUL", "mul %A"},

	{1, 1, "PN", 1, "RET", "ret" },
	{1, 1, "PN", 1, "RETI", "reti" },

	{3, 3, "PN", 0, "MAD_M", "mad x,'a16_8',yl" },
	{2, 2, "PN", 0, "MAD_NSP", "mad x,('nsp_8'),yl" },
	{3, 3, "PN", 0, "MAD_NNZ", "mad x,('nnz_8'),yl" },
	{1, 2, "PN", 0, "MAD_Z", "mad x,('z_8'),yl" },

	{3, 2, "PW", 1, "LDW_A_I", "ldw %A,#'i16'" },
	{3, 3, "PW", 1, "LDW_A_M", "ldw %A,'a16_16'" },
	{2, 2, "PW", 1, "LDW_A_NSP", "ldw %A,('nsp_16')" },
	{3, 3, "PW", 1, "LDW_A_NNZ", "ldw %A,('nnz_16')" },
	{2, 2, "PW", 0, "LDW_A_NY", "ldw %A,('ny_16')" },
	{1, 2, "PW", 1, "LDW_A_AM", "ldw %A,(%A)" },
	{1, 1, "PW", 1, "LDW_A_X", "ldw %A,x" }, // PW too permissive
	{2, 1, "PW", 1, "LDW_A_D", "ldw %A,#%d" },
	{3, 2, "PW", 1, "LDW_M_A", "ldw 'a16_16',%A" },
	{2, 1, "PW", 1, "LDW_NSP_A", "ldw ('nsp_16'),%A" },
	{3, 2, "PW", 1, "LDW_NNZ_A", "ldw ('nnz_16'),%A" }, // PW too permissive
	{1, 1, "PW", 1, "LDW_X_A", "ldw x,%A" }, // PW too permissive
	{1, 1, "PW", 1, "LDW_Z_A", "ldw z,%A" }, // PW too permissive
	{1, 1, "PD", 1, "LDW_AM_X", "ldw (%A),%R" }, // PD too permissive
	{2, 2, "PW", 0, "LDW_NAM_X", "ldw ('nA_16'),%R" },

	{2, 2, "PN", 0, "LDWI_YREL_Z", "ldwi ('ny16'),(z)" },

	{2, 1, "PN", 1, "JR", "jr %r" },
	{2, 1, "PW", 0, "DNJNZ", "dnjnz yh,%r" },
	{2, 1, "PN", 1, "JRZ", "jrz %r" },
	{2, 1, "PN", 1, "JRNZ", "jrnz %r" },
	{2, 1, "PN", 1, "JRC", "jrc %r" },
	{2, 1, "PN", 1, "JRNC", "jrnc %r" },
	{2, 1, "PN", 1, "JRN", "jrn %r" },
	{2, 1, "PN", 1, "JRNN", "jrnn %r" },

	{1, 1, "PN", 1, "PREF_ALT5", "altacc5" },

	{2, 1, "PS", 1, "JRNO", "jrno %r" },
	{2, 1, "PN", 1, "JRSGE", "jrsge %r" },
	{2, 1, "PN", 1, "JRSLT", "jrslt %r" },

	{2, 1, "PN", 1, "LDW_A_Z", "ldw %A,z" },

	{2, 1, "PS", 1, "JRSLE", "jrsle %r" },

	{2, 1, "PD", 0, "LDW_X_AM", "ldw %R,(%A)" }, // PD too permissive

	{2, 1, "PS", 1, "JRLE", "jrle %r" },

	{1, 1, "PW", 0, "SRLW", "srlw %A"},
	{1, 1, "PW", 0, "SLLW", "sllw %A"},
	{1, 1, "PW", 0, "RRCW", "rrcw %A"},
	{1, 1, "PW", 0, "RLCW_A", "rlcw %A"},

	{1, 1, "PW", 0, "SRAW", "sraw %A"},
	{1, 1, "PD", 0, "SLLW_A_XL", "sllw %A,xl"},

	{2, 2, "PN", 0, "RRCW_NSP", "rrcw ('nsp_16')"},
	{2, 2, "PN", 0, "RLCW_NSP", "rlcw ('nsp_16')"},

	{3, 2, "PN", 1, "PUSHW_I", "pushw #'i16'" },

	{1, 1, "PW", 1, "POPW_A", "popw %A" },

	{2, 1, "PN", 1, "ADDW_SP_D", "addw sp,#%d"},

	{2, 1, "PW", 1, "ADDW_A_D", "addw %A,#%d"},

	{2, 2, "PN", 1, "XCH_F_NSP", "xch f,('nsp_16')"},

	{2, 2, "PN", 0, "LDI_YREL_Z", "ldi ('ny_8'),(z)" },

	{1, 1, "PD", 0, "SEX", "sex %A,%a"},
	{1, 1, "PD", 0, "ZEX", "zex %A,%a"},

	{3, 2, "PW", 0, "ORW_I", "orw %A,#'i16'" },
	{3, 3, "PA", 0, "ORW_M", "orw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "ORW_NSP", "orw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "ORW_X", "orw %A,%R" }, // PA too permissive

	{1, 2, "PD", 1, "XCHW_X_Y", "xchw %R,('%A')" }, // PD too permissive
	{1, 2, "PW", 0, "XCHW_Y_NSP", "xchw %A,('nsp_16')" },

	{1, 1, "PW", 0, "INCNW", "incnw %A"},

	{2, 2, "PN", 0, "DECW_NSP", "decw ('nsp_16')"},

	{3, 2, "PW", 0, "CPW", "cpw %A,#'i16'"},

	{1, 1, "PN", 1, "CAXW", "caxw ('y_16'),z,x" },

	{1, 1, "PW", 0, "NEGW", "negw %A"},

	{1, 1, "PW", 0, "BOOLW", "boolw %A"},

	{3, 2, "PW", 0, "XORW_I", "xorw %A,#'i16'" },
	{3, 3, "PA", 0, "XORW_M", "xorw %A,'a16_16'" }, // PA too permissive
	{2, 2, "PA", 0, "XORW_NSP", "xorw %A,('nsp_16')" }, // PA too permissive
	{1, 1, "PA", 0, "XORW_X", "xorw %A,%R" }, // PA too permissive
	};

inline static void init_table_order(uint8_t *table)
{
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
		table[i] = i;
}

inline static void init_table_random(uint8_t *table)
{
	bool assigned_opcodes[NUM_OPCODES] = {};
	getrandom (table, NUM_OPCODES, 0);
	table[0] = 0;
	assigned_opcodes[0] = true;
	for(unsigned int i = 1; i < NUM_OPCODES; i++)
	{
		while(assigned_opcodes[table[i]])
			table[i]++;
		assigned_opcodes[table[i]] = true;
	}
}

inline static void swap_columns(uint8_t *table, unsigned int rowlength, unsigned int columnheight, uint8_t s0, uint8_t s1)
{
	printf("%u x %u table, swapping columns %u, %u\n", (unsigned)rowlength, (unsigned)columnheight, (unsigned)s0, (unsigned)s1);
	for(unsigned int i = 0; i < columnheight; i++)
	{
		// trap stays at 0.
		if(rowlength * i + s0 == 0 || rowlength * i + s1 == 0)
			continue;

		uint8_t tmp = table[rowlength * i + s0];
		table[rowlength * i + s0] = table[rowlength * i + s1];
		table[rowlength * i + s1] = tmp;
	}
}

inline static void swap_rows(uint8_t *table, unsigned int rowlength, unsigned int columnheight, uint8_t s0, uint8_t s1)
{
	printf("%u x %u table, swapping rows %u, %u\n", (unsigned)rowlength, (unsigned)columnheight, (unsigned)s0, (unsigned)s1);
	for(unsigned int i = 0; i < rowlength; i++)
	{
		// trap stays at 0.
		if(rowlength * s0 + i == 0 || rowlength * s1 + i == 0)
			continue;

		uint8_t tmp = table[rowlength * s0 + i];
		table[rowlength * s0 + i] = table[rowlength * s1 + i];
		table[rowlength * s1 + i] = tmp;
	}
}

// Modify opcode table by swapping columns or rows in a random table layout.
inline static void modify_table_random(uint8_t *table)
{
	unsigned int rowlength, columnheight;
	bool rows;
	rowlength = 0;
	getrandom (&rowlength, 1, 0);
	rows = rowlength & 0x10;
	rowlength %= 9;
	rowlength = 1 << rowlength;
	columnheight = NUM_OPCODES / rowlength;

	uint8_t select[2];
	getrandom (&select, 2, 0);
	if(!rows) // Swap columns
	{
		select[0] %= rowlength;
		select[1] %= rowlength;
		swap_columns(table, rowlength, columnheight, select[0], select[1]);
	}
	else // Swap rows
	{
		select[0] %= columnheight;
		select[1] %= columnheight;
		printf("%u x %u table, swapping rows %u, %u\n", (unsigned)rowlength, (unsigned)columnheight, (unsigned)select[0], (unsigned)select[1]);
		swap_rows(table, rowlength, columnheight, select[0], select[1]);
	}
}

static void print_table_verilog(FILE *f, const uint8_t *table)
{
	fprintf(f, "typedef enum logic [7:0] {\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
		fprintf(f, "\t%s = 8'h%02x%s\n", opcodenames_verilog[table[i]], i, i != 255 ? "," : "");
	fprintf(f, "} opcode_t;\n");
}

static void print_table_tex(FILE *f, const uint8_t *table)
{
	const char *colors[] = {"Bisque1", "DarkSeaGreen1", "LemonChiffon1"};
	fprintf(f, "%% Needs \\usepackage[x11names,table]{xcolor}\n");
	fprintf(f, "\\begin{tabular}{l||c|c|c|c|c|c|c|c|c|c|c|c|c|c|c|c}\n");
	fprintf(f, " &");
	for(unsigned int i = 0; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		fprintf(f, "\\cellcolor{%s} %s %s", strlen( opcodenames_tex[table[i]]) ? colors[opcodenames_ucsim[table[i]].f8l] : "white", opcodenames_tex[table[i]], (i % 16 != 15) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\end{tabular}\n\n");
	fprintf(f, "Green: f8 and f8l. Orange: f8 only. Yellow: f8 and f8l, but swap prefix f8 only.\n");
}

static void print_altacc_table_tex2(FILE *f, const uint8_t *table, const char *prefixname, const char *opcodenames[256])
{
	const char *colors[] = {"Bisque1", "DarkSeaGreen1"};

	fprintf(f, "\\section{%s page}\n", prefixname);
	fprintf(f, "\\begin{adjustbox}{minipage=\\textwidth,width=0.65\\textwidth}\n");
	fprintf(f, "\\centering\n");
	fprintf(f, "\\begin{tabular}{l||c|c|c|c|c|c|c|c}\n");
	fprintf(f, " &");
	for(unsigned int i = 0; i < 8; i++)
		fprintf(f, "x%x %s", i, i != 7 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 > 7)
			continue;
		const char *color = !strlen(opcodenames[table[i]]) ? "white" : colors[(bool)opcodenames_ucsim[table[i]].f8l];
		fprintf(f, "\\cellcolor{%s} %s %s", color, opcodenames[table[i]], (i % 16 != 7) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\hline\n");
	fprintf(f, " &");
	for(unsigned int i = 8; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 < 8)
			continue;
		const char *color = !strlen(opcodenames[table[i]]) ? "white" : colors[(bool)opcodenames_ucsim[table[i]].f8l];
		fprintf(f, "\\cellcolor{%s} %s %s", color, opcodenames[table[i]], (i % 16 != 15) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\end{tabular}\n\n");
	fprintf(f, "Green: f8 and f8l. Orange: f8 only.\n");
	fprintf(f, "\\end{adjustbox}\n");
}

static void print_table_tex2(FILE *f, const uint8_t *table)
{
	fprintf(f, "%% Needs \\usepackage[x11names,table]{xcolor}\n\n");

	const char *colors[] = {"Bisque1", "DarkSeaGreen1", "LemonChiffon1"};
	fprintf(f, "\\section{Summary}\n");
	fprintf(f, "\\begin{adjustbox}{minipage=\\textwidth,width=0.65\\textwidth}\n");
	fprintf(f, "\\centering\n");
	fprintf(f, "\\begin{tabular}{l||c|c|c|c|c|c|c|c}\n");
	fprintf(f, " &");
	for(unsigned int i = 0; i < 8; i++)
		fprintf(f, "x%x %s", i, i != 7 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 > 7)
			continue;
		fprintf(f, "\\cellcolor{%s} %s %s", strlen(opcodenames_tex[table[i]]) ? colors[opcodenames_ucsim[table[i]].f8l] : "white", opcodenames_tex[table[i]], (i % 16 != 7) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\hline\n");
	fprintf(f, " &");
	for(unsigned int i = 8; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 < 8)
			continue;
		fprintf(f, "\\cellcolor{%s} %s %s", strlen(opcodenames_tex[table[i]]) ? colors[opcodenames_ucsim[table[i]].f8l] : "white", opcodenames_tex[table[i]], (i % 16 != 15) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\end{tabular}\n\n");
	fprintf(f, "Green: f8 and f8l. Orange: f8 only. Yellow: f8 and f8l, but swap prefix f8 only.\n");
	fprintf(f, "\\end{adjustbox}\n");

	fprintf(f, "\\section{Main page}\n");
	fprintf(f, "\\begin{adjustbox}{minipage=\\textwidth,width=0.65\\textwidth}\n");
	fprintf(f, "\\centering\n");
	fprintf(f, "\\begin{tabular}{l||c|c|c|c|c|c|c|c}\n");
	fprintf(f, " &");
	for(unsigned int i = 0; i < 8; i++)
		fprintf(f, "x%x %s", i, i != 7 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 > 7)
			continue;
		fprintf(f, "\\cellcolor{%s} %s %s", strlen(opcodenames_tex[table[i]]) ? colors[(bool)opcodenames_ucsim[table[i]].f8l] : "white", opcodenames_tex[table[i]], (i % 16 != 7) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\hline\n");
	fprintf(f, " &");
	for(unsigned int i = 8; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 < 8)
			continue;
		fprintf(f, "\\cellcolor{%s} %s %s", strlen(opcodenames_tex[table[i]]) ? colors[(bool)opcodenames_ucsim[table[i]].f8l] : "white", opcodenames_tex[table[i]], (i % 16 != 15) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\end{tabular}\n\n");
	fprintf(f, "Green: f8 and f8l. Orange: f8 only.\n");
	fprintf(f, "\\end{adjustbox}\n");

	fprintf(f, "\\section{swapop page}\n");
	fprintf(f, "\\begin{adjustbox}{minipage=\\textwidth,width=0.65\\textwidth}\n");
	fprintf(f, "\\centering\n");
	fprintf(f, "\\begin{tabular}{l||c|c|c|c|c|c|c|c}\n");
	fprintf(f, " &");
	for(unsigned int i = 0; i < 8; i++)
		fprintf(f, "x%x %s", i, i != 7 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 > 7)
			continue;
		const char *color = !strlen(opcodenames_swapop_tex[table[i]]) ? "white" : colors[opcodenames_ucsim[table[i]].f8l == 1];
		fprintf(f, "\\cellcolor{%s} %s %s", color, opcodenames_swapop_tex[table[i]], (i % 16 != 7) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\hline\n");
	fprintf(f, " &");
	for(unsigned int i = 8; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? "& " : "\\\\\n\\hline\\hline\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "%xx & ", i / 16);
		if (i % 16 < 8)
			continue;
		const char *color = !strlen(opcodenames_swapop_tex[table[i]]) ? "white" : colors[opcodenames_ucsim[table[i]].f8l == 1];
		fprintf(f, "\\cellcolor{%s} %s %s", color, opcodenames_swapop_tex[table[i]], (i % 16 != 15) ? "& " : (i != 255) ? "\\\\\n\\hline\n" : "\n");
	}
	fprintf(f, "\\end{tabular}\n\n");
	fprintf(f, "Green: f8 and f8l. Orange: f8 only.\n");
	fprintf(f, "\\end{adjustbox}\n");

	print_altacc_table_tex2(f, table, "altacc1", opcodenames_altacc1_tex);
	print_altacc_table_tex2(f, table, "altacc2", opcodenames_altacc2_tex);
	print_altacc_table_tex2(f, table, "altacc3", opcodenames_altacc3_tex);
	print_altacc_table_tex2(f, table, "altacc4", opcodenames_altacc4_tex);
	print_altacc_table_tex2(f, table, "altacc5", opcodenames_altacc5_tex);
}

static void print_table_ucsim(FILE *f, const uint8_t *table)
{
	fprintf(f, "// For glob.cc:\n\n");

	fprintf(f, "struct dis_entry disass_f8[]=\n");
	fprintf(f, "  {\n");
	
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
		if (opcodenames_ucsim[table[i]].bytes)
			fprintf(f, "    { 0x%02x, 0xff, ' ', %d, \"%s\" },\n", i, opcodenames_ucsim[table[i]].bytes, opcodenames_ucsim[table[i]].name);

	fprintf(f, "    { 0, 0, 0, 0, 0, 0 }\n");
	fprintf(f, "  };\n\n");

	fprintf(f, "u8_t allowed_prefs[256]= {\n");
	fprintf(f, "  /*       ");
	for(unsigned int i = 0; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? " " : "*/\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "  /* %xx */ ", i / 16);
		fprintf(f, "%s%s", opcodenames_ucsim[table[i]].prefixes, (i % 16 != 15) ? ", " : (i != 255) ? ",\n" : "\n");
	}
	fprintf(f, "};\n\n");

	fprintf(f, "u8_t f8l_instructions[256] = {\n");
	fprintf(f, "  /*       ");
	for(unsigned int i = 0; i < 16; i++)
		fprintf(f, "x%x %s", i, i != 15 ? " " : "*/\n");
	for(unsigned int i = 0; i < NUM_OPCODES; i++)
	{
		if (!(i % 16))
			fprintf(f, "  /* %xx */ ", i / 16);
		fprintf(f, "%d%s", opcodenames_ucsim[table[i]].f8l, (i % 16 != 15) ? ",  " : (i != 255) ? ",\n" : "\n");
	}
	fprintf(f, "};\n\n");

	fprintf(f, "// For decode.h:\n\n");

	for(unsigned int i = 0; i < NUM_OPCODES; i++)
		if (opcodenames_ucsim[table[i]].bytes)
			fprintf(f, strncmp (opcodenames_ucsim[table[i]].macro, "PREF_", 5) ? "#define %s instruction_%02x\n" : "#define %s 0x%02x\n", opcodenames_ucsim[table[i]].macro, i);
}

void help(FILE *f)
{
	fprintf(f, "opcodemaptool <command> [n]\n");
	fprintf(f, "<command>:   create, startrandom <n>, walkrandom <n>, showbest <n>, deleteworst <n>\n");
	fprintf(f, "create:      init data structures, insert default opcode map\n");
	fprintf(f, "recreate:    reinit data structures (opcodemaps directory) from opcodemapstable\n");
	fprintf(f, "startrandom: add n random opcode maps\n");
	fprintf(f, "walkrandom:  add n random opcode maps that are similar to good existing ones\n");
	fprintf(f, "showbest:    add show best n opcode maps\n");
	fprintf(f, "deleteworst: delete worst n opcode maps\n");
	fprintf(f, "print_tex:   print table n as TeX table\n");
	fprintf(f, "print_ucsim: print table n as uCsim instruction tables\n");
}

std::map <std::vector<uint8_t>, unsigned long int> opcodemapstable;

void read_opcodemapstable(void)
{
	std::ifstream ifs("opcodemapstable");
	boost::archive::text_iarchive ia(ifs);
	ia >> opcodemapstable;
}

void write_opcodemapstable(void)
{
	std::ofstream ofs("opcodemapstable");
	boost::archive::text_oarchive oa(ofs);
	oa << opcodemapstable;
}

void add_opcodemap(const uint8_t *table)
{
	opcodemapstable.insert(std::pair <std::vector<uint8_t>, unsigned long int>(std::vector(table, table + NUM_OPCODES), opcodemapstable.size()));
}

void create_opcodemapsfiles(void)
{
	std::map<std::vector<uint8_t>, unsigned long int>::iterator it;
	for (it = opcodemapstable.begin(); it != opcodemapstable.end(); it++)
	{
		std::ostringstream name;
		name << "opcodemaps/";
		name << it->second;
		if (!std::filesystem::exists(name.str().c_str()))
			mkdir (name.str().c_str(), 0750);
		name << "/opcodemap.v";
		if (!std::filesystem::exists(name.str().c_str()))
		{
			FILE *file = fopen(name.str().c_str(), "wx");
			if (file)
			{
				print_table_verilog(file, it->first.data());
				fclose(file);
			}
			else
				fprintf(stderr, "Failed to open file %s", name.str().c_str());
		}
	}
}

std::multimap<unsigned int, std::vector<uint8_t>> sizes;

void get_sizes(void)
{
	sizes.clear();
	std::map<std::vector<uint8_t>, unsigned long int>::iterator it;
	for (it = opcodemapstable.begin(); it != opcodemapstable.end(); it++)
	{
		std::ostringstream name;
		name << "opcodemaps/";
		name << it->second;
		name << "/icesynth2.size";
		std::ifstream sizefile(name.str().c_str());
		unsigned int size;
		sizefile >> size;
		if(sizefile)
			sizes.insert(std::pair<unsigned int, std::vector<uint8_t>>(size, it->first));
		else
			std::cout << "No size available for " << "opcodemaps/" << it->second << "\n";
	}
}

void show_bestsizes(int n)
{
	std::multimap<unsigned int, std::vector<uint8_t>>::iterator it;
	for(it = sizes.begin(); n && it != sizes.end(); it++, n--)
	{
		std::cout << "size " << it->first << "\n";
	}
}

void delete_worst(int n)
{
	std::set<unsigned long int> deletedset;
	std::multimap<unsigned int, std::vector<uint8_t>>::reverse_iterator it;
	for(it = sizes.rbegin(); n && it != sizes.rend(); it++, n--)
	{
		std::ostringstream name;
		name << "opcodemaps/";
		name << opcodemapstable[it->second];
		if (!std::filesystem::exists(name.str().c_str()))
		{
			std::cout << "Missing directory for " << "opcodemaps/" << opcodemapstable[it->second] << "\n";
			continue;
		}
		std::filesystem::remove_all(name.str().c_str());
		deletedset.insert(opcodemapstable[it->second]);
		opcodemapstable.erase(it->second);
	}
	std::map<std::vector<uint8_t>, unsigned long int>::iterator mit;
	for(mit = opcodemapstable.begin(); mit != opcodemapstable.end(); mit++)
		if(mit->second >= opcodemapstable.size())
		{
			if(!deletedset.size())
			{
				std::cerr << "Error: data structure corrupted\n";
				return;
			}
			unsigned long int newdir = *deletedset.begin();
			std::ostringstream newname, oldname;
			oldname << "opcodemaps/"; newname << "opcodemaps/";
			oldname << mit->second; newname << newdir;
			if(!std::filesystem::exists(oldname.str().c_str()))
				std::cout << "Missing directory for " << oldname.str() << "\n";
			else if(std::filesystem::exists(newname.str().c_str()))
				std::cout << "Existing directory for " << newname.str() << "\n";
			else
				std::filesystem::rename(oldname.str().c_str(), newname.str().c_str());
			mit->second = newdir;
			deletedset.erase(newdir);
		}
}

int main(int argc, char **argv)
{
	uint8_t table[NUM_OPCODES];
	unsigned int n = 1;

	if (argc == 3 || argc == 5)
	{
		long l = strtol(argv[2], 0, 0);
		if(l < 0 || l == LONG_MAX || l > INT_MAX)
		{
			help(stderr);
			return(-1);
		}
		n = l;
	}

	if (argc == 2 && !strcmp(argv[1], "create"))
	{
		if (mkdir ("opcodemaps", 0750))
		{
			fprintf (stderr, "Failed to create opcodemaps directory\n");
			return (-1);
		}
		init_table_order(table);
		add_opcodemap(table);
		write_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 2 && !strcmp(argv[1], "recreate"))
	{
		if (mkdir ("opcodemaps", 0750))
		{
			fprintf (stderr, "Failed to create opcodemaps directory\n");
			return (-1);
		}
		read_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 3 && !strcmp(argv[1], "startrandom"))
	{
		read_opcodemapstable();
		for(unsigned int i = 0; i < n; i++)
		{
			init_table_random(table);
			add_opcodemap(table);
		}
		write_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 3 && !strcmp(argv[1], "walkrandom"))
	{
		read_opcodemapstable();
		get_sizes();
		if (!sizes.size())
		{
			std::cout << "Could not read any sizes.\n";
			return(0);
		}
		std::random_device rd;
		std::geometric_distribution<unsigned long int> dist(1.0 / 10.0);
		for(unsigned int i = 0; i < n; i++)
		{
			unsigned long int r = dist(rd);
			if (r >= sizes.size())
				r = 0;
			std::multimap<unsigned int, std::vector<uint8_t>>::iterator it = sizes.begin();
			while(r--)
				it++;
			memcpy(table, it->second.data(), NUM_OPCODES);
			unsigned long int d = dist(rd) + 1;
			if (d > 4)
				d = 1;
			while(d--)
				modify_table_random(table);
			add_opcodemap(table);
		}
		write_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 5 && !strcmp(argv[1], "swaprows"))
	{
		read_opcodemapstable();
		std::map <std::vector<uint8_t>, unsigned long int>::iterator it;
		for(it = opcodemapstable.begin(); it != opcodemapstable.end(); it++)
		{
			if (it->second == n)
				break;
		}
		memcpy(table, it->first.data(), NUM_OPCODES);
		swap_rows(table, 16, 16, strtol(argv[3], 0, 0), strtol(argv[4], 0, 0));
		add_opcodemap(table);
		write_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 5 && !strcmp(argv[1], "swapcolumns"))
	{
		read_opcodemapstable();
		std::map <std::vector<uint8_t>, unsigned long int>::iterator it;
		for(it = opcodemapstable.begin(); it != opcodemapstable.end(); it++)
		{
			if (it->second == n)
				break;
		}
		memcpy(table, it->first.data(), NUM_OPCODES);
		swap_columns(table, 16, 16, strtol(argv[3], 0, 0), strtol(argv[4], 0, 0));
		add_opcodemap(table);
		write_opcodemapstable();
		create_opcodemapsfiles();
	}
	else if (argc == 3 && !strcmp(argv[1], "showbest"))
	{
		read_opcodemapstable();
		get_sizes();
		show_bestsizes(n);
	}
	else if (argc == 3 && !strcmp(argv[1], "deleteworst"))
	{
		read_opcodemapstable();
		get_sizes();
		delete_worst(n);
		write_opcodemapstable();
	}
	else if (argc == 3 && (!strcmp(argv[1], "print_tex") || !strcmp(argv[1], "print_tex2") || !strcmp(argv[1], "print_ucsim")))
	{
		read_opcodemapstable();
		std::map <std::vector<uint8_t>, unsigned long int>::iterator it;
		for(it = opcodemapstable.begin(); it != opcodemapstable.end(); it++)
		{
			if (it->second == n)
				break;
		}
		if (it != opcodemapstable.end())
		{
			if (!strcmp(argv[1], "print_tex"))
				print_table_tex(stdout, it->first.data());
			else if (!strcmp(argv[1], "print_tex2"))
				print_table_tex2(stdout, it->first.data());
			else
				print_table_ucsim(stdout, it->first.data());	
		}
		else
			std::cerr << "Entry not found.";
	}
	else
	{
		help(stderr);
		return(-1);
	}
}

