                                      1 ;--------------------------------------------------------
                                      2 ; File Created by SDCC : free open source ISO C Compiler 
                                      3 ; Version 4.4.0 #14620 (Linux)
                                      4 ;--------------------------------------------------------
                                      5 	.module main
                                      6 	.optsdcc -mstm8
                                      7 	
                                      8 ;--------------------------------------------------------
                                      9 ; Public variables in this module
                                     10 ;--------------------------------------------------------
                                     11 	.globl _main
                                     12 	.globl _milis
                                     13 	.globl _init_milis
                                     14 	.globl _TIM3_ITConfig
                                     15 	.globl _TIM3_Cmd
                                     16 	.globl _TIM3_TimeBaseInit
                                     17 	.globl _GPIO_WriteReverse
                                     18 	.globl _GPIO_Init
                                     19 	.globl _CLK_HSIPrescalerConfig
                                     20 	.globl _init
                                     21 ;--------------------------------------------------------
                                     22 ; ram data
                                     23 ;--------------------------------------------------------
                                     24 	.area DATA
                                     25 ;--------------------------------------------------------
                                     26 ; ram data
                                     27 ;--------------------------------------------------------
                                     28 	.area INITIALIZED
                                     29 ;--------------------------------------------------------
                                     30 ; Stack segment in internal ram
                                     31 ;--------------------------------------------------------
                                     32 	.area SSEG
      008549                         33 __start__stack:
      008549                         34 	.ds	1
                                     35 
                                     36 ;--------------------------------------------------------
                                     37 ; absolute external ram data
                                     38 ;--------------------------------------------------------
                                     39 	.area DABS (ABS)
                                     40 
                                     41 ; default segment ordering for linker
                                     42 	.area HOME
                                     43 	.area GSINIT
                                     44 	.area GSFINAL
                                     45 	.area CONST
                                     46 	.area INITIALIZER
                                     47 	.area CODE
                                     48 
                                     49 ;--------------------------------------------------------
                                     50 ; interrupt vector
                                     51 ;--------------------------------------------------------
                                     52 	.area HOME
      008000                         53 __interrupt_vect:
      008000 82 00 80 6F             54 	int s_GSINIT ; reset
      008004 82 00 82 11             55 	int _TRAP_IRQHandler ; trap
      008008 82 00 82 12             56 	int _TLI_IRQHandler ; int0
      00800C 82 00 82 13             57 	int _AWU_IRQHandler ; int1
      008010 82 00 82 14             58 	int _CLK_IRQHandler ; int2
      008014 82 00 82 15             59 	int _EXTI_PORTA_IRQHandler ; int3
      008018 82 00 82 16             60 	int _EXTI_PORTB_IRQHandler ; int4
      00801C 82 00 82 17             61 	int _EXTI_PORTC_IRQHandler ; int5
      008020 82 00 82 18             62 	int _EXTI_PORTD_IRQHandler ; int6
      008024 82 00 82 19             63 	int _EXTI_PORTE_IRQHandler ; int7
      008028 82 00 82 1A             64 	int _CAN_RX_IRQHandler ; int8
      00802C 82 00 82 1B             65 	int _CAN_TX_IRQHandler ; int9
      008030 82 00 82 1C             66 	int _SPI_IRQHandler ; int10
      008034 82 00 82 1D             67 	int _TIM1_UPD_OVF_TRG_BRK_IRQHandler ; int11
      008038 82 00 82 1E             68 	int _TIM1_CAP_COM_IRQHandler ; int12
      00803C 82 00 82 1F             69 	int _TIM2_UPD_OVF_BRK_IRQHandler ; int13
      008040 82 00 82 20             70 	int _TIM2_CAP_COM_IRQHandler ; int14
      008044 82 00 82 21             71 	int _TIM3_UPD_OVF_BRK_IRQHandler ; int15
      008048 82 00 82 22             72 	int _TIM3_CAP_COM_IRQHandler ; int16
      00804C 82 00 82 23             73 	int _UART1_TX_IRQHandler ; int17
      008050 82 00 82 24             74 	int _UART1_RX_IRQHandler ; int18
      008054 82 00 82 25             75 	int _I2C_IRQHandler ; int19
      008058 82 00 82 26             76 	int _UART3_TX_IRQHandler ; int20
      00805C 82 00 82 27             77 	int _UART3_RX_IRQHandler ; int21
      008060 82 00 82 28             78 	int _ADC2_IRQHandler ; int22
      008064 82 00 82 29             79 	int _TIM4_UPD_OVF_IRQHandler ; int23
      008068 82 00 82 43             80 	int _EEPROM_EEC_IRQHandler ; int24
                                     81 ;--------------------------------------------------------
                                     82 ; global & static initialisations
                                     83 ;--------------------------------------------------------
                                     84 	.area HOME
                                     85 	.area GSINIT
                                     86 	.area GSFINAL
                                     87 	.area GSINIT
      00806F CD 83 74         [ 4]   88 	call	___sdcc_external_startup
      008072 4D               [ 1]   89 	tnz	a
      008073 27 03            [ 1]   90 	jreq	__sdcc_init_data
      008075 CC 80 6C         [ 2]   91 	jp	__sdcc_program_startup
      008078                         92 __sdcc_init_data:
                                     93 ; stm8_genXINIT() start
      008078 AE 00 00         [ 2]   94 	ldw x, #l_DATA
      00807B 27 07            [ 1]   95 	jreq	00002$
      00807D                         96 00001$:
      00807D 72 4F 00 00      [ 1]   97 	clr (s_DATA - 1, x)
      008081 5A               [ 2]   98 	decw x
      008082 26 F9            [ 1]   99 	jrne	00001$
      008084                        100 00002$:
      008084 AE 00 04         [ 2]  101 	ldw	x, #l_INITIALIZER
      008087 27 09            [ 1]  102 	jreq	00004$
      008089                        103 00003$:
      008089 D6 80 94         [ 1]  104 	ld	a, (s_INITIALIZER - 1, x)
      00808C D7 00 00         [ 1]  105 	ld	(s_INITIALIZED - 1, x), a
      00808F 5A               [ 2]  106 	decw	x
      008090 26 F7            [ 1]  107 	jrne	00003$
      008092                        108 00004$:
                                    109 ; stm8_genXINIT() end
                                    110 	.area GSFINAL
      008092 CC 80 6C         [ 2]  111 	jp	__sdcc_program_startup
                                    112 ;--------------------------------------------------------
                                    113 ; Home
                                    114 ;--------------------------------------------------------
                                    115 	.area HOME
                                    116 	.area HOME
      00806C                        117 __sdcc_program_startup:
      00806C CC 81 87         [ 2]  118 	jp	_main
                                    119 ;	return from main will return to caller
                                    120 ;--------------------------------------------------------
                                    121 ; code
                                    122 ;--------------------------------------------------------
                                    123 	.area CODE
                           000000   124 	Smain$init$0 ==.
                                    125 ;	./src/main.c: 8: void init(void)
                                    126 ; genLabel
                                    127 ;	-----------------------------------------
                                    128 ;	 function init
                                    129 ;	-----------------------------------------
                                    130 ;	Register assignment is optimal.
                                    131 ;	Stack space usage: 0 bytes.
      008160                        132 _init:
                           000000   133 	Smain$init$1 ==.
                           000000   134 	Smain$init$2 ==.
                                    135 ;	./src/main.c: 10: CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);      // taktovani MCU na 16MHz
                                    136 ; genSend
      008160 4F               [ 1]  137 	clr	a
                                    138 ; genCall
      008161 CD 83 AE         [ 4]  139 	call	_CLK_HSIPrescalerConfig
                           000004   140 	Smain$init$3 ==.
                                    141 ;	./src/main.c: 11: init_milis();
                                    142 ; genCall
      008164 CD 81 F0         [ 4]  143 	call	_init_milis
                           000007   144 	Smain$init$4 ==.
                                    145 ;	./src/main.c: 13: GPIO_Init(DB_LED6_PORT, DB_LED6_PIN, GPIO_MODE_OUT_PP_LOW_SLOW);
                                    146 ; genIPush
      008167 4B C0            [ 1]  147 	push	#0xc0
                           000009   148 	Smain$init$5 ==.
                                    149 ; genSend
      008169 A6 20            [ 1]  150 	ld	a, #0x20
                                    151 ; genSend
      00816B AE 50 1E         [ 2]  152 	ldw	x, #0x501e
                                    153 ; genCall
      00816E CD 82 44         [ 4]  154 	call	_GPIO_Init
                           000011   155 	Smain$init$6 ==.
                           000011   156 	Smain$init$7 ==.
                                    157 ;	./src/main.c: 15: TIM3_TimeBaseInit(TIM3_PRESCALER_128, 37500 - 1);   // 300ms
                                    158 ; genSend
      008171 AE 92 7B         [ 2]  159 	ldw	x, #0x927b
                                    160 ; genSend
      008174 A6 07            [ 1]  161 	ld	a, #0x07
                                    162 ; genCall
      008176 CD 84 B0         [ 4]  163 	call	_TIM3_TimeBaseInit
                           000019   164 	Smain$init$8 ==.
                                    165 ;	./src/main.c: 16: TIM3_Cmd(ENABLE);   //povolí/ spustí TIM3
                                    166 ; genSend
      008179 A6 01            [ 1]  167 	ld	a, #0x01
                                    168 ; genCall
      00817B CD 83 76         [ 4]  169 	call	_TIM3_Cmd
                           00001E   170 	Smain$init$9 ==.
                                    171 ;	./src/main.c: 17: TIM3_ITConfig(TIM3_IT_UPDATE, ENABLE);  //udalost UPDATE u TIM3 zpusobí přerusení
                                    172 ; genIPush
      00817E 4B 01            [ 1]  173 	push	#0x01
                           000020   174 	Smain$init$10 ==.
                                    175 ; genSend
      008180 A6 01            [ 1]  176 	ld	a, #0x01
                                    177 ; genCall
      008182 CD 82 CE         [ 4]  178 	call	_TIM3_ITConfig
                           000025   179 	Smain$init$11 ==.
                           000025   180 	Smain$init$12 ==.
                                    181 ;	./src/main.c: 18: enableInterrupts();     //globalne povoli přerušovací system
                                    182 ;	genInline
      008185 9A               [ 1]  183 	rim
                                    184 ; genLabel
      008186                        185 00101$:
                           000026   186 	Smain$init$13 ==.
                                    187 ;	./src/main.c: 19: }
                                    188 ; genEndFunction
                           000026   189 	Smain$init$14 ==.
                           000026   190 	XG$init$0$0 ==.
      008186 81               [ 4]  191 	ret
                           000027   192 	Smain$init$15 ==.
                           000027   193 	Smain$main$16 ==.
                                    194 ;	./src/main.c: 22: int main(void)
                                    195 ; genLabel
                                    196 ;	-----------------------------------------
                                    197 ;	 function main
                                    198 ;	-----------------------------------------
                                    199 ;	Register assignment might be sub-optimal.
                                    200 ;	Stack space usage: 12 bytes.
      008187                        201 _main:
                           000027   202 	Smain$main$17 ==.
      008187 52 0C            [ 2]  203 	sub	sp, #12
                           000029   204 	Smain$main$18 ==.
                           000029   205 	Smain$main$19 ==.
                                    206 ;	./src/main.c: 24: uint32_t time = 0;
                                    207 ; genAssign
      008189 5F               [ 1]  208 	clrw	x
      00818A 1F 03            [ 2]  209 	ldw	(0x03, sp), x
      00818C 1F 01            [ 2]  210 	ldw	(0x01, sp), x
                           00002E   211 	Smain$main$20 ==.
                                    212 ;	./src/main.c: 26: init();
                                    213 ; genCall
      00818E CD 81 60         [ 4]  214 	call	_init
                           000031   215 	Smain$main$21 ==.
                                    216 ;	./src/main.c: 28: while (1) {
                                    217 ; genLabel
      008191                        218 00104$:
                           000031   219 	Smain$main$22 ==.
                           000031   220 	Smain$main$23 ==.
                                    221 ;	./src/main.c: 29: if (milis() - time > 300){
                                    222 ; genCall
      008191 CD 81 D0         [ 4]  223 	call	_milis
      008194 1F 07            [ 2]  224 	ldw	(0x07, sp), x
      008196 17 05            [ 2]  225 	ldw	(0x05, sp), y
                                    226 ; genMinus
      008198 1E 07            [ 2]  227 	ldw	x, (0x07, sp)
      00819A 72 F0 03         [ 2]  228 	subw	x, (0x03, sp)
      00819D 1F 0B            [ 2]  229 	ldw	(0x0b, sp), x
      00819F 7B 06            [ 1]  230 	ld	a, (0x06, sp)
      0081A1 12 02            [ 1]  231 	sbc	a, (0x02, sp)
      0081A3 6B 0A            [ 1]  232 	ld	(0x0a, sp), a
      0081A5 7B 05            [ 1]  233 	ld	a, (0x05, sp)
      0081A7 12 01            [ 1]  234 	sbc	a, (0x01, sp)
      0081A9 6B 09            [ 1]  235 	ld	(0x09, sp), a
                                    236 ; genCmp
                                    237 ; genCmpTnz
      0081AB AE 01 2C         [ 2]  238 	ldw	x, #0x012c
      0081AE 13 0B            [ 2]  239 	cpw	x, (0x0b, sp)
      0081B0 4F               [ 1]  240 	clr	a
      0081B1 12 0A            [ 1]  241 	sbc	a, (0x0a, sp)
      0081B3 4F               [ 1]  242 	clr	a
      0081B4 12 09            [ 1]  243 	sbc	a, (0x09, sp)
      0081B6 25 03            [ 1]  244 	jrc	00122$
      0081B8 CC 81 91         [ 2]  245 	jp	00104$
      0081BB                        246 00122$:
                                    247 ; skipping generated iCode
                           00005B   248 	Smain$main$24 ==.
                           00005B   249 	Smain$main$25 ==.
                                    250 ;	./src/main.c: 30: time = milis();
                                    251 ; genCall
      0081BB CD 81 D0         [ 4]  252 	call	_milis
      0081BE 1F 03            [ 2]  253 	ldw	(0x03, sp), x
      0081C0 17 01            [ 2]  254 	ldw	(0x01, sp), y
                           000062   255 	Smain$main$26 ==.
                                    256 ;	./src/main.c: 31: REVERSE(DB_LED6);
                                    257 ; genSend
      0081C2 A6 20            [ 1]  258 	ld	a, #0x20
                                    259 ; genSend
      0081C4 AE 50 1E         [ 2]  260 	ldw	x, #0x501e
                                    261 ; genCall
      0081C7 CD 83 12         [ 4]  262 	call	_GPIO_WriteReverse
                           00006A   263 	Smain$main$27 ==.
                                    264 ; genGoto
      0081CA CC 81 91         [ 2]  265 	jp	00104$
                                    266 ; genLabel
      0081CD                        267 00106$:
                           00006D   268 	Smain$main$28 ==.
                                    269 ;	./src/main.c: 36: }
                                    270 ; genEndFunction
      0081CD 5B 0C            [ 2]  271 	addw	sp, #12
                           00006F   272 	Smain$main$29 ==.
                           00006F   273 	Smain$main$30 ==.
                           00006F   274 	XG$main$0$0 ==.
      0081CF 81               [ 4]  275 	ret
                           000070   276 	Smain$main$31 ==.
                                    277 	.area CODE
                                    278 	.area CONST
                                    279 	.area INITIALIZER
                                    280 	.area CABS (ABS)
                                    281 
                                    282 	.area .debug_line (NOLOAD)
      000214 00 00 01 AC            283 	.dw	0,Ldebug_line_end-Ldebug_line_start
      000218                        284 Ldebug_line_start:
      000218 00 02                  285 	.dw	2
      00021A 00 00 00 F0            286 	.dw	0,Ldebug_line_stmt-6-Ldebug_line_start
      00021E 01                     287 	.db	1
      00021F 01                     288 	.db	1
      000220 FB                     289 	.db	-5
      000221 0F                     290 	.db	15
      000222 0A                     291 	.db	10
      000223 00                     292 	.db	0
      000224 01                     293 	.db	1
      000225 01                     294 	.db	1
      000226 01                     295 	.db	1
      000227 01                     296 	.db	1
      000228 00                     297 	.db	0
      000229 00                     298 	.db	0
      00022A 00                     299 	.db	0
      00022B 01                     300 	.db	1
      00022C 2F 75 73 72 2F 6C 6F   301 	.ascii "/usr/local/stow/sdcc-4.4.0/bin/../share/sdcc/include/stm8"
             63 61 6C 2F 73 74 6F
             77 2F 73 64 63 63 2D
             34 2E 34 2E 30 2F 62
             69 6E 2F 2E 2E 2F 73
             68 61 72 65 2F 73 64
             63 63 2F 69 6E 63 6C
             75 64 65 2F 73 74 6D
             38
      000265 00                     302 	.db	0
      000266 2F 75 73 72 2F 6C 6F   303 	.ascii "/usr/local/stow/sdcc-4.4.0/share/sdcc/include/stm8"
             63 61 6C 2F 73 74 6F
             77 2F 73 64 63 63 2D
             34 2E 34 2E 30 2F 73
             68 61 72 65 2F 73 64
             63 63 2F 69 6E 63 6C
             75 64 65 2F 73 74 6D
             38
      000298 00                     304 	.db	0
      000299 2F 75 73 72 2F 6C 6F   305 	.ascii "/usr/local/stow/sdcc-4.4.0/bin/../share/sdcc/include"
             63 61 6C 2F 73 74 6F
             77 2F 73 64 63 63 2D
             34 2E 34 2E 30 2F 62
             69 6E 2F 2E 2E 2F 73
             68 61 72 65 2F 73 64
             63 63 2F 69 6E 63 6C
             75 64 65
      0002CD 00                     306 	.db	0
      0002CE 2F 75 73 72 2F 6C 6F   307 	.ascii "/usr/local/stow/sdcc-4.4.0/share/sdcc/include"
             63 61 6C 2F 73 74 6F
             77 2F 73 64 63 63 2D
             34 2E 34 2E 30 2F 73
             68 61 72 65 2F 73 64
             63 63 2F 69 6E 63 6C
             75 64 65
      0002FB 00                     308 	.db	0
      0002FC 00                     309 	.db	0
      0002FD 2E 2F 73 72 63 2F 6D   310 	.ascii "./src/main.c"
             61 69 6E 2E 63
      000309 00                     311 	.db	0
      00030A 00                     312 	.uleb128	0
      00030B 00                     313 	.uleb128	0
      00030C 00                     314 	.uleb128	0
      00030D 00                     315 	.db	0
      00030E                        316 Ldebug_line_stmt:
      00030E 00                     317 	.db	0
      00030F 05                     318 	.uleb128	5
      000310 02                     319 	.db	2
      000311 00 00 81 60            320 	.dw	0,(Smain$init$0)
      000315 03                     321 	.db	3
      000316 07                     322 	.sleb128	7
      000317 01                     323 	.db	1
      000318 00                     324 	.db	0
      000319 05                     325 	.uleb128	5
      00031A 02                     326 	.db	2
      00031B 00 00 81 60            327 	.dw	0,(Smain$init$2)
      00031F 03                     328 	.db	3
      000320 02                     329 	.sleb128	2
      000321 01                     330 	.db	1
      000322 00                     331 	.db	0
      000323 05                     332 	.uleb128	5
      000324 02                     333 	.db	2
      000325 00 00 81 64            334 	.dw	0,(Smain$init$3)
      000329 03                     335 	.db	3
      00032A 01                     336 	.sleb128	1
      00032B 01                     337 	.db	1
      00032C 00                     338 	.db	0
      00032D 05                     339 	.uleb128	5
      00032E 02                     340 	.db	2
      00032F 00 00 81 67            341 	.dw	0,(Smain$init$4)
      000333 03                     342 	.db	3
      000334 02                     343 	.sleb128	2
      000335 01                     344 	.db	1
      000336 00                     345 	.db	0
      000337 05                     346 	.uleb128	5
      000338 02                     347 	.db	2
      000339 00 00 81 71            348 	.dw	0,(Smain$init$7)
      00033D 03                     349 	.db	3
      00033E 02                     350 	.sleb128	2
      00033F 01                     351 	.db	1
      000340 00                     352 	.db	0
      000341 05                     353 	.uleb128	5
      000342 02                     354 	.db	2
      000343 00 00 81 79            355 	.dw	0,(Smain$init$8)
      000347 03                     356 	.db	3
      000348 01                     357 	.sleb128	1
      000349 01                     358 	.db	1
      00034A 00                     359 	.db	0
      00034B 05                     360 	.uleb128	5
      00034C 02                     361 	.db	2
      00034D 00 00 81 7E            362 	.dw	0,(Smain$init$9)
      000351 03                     363 	.db	3
      000352 01                     364 	.sleb128	1
      000353 01                     365 	.db	1
      000354 00                     366 	.db	0
      000355 05                     367 	.uleb128	5
      000356 02                     368 	.db	2
      000357 00 00 81 85            369 	.dw	0,(Smain$init$12)
      00035B 03                     370 	.db	3
      00035C 01                     371 	.sleb128	1
      00035D 01                     372 	.db	1
      00035E 00                     373 	.db	0
      00035F 05                     374 	.uleb128	5
      000360 02                     375 	.db	2
      000361 00 00 81 86            376 	.dw	0,(Smain$init$13)
      000365 03                     377 	.db	3
      000366 01                     378 	.sleb128	1
      000367 01                     379 	.db	1
      000368 09                     380 	.db	9
      000369 00 01                  381 	.dw	1+Smain$init$14-Smain$init$13
      00036B 00                     382 	.db	0
      00036C 01                     383 	.uleb128	1
      00036D 01                     384 	.db	1
      00036E 00                     385 	.db	0
      00036F 05                     386 	.uleb128	5
      000370 02                     387 	.db	2
      000371 00 00 81 87            388 	.dw	0,(Smain$main$16)
      000375 03                     389 	.db	3
      000376 15                     390 	.sleb128	21
      000377 01                     391 	.db	1
      000378 00                     392 	.db	0
      000379 05                     393 	.uleb128	5
      00037A 02                     394 	.db	2
      00037B 00 00 81 89            395 	.dw	0,(Smain$main$19)
      00037F 03                     396 	.db	3
      000380 02                     397 	.sleb128	2
      000381 01                     398 	.db	1
      000382 00                     399 	.db	0
      000383 05                     400 	.uleb128	5
      000384 02                     401 	.db	2
      000385 00 00 81 8E            402 	.dw	0,(Smain$main$20)
      000389 03                     403 	.db	3
      00038A 02                     404 	.sleb128	2
      00038B 01                     405 	.db	1
      00038C 00                     406 	.db	0
      00038D 05                     407 	.uleb128	5
      00038E 02                     408 	.db	2
      00038F 00 00 81 91            409 	.dw	0,(Smain$main$21)
      000393 03                     410 	.db	3
      000394 02                     411 	.sleb128	2
      000395 01                     412 	.db	1
      000396 00                     413 	.db	0
      000397 05                     414 	.uleb128	5
      000398 02                     415 	.db	2
      000399 00 00 81 91            416 	.dw	0,(Smain$main$23)
      00039D 03                     417 	.db	3
      00039E 01                     418 	.sleb128	1
      00039F 01                     419 	.db	1
      0003A0 00                     420 	.db	0
      0003A1 05                     421 	.uleb128	5
      0003A2 02                     422 	.db	2
      0003A3 00 00 81 BB            423 	.dw	0,(Smain$main$25)
      0003A7 03                     424 	.db	3
      0003A8 01                     425 	.sleb128	1
      0003A9 01                     426 	.db	1
      0003AA 00                     427 	.db	0
      0003AB 05                     428 	.uleb128	5
      0003AC 02                     429 	.db	2
      0003AD 00 00 81 C2            430 	.dw	0,(Smain$main$26)
      0003B1 03                     431 	.db	3
      0003B2 01                     432 	.sleb128	1
      0003B3 01                     433 	.db	1
      0003B4 00                     434 	.db	0
      0003B5 05                     435 	.uleb128	5
      0003B6 02                     436 	.db	2
      0003B7 00 00 81 CD            437 	.dw	0,(Smain$main$28)
      0003BB 03                     438 	.db	3
      0003BC 05                     439 	.sleb128	5
      0003BD 01                     440 	.db	1
      0003BE 09                     441 	.db	9
      0003BF 00 03                  442 	.dw	1+Smain$main$30-Smain$main$28
      0003C1 00                     443 	.db	0
      0003C2 01                     444 	.uleb128	1
      0003C3 01                     445 	.db	1
      0003C4                        446 Ldebug_line_end:
                                    447 
                                    448 	.area .debug_loc (NOLOAD)
      0001DC                        449 Ldebug_loc_start:
      0001DC 00 00 81 CF            450 	.dw	0,(Smain$main$29)
      0001E0 00 00 81 D0            451 	.dw	0,(Smain$main$31)
      0001E4 00 02                  452 	.dw	2
      0001E6 78                     453 	.db	120
      0001E7 01                     454 	.sleb128	1
      0001E8 00 00 81 89            455 	.dw	0,(Smain$main$18)
      0001EC 00 00 81 CF            456 	.dw	0,(Smain$main$29)
      0001F0 00 02                  457 	.dw	2
      0001F2 78                     458 	.db	120
      0001F3 0D                     459 	.sleb128	13
      0001F4 00 00 81 87            460 	.dw	0,(Smain$main$17)
      0001F8 00 00 81 89            461 	.dw	0,(Smain$main$18)
      0001FC 00 02                  462 	.dw	2
      0001FE 78                     463 	.db	120
      0001FF 01                     464 	.sleb128	1
      000200 00 00 00 00            465 	.dw	0,0
      000204 00 00 00 00            466 	.dw	0,0
      000208 00 00 81 85            467 	.dw	0,(Smain$init$11)
      00020C 00 00 81 87            468 	.dw	0,(Smain$init$15)
      000210 00 02                  469 	.dw	2
      000212 78                     470 	.db	120
      000213 01                     471 	.sleb128	1
      000214 00 00 81 80            472 	.dw	0,(Smain$init$10)
      000218 00 00 81 85            473 	.dw	0,(Smain$init$11)
      00021C 00 02                  474 	.dw	2
      00021E 78                     475 	.db	120
      00021F 02                     476 	.sleb128	2
      000220 00 00 81 71            477 	.dw	0,(Smain$init$6)
      000224 00 00 81 80            478 	.dw	0,(Smain$init$10)
      000228 00 02                  479 	.dw	2
      00022A 78                     480 	.db	120
      00022B 01                     481 	.sleb128	1
      00022C 00 00 81 69            482 	.dw	0,(Smain$init$5)
      000230 00 00 81 71            483 	.dw	0,(Smain$init$6)
      000234 00 02                  484 	.dw	2
      000236 78                     485 	.db	120
      000237 02                     486 	.sleb128	2
      000238 00 00 81 60            487 	.dw	0,(Smain$init$1)
      00023C 00 00 81 69            488 	.dw	0,(Smain$init$5)
      000240 00 02                  489 	.dw	2
      000242 78                     490 	.db	120
      000243 01                     491 	.sleb128	1
      000244 00 00 00 00            492 	.dw	0,0
      000248 00 00 00 00            493 	.dw	0,0
                                    494 
                                    495 	.area .debug_abbrev (NOLOAD)
      000077                        496 Ldebug_abbrev:
      000077 01                     497 	.uleb128	1
      000078 11                     498 	.uleb128	17
      000079 01                     499 	.db	1
      00007A 03                     500 	.uleb128	3
      00007B 08                     501 	.uleb128	8
      00007C 10                     502 	.uleb128	16
      00007D 06                     503 	.uleb128	6
      00007E 13                     504 	.uleb128	19
      00007F 0B                     505 	.uleb128	11
      000080 25                     506 	.uleb128	37
      000081 08                     507 	.uleb128	8
      000082 00                     508 	.uleb128	0
      000083 00                     509 	.uleb128	0
      000084 02                     510 	.uleb128	2
      000085 2E                     511 	.uleb128	46
      000086 00                     512 	.db	0
      000087 03                     513 	.uleb128	3
      000088 08                     514 	.uleb128	8
      000089 11                     515 	.uleb128	17
      00008A 01                     516 	.uleb128	1
      00008B 12                     517 	.uleb128	18
      00008C 01                     518 	.uleb128	1
      00008D 3F                     519 	.uleb128	63
      00008E 0C                     520 	.uleb128	12
      00008F 40                     521 	.uleb128	64
      000090 06                     522 	.uleb128	6
      000091 00                     523 	.uleb128	0
      000092 00                     524 	.uleb128	0
      000093 03                     525 	.uleb128	3
      000094 24                     526 	.uleb128	36
      000095 00                     527 	.db	0
      000096 03                     528 	.uleb128	3
      000097 08                     529 	.uleb128	8
      000098 0B                     530 	.uleb128	11
      000099 0B                     531 	.uleb128	11
      00009A 3E                     532 	.uleb128	62
      00009B 0B                     533 	.uleb128	11
      00009C 00                     534 	.uleb128	0
      00009D 00                     535 	.uleb128	0
      00009E 04                     536 	.uleb128	4
      00009F 2E                     537 	.uleb128	46
      0000A0 01                     538 	.db	1
      0000A1 01                     539 	.uleb128	1
      0000A2 13                     540 	.uleb128	19
      0000A3 03                     541 	.uleb128	3
      0000A4 08                     542 	.uleb128	8
      0000A5 11                     543 	.uleb128	17
      0000A6 01                     544 	.uleb128	1
      0000A7 12                     545 	.uleb128	18
      0000A8 01                     546 	.uleb128	1
      0000A9 3F                     547 	.uleb128	63
      0000AA 0C                     548 	.uleb128	12
      0000AB 40                     549 	.uleb128	64
      0000AC 06                     550 	.uleb128	6
      0000AD 49                     551 	.uleb128	73
      0000AE 13                     552 	.uleb128	19
      0000AF 00                     553 	.uleb128	0
      0000B0 00                     554 	.uleb128	0
      0000B1 05                     555 	.uleb128	5
      0000B2 0B                     556 	.uleb128	11
      0000B3 01                     557 	.db	1
      0000B4 01                     558 	.uleb128	1
      0000B5 13                     559 	.uleb128	19
      0000B6 11                     560 	.uleb128	17
      0000B7 01                     561 	.uleb128	1
      0000B8 00                     562 	.uleb128	0
      0000B9 00                     563 	.uleb128	0
      0000BA 06                     564 	.uleb128	6
      0000BB 0B                     565 	.uleb128	11
      0000BC 00                     566 	.db	0
      0000BD 11                     567 	.uleb128	17
      0000BE 01                     568 	.uleb128	1
      0000BF 12                     569 	.uleb128	18
      0000C0 01                     570 	.uleb128	1
      0000C1 00                     571 	.uleb128	0
      0000C2 00                     572 	.uleb128	0
      0000C3 07                     573 	.uleb128	7
      0000C4 34                     574 	.uleb128	52
      0000C5 00                     575 	.db	0
      0000C6 02                     576 	.uleb128	2
      0000C7 0A                     577 	.uleb128	10
      0000C8 03                     578 	.uleb128	3
      0000C9 08                     579 	.uleb128	8
      0000CA 49                     580 	.uleb128	73
      0000CB 13                     581 	.uleb128	19
      0000CC 00                     582 	.uleb128	0
      0000CD 00                     583 	.uleb128	0
      0000CE 00                     584 	.uleb128	0
                                    585 
                                    586 	.area .debug_info (NOLOAD)
      0003DC 00 00 00 9C            587 	.dw	0,Ldebug_info_end-Ldebug_info_start
      0003E0                        588 Ldebug_info_start:
      0003E0 00 02                  589 	.dw	2
      0003E2 00 00 00 77            590 	.dw	0,(Ldebug_abbrev)
      0003E6 04                     591 	.db	4
      0003E7 01                     592 	.uleb128	1
      0003E8 2E 2F 73 72 63 2F 6D   593 	.ascii "./src/main.c"
             61 69 6E 2E 63
      0003F4 00                     594 	.db	0
      0003F5 00 00 02 14            595 	.dw	0,(Ldebug_line_start+-4)
      0003F9 01                     596 	.db	1
      0003FA 53 44 43 43 20 76 65   597 	.ascii "SDCC version 4.4.0 #14620"
             72 73 69 6F 6E 20 34
             2E 34 2E 30 20 23 31
             34 36 32 30
      000413 00                     598 	.db	0
      000414 02                     599 	.uleb128	2
      000415 69 6E 69 74            600 	.ascii "init"
      000419 00                     601 	.db	0
      00041A 00 00 81 60            602 	.dw	0,(_init)
      00041E 00 00 81 87            603 	.dw	0,(XG$init$0$0+1)
      000422 01                     604 	.db	1
      000423 00 00 02 08            605 	.dw	0,(Ldebug_loc_start+44)
      000427 03                     606 	.uleb128	3
      000428 69 6E 74               607 	.ascii "int"
      00042B 00                     608 	.db	0
      00042C 02                     609 	.db	2
      00042D 05                     610 	.db	5
      00042E 04                     611 	.uleb128	4
      00042F 00 00 00 8E            612 	.dw	0,142
      000433 6D 61 69 6E            613 	.ascii "main"
      000437 00                     614 	.db	0
      000438 00 00 81 87            615 	.dw	0,(_main)
      00043C 00 00 81 D0            616 	.dw	0,(XG$main$0$0+1)
      000440 01                     617 	.db	1
      000441 00 00 01 DC            618 	.dw	0,(Ldebug_loc_start)
      000445 00 00 00 4B            619 	.dw	0,75
      000449 05                     620 	.uleb128	5
      00044A 00 00 00 80            621 	.dw	0,128
      00044E 00 00 81 91            622 	.dw	0,(Smain$main$22)
      000452 06                     623 	.uleb128	6
      000453 00 00 81 BB            624 	.dw	0,(Smain$main$24)
      000457 00 00 81 CA            625 	.dw	0,(Smain$main$27)
      00045B 00                     626 	.uleb128	0
      00045C 07                     627 	.uleb128	7
      00045D 02                     628 	.db	2
      00045E 91                     629 	.db	145
      00045F 74                     630 	.sleb128	-12
      000460 74 69 6D 65            631 	.ascii "time"
      000464 00                     632 	.db	0
      000465 00 00 00 8E            633 	.dw	0,142
      000469 00                     634 	.uleb128	0
      00046A 03                     635 	.uleb128	3
      00046B 75 6E 73 69 67 6E 65   636 	.ascii "unsigned long"
             64 20 6C 6F 6E 67
      000478 00                     637 	.db	0
      000479 04                     638 	.db	4
      00047A 07                     639 	.db	7
      00047B 00                     640 	.uleb128	0
      00047C                        641 Ldebug_info_end:
                                    642 
                                    643 	.area .debug_pubnames (NOLOAD)
      00002C 00 00 00 20            644 	.dw	0,Ldebug_pubnames_end-Ldebug_pubnames_start
      000030                        645 Ldebug_pubnames_start:
      000030 00 02                  646 	.dw	2
      000032 00 00 03 DC            647 	.dw	0,(Ldebug_info_start-4)
      000036 00 00 00 A0            648 	.dw	0,4+Ldebug_info_end-Ldebug_info_start
      00003A 00 00 00 38            649 	.dw	0,56
      00003E 69 6E 69 74            650 	.ascii "init"
      000042 00                     651 	.db	0
      000043 00 00 00 52            652 	.dw	0,82
      000047 6D 61 69 6E            653 	.ascii "main"
      00004B 00                     654 	.db	0
      00004C 00 00 00 00            655 	.dw	0,0
      000050                        656 Ldebug_pubnames_end:
                                    657 
                                    658 	.area .debug_frame (NOLOAD)
      00019C 00 00                  659 	.dw	0
      00019E 00 10                  660 	.dw	Ldebug_CIE0_end-Ldebug_CIE0_start
      0001A0                        661 Ldebug_CIE0_start:
      0001A0 FF FF                  662 	.dw	0xffff
      0001A2 FF FF                  663 	.dw	0xffff
      0001A4 01                     664 	.db	1
      0001A5 00                     665 	.db	0
      0001A6 01                     666 	.uleb128	1
      0001A7 7F                     667 	.sleb128	-1
      0001A8 09                     668 	.db	9
      0001A9 0C                     669 	.db	12
      0001AA 08                     670 	.uleb128	8
      0001AB 02                     671 	.uleb128	2
      0001AC 89                     672 	.db	137
      0001AD 01                     673 	.uleb128	1
      0001AE 00                     674 	.db	0
      0001AF 00                     675 	.db	0
      0001B0                        676 Ldebug_CIE0_end:
      0001B0 00 00 00 24            677 	.dw	0,36
      0001B4 00 00 01 9C            678 	.dw	0,(Ldebug_CIE0_start-4)
      0001B8 00 00 81 87            679 	.dw	0,(Smain$main$17)	;initial loc
      0001BC 00 00 00 49            680 	.dw	0,Smain$main$31-Smain$main$17
      0001C0 01                     681 	.db	1
      0001C1 00 00 81 87            682 	.dw	0,(Smain$main$17)
      0001C5 0E                     683 	.db	14
      0001C6 02                     684 	.uleb128	2
      0001C7 01                     685 	.db	1
      0001C8 00 00 81 89            686 	.dw	0,(Smain$main$18)
      0001CC 0E                     687 	.db	14
      0001CD 0E                     688 	.uleb128	14
      0001CE 01                     689 	.db	1
      0001CF 00 00 81 CF            690 	.dw	0,(Smain$main$29)
      0001D3 0E                     691 	.db	14
      0001D4 02                     692 	.uleb128	2
      0001D5 00                     693 	.db	0
      0001D6 00                     694 	.db	0
      0001D7 00                     695 	.db	0
                                    696 
                                    697 	.area .debug_frame (NOLOAD)
      0001D8 00 00                  698 	.dw	0
      0001DA 00 10                  699 	.dw	Ldebug_CIE1_end-Ldebug_CIE1_start
      0001DC                        700 Ldebug_CIE1_start:
      0001DC FF FF                  701 	.dw	0xffff
      0001DE FF FF                  702 	.dw	0xffff
      0001E0 01                     703 	.db	1
      0001E1 00                     704 	.db	0
      0001E2 01                     705 	.uleb128	1
      0001E3 7F                     706 	.sleb128	-1
      0001E4 09                     707 	.db	9
      0001E5 0C                     708 	.db	12
      0001E6 08                     709 	.uleb128	8
      0001E7 02                     710 	.uleb128	2
      0001E8 89                     711 	.db	137
      0001E9 01                     712 	.uleb128	1
      0001EA 00                     713 	.db	0
      0001EB 00                     714 	.db	0
      0001EC                        715 Ldebug_CIE1_end:
      0001EC 00 00 00 30            716 	.dw	0,48
      0001F0 00 00 01 D8            717 	.dw	0,(Ldebug_CIE1_start-4)
      0001F4 00 00 81 60            718 	.dw	0,(Smain$init$1)	;initial loc
      0001F8 00 00 00 27            719 	.dw	0,Smain$init$15-Smain$init$1
      0001FC 01                     720 	.db	1
      0001FD 00 00 81 60            721 	.dw	0,(Smain$init$1)
      000201 0E                     722 	.db	14
      000202 02                     723 	.uleb128	2
      000203 01                     724 	.db	1
      000204 00 00 81 69            725 	.dw	0,(Smain$init$5)
      000208 0E                     726 	.db	14
      000209 03                     727 	.uleb128	3
      00020A 01                     728 	.db	1
      00020B 00 00 81 71            729 	.dw	0,(Smain$init$6)
      00020F 0E                     730 	.db	14
      000210 02                     731 	.uleb128	2
      000211 01                     732 	.db	1
      000212 00 00 81 80            733 	.dw	0,(Smain$init$10)
      000216 0E                     734 	.db	14
      000217 03                     735 	.uleb128	3
      000218 01                     736 	.db	1
      000219 00 00 81 85            737 	.dw	0,(Smain$init$11)
      00021D 0E                     738 	.db	14
      00021E 02                     739 	.uleb128	2
      00021F 00                     740 	.db	0
