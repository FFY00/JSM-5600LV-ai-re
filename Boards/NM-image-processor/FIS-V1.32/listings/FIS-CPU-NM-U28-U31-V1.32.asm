  E0000  .fill 65536 x FF

; ---------------- bus_message   linear F0000
; main loop: one message from the bus, finds its routine
; called from F000:21CB
bus_message:
  F000:0000  55             push bp
  F000:0001  8bec           mov bp, sp
  F000:0003  1e             push ds
  F000:0004  b84000         mov ax, 0x40
  F000:0007  8ed8           mov ds, ax
  F000:0009  57             push di
  F000:000A  9a0900b8f8     lcall bus_is_empty
  F000:000F  0ac0           or al, al
  F000:0011  7403           je loc_F000_0016
  F000:0013  e9a906         jmp loc_F000_06BF
loc_F000_0016:
  F000:0016  b82a14         mov ax, 0x142a                         ; message
  F000:0019  1e             push ds
  F000:001A  50             push ax
  F000:001B  9a0800a7f8     lcall bus_get_message
  F000:0020  83c404         add sp, 4
  F000:0023  a02a14         mov al, byte ptr [0x142a]              ; message
  F000:0026  2ae4           sub ah, ah
  F000:0028  0e             push cs
  F000:0029  07             pop es
  F000:002A  bf3e00         mov di, 0x3e
  F000:002D  b94800         mov cx, 0x48
  F000:0030  f2ae           repne scasb al, byte ptr es:[di]
  F000:0032  7403           je loc_F000_0037
  F000:0034  e98806         jmp loc_F000_06BF
loc_F000_0037:
  F000:0037  2bf9           sub di, cx
  F000:0039  2effa58e00     jmp word ptr cs:[di + 0x8e]
  F000:003E  .db 1E 1F 3D 3F 40 41 42 43 44 45 46 47 48 49 4A 4B 4D 4E 4F 50 51 52 53 54 57 59 5C 5E 5F 61 62 63 64 65 66 67 68 6B 6E 70 71 72 73 74 75 77 78 80 81 82 83 84 85 86 87 88 89 8A 8B 8C 8D 8E 8F 90 91 92 94 95 96 97 98 EF   ; searched values
  ; jump table, 72 entries
  F000:0086  .dw loc_F000_0116   ; 0, value 1E
  F000:0088  .dw loc_F000_01E7   ; 1, value 1F
  F000:008A  .dw loc_F000_024E   ; 2, value 3D
  F000:008C  .dw loc_F000_026C   ; 3, value 3F
  F000:008E  .dw loc_F000_0278   ; 4, value 40
  F000:0090  .dw loc_F000_0284   ; 5, value 41
  F000:0092  .dw loc_F000_0290   ; 6, value 42
  F000:0094  .dw loc_F000_029C   ; 7, value 43
  F000:0096  .dw loc_F000_02A8   ; 8, value 44
  F000:0098  .dw loc_F000_02B4   ; 9, value 45
  F000:009A  .dw loc_F000_02C0   ; 10, value 46
  F000:009C  .dw loc_F000_02CC   ; 11, value 47
  F000:009E  .dw loc_F000_02D8   ; 12, value 48
  F000:00A0  .dw loc_F000_02E4   ; 13, value 49
  F000:00A2  .dw loc_F000_02F0   ; 14, value 4A
  F000:00A4  .dw loc_F000_02FC   ; 15, value 4B
  F000:00A6  .dw loc_F000_0308   ; 16, value 4D
  F000:00A8  .dw loc_F000_0314   ; 17, value 4E
  F000:00AA  .dw loc_F000_0320   ; 18, value 4F
  F000:00AC  .dw loc_F000_032C   ; 19, value 50
  F000:00AE  .dw loc_F000_0338   ; 20, value 51
  F000:00B0  .dw loc_F000_0344   ; 21, value 52
  F000:00B2  .dw loc_F000_0350   ; 22, value 53
  F000:00B4  .dw loc_F000_035C   ; 23, value 54
  F000:00B6  .dw loc_F000_0368   ; 24, value 57
  F000:00B8  .dw loc_F000_038A   ; 25, value 59
  F000:00BA  .dw loc_F000_0396   ; 26, value 5C
  F000:00BC  .dw loc_F000_03A2   ; 27, value 5E
  F000:00BE  .dw loc_F000_03AE   ; 28, value 5F
  F000:00C0  .dw loc_F000_03BA   ; 29, value 61
  F000:00C2  .dw loc_F000_03C6   ; 30, value 62
  F000:00C4  .dw loc_F000_03D2   ; 31, value 63
  F000:00C6  .dw loc_F000_03DE   ; 32, value 64
  F000:00C8  .dw loc_F000_03EA   ; 33, value 65
  F000:00CA  .dw loc_F000_03F6   ; 34, value 66
  F000:00CC  .dw loc_F000_0414   ; 35, value 67
  F000:00CE  .dw loc_F000_0420   ; 36, value 68
  F000:00D0  .dw loc_F000_042C   ; 37, value 6B
  F000:00D2  .dw loc_F000_0439   ; 38, value 6E
  F000:00D4  .dw loc_F000_0468   ; 39, value 70
  F000:00D6  .dw loc_F000_0474   ; 40, value 71
  F000:00D8  .dw loc_F000_0556   ; 41, value 72
  F000:00DA  .dw loc_F000_0562   ; 42, value 73
  F000:00DC  .dw loc_F000_056E   ; 43, value 74
  F000:00DE  .dw loc_F000_057A   ; 44, value 75
  F000:00E0  .dw loc_F000_0586   ; 45, value 77
  F000:00E2  .dw loc_F000_0592   ; 46, value 78
  F000:00E4  .dw loc_F000_059E   ; 47, value 80
  F000:00E6  .dw loc_F000_05AA   ; 48, value 81
  F000:00E8  .dw loc_F000_05B6   ; 49, value 82
  F000:00EA  .dw loc_F000_05C2   ; 50, value 83
  F000:00EC  .dw loc_F000_05CE   ; 51, value 84
  F000:00EE  .dw loc_F000_05DA   ; 52, value 85
  F000:00F0  .dw loc_F000_05E6   ; 53, value 86
  F000:00F2  .dw loc_F000_05F2   ; 54, value 87
  F000:00F4  .dw loc_F000_05FE   ; 55, value 88
  F000:00F6  .dw loc_F000_060A   ; 56, value 89
  F000:00F8  .dw loc_F000_0616   ; 57, value 8A
  F000:00FA  .dw loc_F000_0622   ; 58, value 8B
  F000:00FC  .dw loc_F000_062E   ; 59, value 8C
  F000:00FE  .dw loc_F000_063A   ; 60, value 8D
  F000:0100  .dw loc_F000_0645   ; 61, value 8E
  F000:0102  .dw loc_F000_0650   ; 62, value 8F
  F000:0104  .dw loc_F000_065B   ; 63, value 90
  F000:0106  .dw loc_F000_0666   ; 64, value 91
  F000:0108  .dw loc_F000_0671   ; 65, value 92
  F000:010A  .dw loc_F000_067C   ; 66, value 94
  F000:010C  .dw loc_F000_0687   ; 67, value 95
  F000:010E  .dw loc_F000_0692   ; 68, value 96
  F000:0110  .dw loc_F000_069D   ; 69, value 97
  F000:0112  .dw loc_F000_06A8   ; 70, value 98
  F000:0114  .dw loc_F000_06B3   ; 71, value EF
loc_F000_0116:
  F000:0116  a02b14         mov al, byte ptr [0x142b]
  F000:0119  2ae4           sub ah, ah
  F000:011B  0e             push cs
  F000:011C  07             pop es
  F000:011D  bf3001         mov di, 0x130
  F000:0120  b91100         mov cx, 0x11
  F000:0123  f2ae           repne scasb al, byte ptr es:[di]
  F000:0125  7403           je loc_F000_012A
  F000:0127  e99505         jmp loc_F000_06BF
loc_F000_012A:
  F000:012A  2bf9           sub di, cx
  F000:012C  2eff6520       jmp word ptr cs:[di + 0x20]
  F000:0130  .db 10 11 12 13 14 15 16 80 81 82 83 84 85 86 87 8E 8F   ; searched values
  ; jump table, 17 entries
  F000:0141  .dw loc_F000_0163   ; 0, value 10
  F000:0143  .dw loc_F000_0163   ; 1, value 11
  F000:0145  .dw loc_F000_0163   ; 2, value 12
  F000:0147  .dw loc_F000_0163   ; 3, value 13
  F000:0149  .dw loc_F000_0163   ; 4, value 14
  F000:014B  .dw loc_F000_0163   ; 5, value 15
  F000:014D  .dw loc_F000_0163   ; 6, value 16
  F000:014F  .dw loc_F000_016F   ; 7, value 80
  F000:0151  .dw loc_F000_017B   ; 8, value 81
  F000:0153  .dw loc_F000_0187   ; 9, value 82
  F000:0155  .dw loc_F000_0193   ; 10, value 83
  F000:0157  .dw loc_F000_019F   ; 11, value 84
  F000:0159  .dw loc_F000_01AB   ; 12, value 85
  F000:015B  .dw loc_F000_01B7   ; 13, value 86
  F000:015D  .dw loc_F000_01C3   ; 14, value 87
  F000:015F  .dw loc_F000_01CF   ; 15, value 8E
  F000:0161  .dw loc_F000_01DB   ; 16, value 8F
loc_F000_0163:
  F000:0163  b82a14         mov ax, 0x142a                         ; message
  F000:0166  1e             push ds
  F000:0167  50             push ax
  F000:0168  0e             push cs
  F000:0169  e85f1d         call msg_1E10
  F000:016C  e94d05         jmp loc_F000_06BC
loc_F000_016F:
  F000:016F  b82a14         mov ax, 0x142a                         ; message
  F000:0172  1e             push ds
  F000:0173  50             push ax
  F000:0174  0e             push cs
  F000:0175  e84b05         call msg_1E80_gun_bias_adj
  F000:0178  e94105         jmp loc_F000_06BC
loc_F000_017B:
  F000:017B  b82a14         mov ax, 0x142a                         ; message
  F000:017E  1e             push ds
  F000:017F  50             push ax
  F000:0180  0e             push cs
  F000:0181  e86e05         call msg_1E81
  F000:0184  e93505         jmp loc_F000_06BC
loc_F000_0187:
  F000:0187  b82a14         mov ax, 0x142a                         ; message
  F000:018A  1e             push ds
  F000:018B  50             push ax
  F000:018C  0e             push cs
  F000:018D  e89105         call msg_1E82
  F000:0190  e92905         jmp loc_F000_06BC
loc_F000_0193:
  F000:0193  b82a14         mov ax, 0x142a                         ; message
  F000:0196  1e             push ds
  F000:0197  50             push ax
  F000:0198  0e             push cs
  F000:0199  e8b405         call msg_1E83
  F000:019C  e91d05         jmp loc_F000_06BC
loc_F000_019F:
  F000:019F  b82a14         mov ax, 0x142a                         ; message
  F000:01A2  1e             push ds
  F000:01A3  50             push ax
  F000:01A4  0e             push cs
  F000:01A5  e8d705         call msg_1E84_OL_WD
  F000:01A8  e91105         jmp loc_F000_06BC
loc_F000_01AB:
  F000:01AB  b82a14         mov ax, 0x142a                         ; message
  F000:01AE  1e             push ds
  F000:01AF  50             push ax
  F000:01B0  0e             push cs
  F000:01B1  e80c06         call msg_1E85_ZsensorOff
  F000:01B4  e90505         jmp loc_F000_06BC
loc_F000_01B7:
  F000:01B7  b82a14         mov ax, 0x142a                         ; message
  F000:01BA  1e             push ds
  F000:01BB  50             push ax
  F000:01BC  0e             push cs
  F000:01BD  e83606         call msg_1E86_VideoOff
  F000:01C0  e9f904         jmp loc_F000_06BC
loc_F000_01C3:
  F000:01C3  b82a14         mov ax, 0x142a                         ; message
  F000:01C6  1e             push ds
  F000:01C7  50             push ax
  F000:01C8  0e             push cs
  F000:01C9  e86006         call msg_1E87_Zsensor_A_D
  F000:01CC  e9ed04         jmp loc_F000_06BC
loc_F000_01CF:
  F000:01CF  b82a14         mov ax, 0x142a                         ; message
  F000:01D2  1e             push ds
  F000:01D3  50             push ax
  F000:01D4  0e             push cs
  F000:01D5  e88a06         call msg_1E8E
  F000:01D8  e9e104         jmp loc_F000_06BC
loc_F000_01DB:
  F000:01DB  b82a14         mov ax, 0x142a                         ; message
  F000:01DE  1e             push ds
  F000:01DF  50             push ax
  F000:01E0  0e             push cs
  F000:01E1  e89d06         call msg_1E8F
  F000:01E4  e9d504         jmp loc_F000_06BC
loc_F000_01E7:
  F000:01E7  8a1e2b14       mov bl, byte ptr [0x142b]
  F000:01EB  2aff           sub bh, bh
  F000:01ED  83fb0a         cmp bx, 0xa
  F000:01F0  7603           jbe loc_F000_01F5
  F000:01F2  e9ca04         jmp loc_F000_06BF
loc_F000_01F5:
  F000:01F5  d1e3           shl bx, 1
  F000:01F7  2effa7fc01     jmp word ptr cs:[bx + 0x1fc]
  ; jump table, 11 entries
  F000:01FC  .dw loc_F000_0212   ; 0
  F000:01FE  .dw loc_F000_021E   ; 1
  F000:0200  .dw loc_F000_06BF   ; 2
  F000:0202  .dw loc_F000_022A   ; 3
  F000:0204  .dw loc_F000_06BF   ; 4
  F000:0206  .dw loc_F000_06BF   ; 5
  F000:0208  .dw loc_F000_0236   ; 6
  F000:020A  .dw loc_F000_06BF   ; 7
  F000:020C  .dw loc_F000_06BF   ; 8
  F000:020E  .dw loc_F000_06BF   ; 9
  F000:0210  .dw loc_F000_0242   ; 10
loc_F000_0212:
  F000:0212  b82a14         mov ax, 0x142a                         ; message
  F000:0215  1e             push ds
  F000:0216  50             push ax
  F000:0217  0e             push cs
  F000:0218  e87c08         call msg_1F00_wd
  F000:021B  e99e04         jmp loc_F000_06BC
loc_F000_021E:
  F000:021E  b82a14         mov ax, 0x142a                         ; message
  F000:0221  1e             push ds
  F000:0222  50             push ax
  F000:0223  0e             push cs
  F000:0224  e87906         call msg_1F01
  F000:0227  e99204         jmp loc_F000_06BC
loc_F000_022A:
  F000:022A  b82a14         mov ax, 0x142a                         ; message
  F000:022D  1e             push ds
  F000:022E  50             push ax
  F000:022F  0e             push cs
  F000:0230  e85407         call msg_1F03
  F000:0233  e98604         jmp loc_F000_06BC
loc_F000_0236:
  F000:0236  b82a14         mov ax, 0x142a                         ; message
  F000:0239  1e             push ds
  F000:023A  50             push ax
  F000:023B  0e             push cs
  F000:023C  e8e306         call msg_1F06
  F000:023F  e97a04         jmp loc_F000_06BC
loc_F000_0242:
  F000:0242  b82a14         mov ax, 0x142a                         ; message
  F000:0245  1e             push ds
  F000:0246  50             push ax
  F000:0247  0e             push cs
  F000:0248  e89606         call msg_1F0A
  F000:024B  e96e04         jmp loc_F000_06BC
loc_F000_024E:
  F000:024E  803e2b14ff     cmp byte ptr [0x142b], 0xff
  F000:0253  7512           jne loc_F000_0267
  F000:0255  2bc0           sub ax, ax
loc_F000_0257:
  F000:0257  50             push ax
  F000:0258  9a1e27b8f2     lcall set_reg_65_FineShiftMode
  F000:025D  44             inc sp
  F000:025E  44             inc sp
  F000:025F  9ab631b8f2     lcall mark_something_new
  F000:0264  e95804         jmp loc_F000_06BF
loc_F000_0267:
  F000:0267  b80100         mov ax, 1
  F000:026A  ebeb           jmp loc_F000_0257
loc_F000_026C:
  F000:026C  b82a14         mov ax, 0x142a                         ; message
  F000:026F  1e             push ds
  F000:0270  50             push ax
  F000:0271  0e             push cs
  F000:0272  e82905         call msg_3F_WdZsensor
  F000:0275  e94404         jmp loc_F000_06BC
loc_F000_0278:
  F000:0278  b82a14         mov ax, 0x142a                         ; message
  F000:027B  1e             push ds
  F000:027C  50             push ax
  F000:027D  0e             push cs
  F000:027E  e8f608         call msg_40_HT
  F000:0281  e93804         jmp loc_F000_06BC
loc_F000_0284:
  F000:0284  b82a14         mov ax, 0x142a                         ; message
  F000:0287  1e             push ds
  F000:0288  50             push ax
  F000:0289  0e             push cs
  F000:028A  e85d0f         call msg_41_AGC
  F000:028D  e92c04         jmp loc_F000_06BC
loc_F000_0290:
  F000:0290  b82a14         mov ax, 0x142a                         ; message
  F000:0293  1e             push ds
  F000:0294  50             push ax
  F000:0295  0e             push cs
  F000:0296  e82609         call msg_42_evac_request
  F000:0299  e92004         jmp loc_F000_06BC
loc_F000_029C:
  F000:029C  b82a14         mov ax, 0x142a                         ; message
  F000:029F  1e             push ds
  F000:02A0  50             push ax
  F000:02A1  0e             push cs
  F000:02A2  e8ba09         call msg_43_VentPermission
  F000:02A5  e91404         jmp loc_F000_06BC
loc_F000_02A8:
  F000:02A8  b82a14         mov ax, 0x142a                         ; message
  F000:02AB  1e             push ds
  F000:02AC  50             push ax
  F000:02AD  0e             push cs
  F000:02AE  e8e609         call msg_44_vacuum_mode
  F000:02B1  e90804         jmp loc_F000_06BC
loc_F000_02B4:
  F000:02B4  b82a14         mov ax, 0x142a                         ; message
  F000:02B7  1e             push ds
  F000:02B8  50             push ax
  F000:02B9  0e             push cs
  F000:02BA  e8760a         call msg_45_AlcEvacPermission
  F000:02BD  e9fc03         jmp loc_F000_06BC
loc_F000_02C0:
  F000:02C0  b82a14         mov ax, 0x142a                         ; message
  F000:02C3  1e             push ds
  F000:02C4  50             push ax
  F000:02C5  0e             push cs
  F000:02C6  e8a20a         call msg_46_AlcVentPermission
  F000:02C9  e9f003         jmp loc_F000_06BC
loc_F000_02CC:
  F000:02CC  b82a14         mov ax, 0x142a                         ; message
  F000:02CF  1e             push ds
  F000:02D0  50             push ax
  F000:02D1  0e             push cs
  F000:02D2  e8120b         call msg_47_BeamBlank
  F000:02D5  e9e403         jmp loc_F000_06BC
loc_F000_02D8:
  F000:02D8  b82a14         mov ax, 0x142a                         ; message
  F000:02DB  1e             push ds
  F000:02DC  50             push ax
  F000:02DD  0e             push cs
  F000:02DE  e84e0b         call msg_48_OLCL_RESET
  F000:02E1  e9d803         jmp loc_F000_06BC
loc_F000_02E4:
  F000:02E4  b82a14         mov ax, 0x142a                         ; message
  F000:02E7  1e             push ds
  F000:02E8  50             push ax
  F000:02E9  0e             push cs
  F000:02EA  e8970b         call msg_49_OLWobb
  F000:02ED  e9cc03         jmp loc_F000_06BC
loc_F000_02F0:
  F000:02F0  b82a14         mov ax, 0x142a                         ; message
  F000:02F3  1e             push ds
  F000:02F4  50             push ax
  F000:02F5  0e             push cs
  F000:02F6  e8d30b         call msg_4A_DFC
  F000:02F9  e9c003         jmp loc_F000_06BC
loc_F000_02FC:
  F000:02FC  b82a14         mov ax, 0x142a                         ; message
  F000:02FF  1e             push ds
  F000:0300  50             push ax
  F000:0301  0e             push cs
  F000:0302  e80f0c         call msg_4B_ScanSpeed
  F000:0305  e9b403         jmp loc_F000_06BC
loc_F000_0308:
  F000:0308  b82a14         mov ax, 0x142a                         ; message
  F000:030B  1e             push ds
  F000:030C  50             push ax
  F000:030D  0e             push cs
  F000:030E  e83c0c         call msg_4D_AfcWobb
  F000:0311  e9a803         jmp loc_F000_06BC
loc_F000_0314:
  F000:0314  b82a14         mov ax, 0x142a                         ; message
  F000:0317  1e             push ds
  F000:0318  50             push ax
  F000:0319  0e             push cs
  F000:031A  e8780c         call msg_4E_Rrd
  F000:031D  e99c03         jmp loc_F000_06BC
loc_F000_0320:
  F000:0320  b82a14         mov ax, 0x142a                         ; message
  F000:0323  1e             push ds
  F000:0324  50             push ax
  F000:0325  0e             push cs
  F000:0326  e8b40c         call msg_4F_image_signal
  F000:0329  e99003         jmp loc_F000_06BC
loc_F000_032C:
  F000:032C  b82a14         mov ax, 0x142a                         ; message
  F000:032F  1e             push ds
  F000:0330  50             push ax
  F000:0331  0e             push cs
  F000:0332  e80e0d         call msg_50_Polarity
  F000:0335  e98403         jmp loc_F000_06BC
loc_F000_0338:
  F000:0338  b82a14         mov ax, 0x142a                         ; message
  F000:033B  1e             push ds
  F000:033C  50             push ax
  F000:033D  0e             push cs
  F000:033E  e8660d         call msg_51_GainFilter
  F000:0341  e97803         jmp loc_F000_06BC
loc_F000_0344:
  F000:0344  b82a14         mov ax, 0x142a                         ; message
  F000:0347  1e             push ds
  F000:0348  50             push ax
  F000:0349  0e             push cs
  F000:034A  e8c50d         call msg_52_ACB
  F000:034D  e96c03         jmp loc_F000_06BC
loc_F000_0350:
  F000:0350  b82a14         mov ax, 0x142a                         ; message
  F000:0353  1e             push ds
  F000:0354  50             push ax
  F000:0355  0e             push cs
  F000:0356  e8490e         call msg_53_AFD
  F000:0359  e96003         jmp loc_F000_06BC
loc_F000_035C:
  F000:035C  b82a14         mov ax, 0x142a                         ; message
  F000:035F  1e             push ds
  F000:0360  50             push ax
  F000:0361  0e             push cs
  F000:0362  e8f50d         call msg_54_ASD
  F000:0365  e95403         jmp loc_F000_06BC
loc_F000_0368:
  F000:0368  a02b14         mov al, byte ptr [0x142b]
  F000:036B  2ae4           sub ah, ah
  F000:036D  3c02           cmp al, 2
  F000:036F  7407           je loc_F000_0378
  F000:0371  3c04           cmp al, 4
  F000:0373  7410           je loc_F000_0385
  F000:0375  e94703         jmp loc_F000_06BF
loc_F000_0378:
  F000:0378  2bc0           sub ax, ax
loc_F000_037A:
  F000:037A  50             push ax
  F000:037B  9a910dd9f5     lcall set_mains_60Hz
  F000:0380  44             inc sp
  F000:0381  44             inc sp
  F000:0382  e93a03         jmp loc_F000_06BF
loc_F000_0385:
  F000:0385  b80100         mov ax, 1
  F000:0388  ebf0           jmp loc_F000_037A
loc_F000_038A:
  F000:038A  b82a14         mov ax, 0x142a                         ; message
  F000:038D  1e             push ds
  F000:038E  50             push ax
  F000:038F  0e             push cs
  F000:0390  e83a18         call msg_59_BcxLsp
  F000:0393  e92603         jmp loc_F000_06BC
loc_F000_0396:
  F000:0396  b82a14         mov ax, 0x142a                         ; message
  F000:0399  1e             push ds
  F000:039A  50             push ax
  F000:039B  0e             push cs
  F000:039C  e82b0d         call msg_5C_Polarity
  F000:039F  e91a03         jmp loc_F000_06BC
loc_F000_03A2:
  F000:03A2  b82a14         mov ax, 0x142a                         ; message
  F000:03A5  1e             push ds
  F000:03A6  50             push ax
  F000:03A7  0e             push cs
  F000:03A8  e8870e         call msg_5E_PHOTO_AUTO
  F000:03AB  e90e03         jmp loc_F000_06BC
loc_F000_03AE:
  F000:03AE  b82a14         mov ax, 0x142a                         ; message
  F000:03B1  1e             push ds
  F000:03B2  50             push ax
  F000:03B3  0e             push cs
  F000:03B4  e8c30e         call msg_5F_ACCV_AUTO
  F000:03B7  e90203         jmp loc_F000_06BC
loc_F000_03BA:
  F000:03BA  b82a14         mov ax, 0x142a                         ; message
  F000:03BD  1e             push ds
  F000:03BE  50             push ax
  F000:03BF  0e             push cs
  F000:03C0  e8e009         call msg_61_FilaLamp
  F000:03C3  e9f602         jmp loc_F000_06BC
loc_F000_03C6:
  F000:03C6  b82a14         mov ax, 0x142a                         ; message
  F000:03C9  1e             push ds
  F000:03CA  50             push ax
  F000:03CB  0e             push cs
  F000:03CC  e8f609         call msg_62_LoadCurr
  F000:03CF  e9ea02         jmp loc_F000_06BC
loc_F000_03D2:
  F000:03D2  b82a14         mov ax, 0x142a                         ; message
  F000:03D5  1e             push ds
  F000:03D6  50             push ax
  F000:03D7  0e             push cs
  F000:03D8  e8f006         call msg_63_vacuum_status
  F000:03DB  e9de02         jmp loc_F000_06BC
loc_F000_03DE:
  F000:03DE  b82a14         mov ax, 0x142a                         ; message
  F000:03E1  1e             push ds
  F000:03E2  50             push ax
  F000:03E3  0e             push cs
  F000:03E4  e84c07         call msg_64_evac_fault
  F000:03E7  e9d202         jmp loc_F000_06BC
loc_F000_03EA:
  F000:03EA  b82a14         mov ax, 0x142a                         ; message
  F000:03ED  1e             push ds
  F000:03EE  50             push ax
  F000:03EF  0e             push cs
  F000:03F0  e86207         call msg_65_evac_switches
  F000:03F3  e9c602         jmp loc_F000_06BC
loc_F000_03F6:
  F000:03F6  9a6000d0f7     lcall is_meter_on
  F000:03FB  0bc0           or ax, ax
  F000:03FD  7503           jne loc_F000_0402
  F000:03FF  e9bd02         jmp loc_F000_06BF
loc_F000_0402:
  F000:0402  a02c14         mov al, byte ptr [0x142c]
  F000:0405  98             cwde 
  F000:0406  50             push ax
  F000:0407  a02b14         mov al, byte ptr [0x142b]
  F000:040A  98             cwde 
  F000:040B  50             push ax
  F000:040C  9ad600d0f7     lcall msg_61_meter_bars
  F000:0411  e9a802         jmp loc_F000_06BC
loc_F000_0414:
  F000:0414  b82a14         mov ax, 0x142a                         ; message
  F000:0417  1e             push ds
  F000:0418  50             push ax
  F000:0419  0e             push cs
  F000:041A  e8f406         call msg_67_airlock_status
  F000:041D  e99c02         jmp loc_F000_06BC
loc_F000_0420:
  F000:0420  b82a14         mov ax, 0x142a                         ; message
  F000:0423  1e             push ds
  F000:0424  50             push ax
  F000:0425  0e             push cs
  F000:0426  e85b1b         call msg_68_MagRatio
  F000:0429  e99002         jmp loc_F000_06BC
loc_F000_042C:
  F000:042C  b82a14         mov ax, 0x142a                         ; message
  F000:042F  1e             push ds
  F000:0430  50             push ax
  F000:0431  9aab04b8f2     lcall msg_6B_line_profile
  F000:0436  e98302         jmp loc_F000_06BC
loc_F000_0439:
  F000:0439  8a1e2b14       mov bl, byte ptr [0x142b]
  F000:043D  2aff           sub bh, bh
  F000:043F  83eb08         sub bx, 8
  F000:0442  83fb04         cmp bx, 4
  F000:0445  7603           jbe loc_F000_044A
  F000:0447  e97502         jmp loc_F000_06BF
loc_F000_044A:
  F000:044A  d1e3           shl bx, 1
  F000:044C  2effa75104     jmp word ptr cs:[bx + 0x451]
  ; jump table, 5 entries
  F000:0451  .dw loc_F000_045B   ; 0
  F000:0453  .dw loc_F000_045B   ; 1
  F000:0455  .dw loc_F000_045B   ; 2
  F000:0457  .dw loc_F000_045B   ; 3
  F000:0459  .dw loc_F000_045B   ; 4
loc_F000_045B:
  F000:045B  b82a14         mov ax, 0x142a                         ; message
  F000:045E  1e             push ds
  F000:045F  50             push ax
  F000:0460  9a0900b8f2     lcall msg_6E_lv_tables
  F000:0465  e95402         jmp loc_F000_06BC
loc_F000_0468:
  F000:0468  b82a14         mov ax, 0x142a                         ; message
  F000:046B  1e             push ds
  F000:046C  50             push ax
  F000:046D  0e             push cs
  F000:046E  e82e11         call msg_70_PRD_PHOTO
  F000:0471  e94802         jmp loc_F000_06BC
loc_F000_0474:
  F000:0474  a02b14         mov al, byte ptr [0x142b]
  F000:0477  2ae4           sub ah, ah
  F000:0479  0e             push cs
  F000:047A  07             pop es
  F000:047B  bf8e04         mov di, 0x48e
  F000:047E  b90e00         mov cx, 0xe
  F000:0481  f2ae           repne scasb al, byte ptr es:[di]
  F000:0483  7403           je loc_F000_0488
  F000:0485  e93702         jmp loc_F000_06BF
loc_F000_0488:
  F000:0488  2bf9           sub di, cx
  F000:048A  2eff651a       jmp word ptr cs:[di + 0x1a]
  F000:048E  .db 00 01 02 85 86 07 08 09 0A 0B 42 43 C1 CF   ; searched values
  ; jump table, 14 entries
  F000:049C  .dw loc_F000_04B8   ; 0, value 0
  F000:049E  .dw loc_F000_04C4   ; 1, value 1
  F000:04A0  .dw loc_F000_04D0   ; 2, value 2
  F000:04A2  .dw loc_F000_04DC   ; 3, value 85
  F000:04A4  .dw loc_F000_04E8   ; 4, value 86
  F000:04A6  .dw loc_F000_04F4   ; 5, value 7
  F000:04A8  .dw loc_F000_0500   ; 6, value 8
  F000:04AA  .dw loc_F000_050C   ; 7, value 9
  F000:04AC  .dw loc_F000_0518   ; 8, value A
  F000:04AE  .dw loc_F000_051F   ; 9, value B
  F000:04B0  .dw loc_F000_052B   ; 10, value 42
  F000:04B2  .dw loc_F000_0537   ; 11, value 43
  F000:04B4  .dw loc_F000_0543   ; 12, value C1
  F000:04B6  .dw loc_F000_054F   ; 13, value CF
loc_F000_04B8:
  F000:04B8  b82a14         mov ax, 0x142a                         ; message
  F000:04BB  1e             push ds
  F000:04BC  50             push ax
  F000:04BD  0e             push cs
  F000:04BE  e82611         call msg_7100_lv
  F000:04C1  e9f801         jmp loc_F000_06BC
loc_F000_04C4:
  F000:04C4  b82a14         mov ax, 0x142a                         ; message
  F000:04C7  1e             push ds
  F000:04C8  50             push ax
  F000:04C9  0e             push cs
  F000:04CA  e83e13         call msg_7101_SearchStatus
  F000:04CD  e9ec01         jmp loc_F000_06BC
loc_F000_04D0:
  F000:04D0  b82a14         mov ax, 0x142a                         ; message
  F000:04D3  1e             push ds
  F000:04D4  50             push ax
  F000:04D5  0e             push cs
  F000:04D6  e85b11         call msg_7102_Orifice
  F000:04D9  e9e001         jmp loc_F000_06BC
loc_F000_04DC:
  F000:04DC  b82a14         mov ax, 0x142a                         ; message
  F000:04DF  1e             push ds
  F000:04E0  50             push ax
  F000:04E1  0e             push cs
  F000:04E2  e8da11         call msg_7185_AutoPressure
  F000:04E5  e9d401         jmp loc_F000_06BC
loc_F000_04E8:
  F000:04E8  b82a14         mov ax, 0x142a                         ; message
  F000:04EB  1e             push ds
  F000:04EC  50             push ax
  F000:04ED  0e             push cs
  F000:04EE  e87811         call msg_7186_ValvePosition
  F000:04F1  e9c801         jmp loc_F000_06BC
loc_F000_04F4:
  F000:04F4  b82a14         mov ax, 0x142a                         ; message
  F000:04F7  1e             push ds
  F000:04F8  50             push ax
  F000:04F9  0e             push cs
  F000:04FA  e88e11         call msg_7107_lv_pressure
  F000:04FD  e9bc01         jmp loc_F000_06BC
loc_F000_0500:
  F000:0500  b82a14         mov ax, 0x142a                         ; message
  F000:0503  1e             push ds
  F000:0504  50             push ax
  F000:0505  0e             push cs
  F000:0506  e8d511         call msg_7108_ArrivalPressure
  F000:0509  e9b001         jmp loc_F000_06BC
loc_F000_050C:
  F000:050C  b82a14         mov ax, 0x142a                         ; message
  F000:050F  1e             push ds
  F000:0510  50             push ax
  F000:0511  0e             push cs
  F000:0512  e8e811         call msg_7109_ValveLockStatus
  F000:0515  e9a401         jmp loc_F000_06BC
loc_F000_0518:
  F000:0518  0e             push cs
  F000:0519  e80412         call msg_710A_SearchError
  F000:051C  e9a001         jmp loc_F000_06BF
loc_F000_051F:
  F000:051F  b82a14         mov ax, 0x142a                         ; message
  F000:0522  1e             push ds
  F000:0523  50             push ax
  F000:0524  0e             push cs
  F000:0525  e80e12         call msg_710B_ValveErr
  F000:0528  e99101         jmp loc_F000_06BC
loc_F000_052B:
  F000:052B  b82a14         mov ax, 0x142a                         ; message
  F000:052E  1e             push ds
  F000:052F  50             push ax
  F000:0530  0e             push cs
  F000:0531  e82112         call msg_7142_LvValveAdjMode
  F000:0534  e98501         jmp loc_F000_06BC
loc_F000_0537:
  F000:0537  b82a14         mov ax, 0x142a                         ; message
  F000:053A  1e             push ds
  F000:053B  50             push ax
  F000:053C  0e             push cs
  F000:053D  e84c12         call msg_7143_LvMonMode
  F000:0540  e97901         jmp loc_F000_06BC
loc_F000_0543:
  F000:0543  b82a14         mov ax, 0x142a                         ; message
  F000:0546  1e             push ds
  F000:0547  50             push ax
  F000:0548  0e             push cs
  F000:0549  e87712         call msg_71C1_lv_table
  F000:054C  e96d01         jmp loc_F000_06BC
loc_F000_054F:
  F000:054F  0e             push cs
  F000:0550  e8a212         call msg_71CF_LvTableEnd
  F000:0553  e96901         jmp loc_F000_06BF
loc_F000_0556:
  F000:0556  b82a14         mov ax, 0x142a                         ; message
  F000:0559  1e             push ds
  F000:055A  50             push ax
  F000:055B  0e             push cs
  F000:055C  e88315         call msg_72_scan
  F000:055F  e95a01         jmp loc_F000_06BC
loc_F000_0562:
  F000:0562  b82a14         mov ax, 0x142a                         ; message
  F000:0565  1e             push ds
  F000:0566  50             push ax
  F000:0567  0e             push cs
  F000:0568  e89916         call msg_73_PcdMode
  F000:056B  e94e01         jmp loc_F000_06BC
loc_F000_056E:
  F000:056E  b82a14         mov ax, 0x142a                         ; message
  F000:0571  1e             push ds
  F000:0572  50             push ax
  F000:0573  0e             push cs
  F000:0574  e8e716         call msg_74_VsitfStatus
  F000:0577  e94201         jmp loc_F000_06BC
loc_F000_057A:
  F000:057A  b82a14         mov ax, 0x142a                         ; message
  F000:057D  1e             push ds
  F000:057E  50             push ax
  F000:057F  0e             push cs
  F000:0580  e81d17         call msg_75
  F000:0583  e93601         jmp loc_F000_06BC
loc_F000_0586:
  F000:0586  b82a14         mov ax, 0x142a                         ; message
  F000:0589  1e             push ds
  F000:058A  50             push ax
  F000:058B  0e             push cs
  F000:058C  e8aa17         call msg_77
  F000:058F  e92a01         jmp loc_F000_06BC
loc_F000_0592:
  F000:0592  b82a14         mov ax, 0x142a                         ; message
  F000:0595  1e             push ds
  F000:0596  50             push ax
  F000:0597  0e             push cs
  F000:0598  e8e718         call msg_78_CRU_TSLD_HS_SHIC_StageTyp
  F000:059B  e91e01         jmp loc_F000_06BC
loc_F000_059E:
  F000:059E  b82a14         mov ax, 0x142a                         ; message
  F000:05A1  1e             push ds
  F000:05A2  50             push ax
  F000:05A3  0e             push cs
  F000:05A4  e81b0d         call msg_80_accv
  F000:05A7  e91201         jmp loc_F000_06BC
loc_F000_05AA:
  F000:05AA  b82a14         mov ax, 0x142a                         ; message
  F000:05AD  1e             push ds
  F000:05AE  50             push ax
  F000:05AF  0e             push cs
  F000:05B0  e8490d         call msg_81_Fila
  F000:05B3  e90601         jmp loc_F000_06BC
loc_F000_05B6:
  F000:05B6  b82a14         mov ax, 0x142a                         ; message
  F000:05B9  1e             push ds
  F000:05BA  50             push ax
  F000:05BB  0e             push cs
  F000:05BC  e85f0d         call msg_82_GunBiasC
  F000:05BF  e9fa00         jmp loc_F000_06BC
loc_F000_05C2:
  F000:05C2  b82a14         mov ax, 0x142a                         ; message
  F000:05C5  1e             push ds
  F000:05C6  50             push ax
  F000:05C7  0e             push cs
  F000:05C8  e8750d         call msg_83_GunBiasF
  F000:05CB  e9ee00         jmp loc_F000_06BC
loc_F000_05CE:
  F000:05CE  b82a14         mov ax, 0x142a                         ; message
  F000:05D1  1e             push ds
  F000:05D2  50             push ax
  F000:05D3  0e             push cs
  F000:05D4  e88b0d         call msg_84_GunAlinXT
  F000:05D7  e9e200         jmp loc_F000_06BC
loc_F000_05DA:
  F000:05DA  b82a14         mov ax, 0x142a                         ; message
  F000:05DD  1e             push ds
  F000:05DE  50             push ax
  F000:05DF  0e             push cs
  F000:05E0  e8c30d         call msg_85_GunAlinXS
  F000:05E3  e9d600         jmp loc_F000_06BC
loc_F000_05E6:
  F000:05E6  b82a14         mov ax, 0x142a                         ; message
  F000:05E9  1e             push ds
  F000:05EA  50             push ax
  F000:05EB  0e             push cs
  F000:05EC  e8950d         call msg_86_GunAlinYT
  F000:05EF  e9ca00         jmp loc_F000_06BC
loc_F000_05F2:
  F000:05F2  b82a14         mov ax, 0x142a                         ; message
  F000:05F5  1e             push ds
  F000:05F6  50             push ax
  F000:05F7  0e             push cs
  F000:05F8  e8cd0d         call msg_87_GunAlinYS
  F000:05FB  e9be00         jmp loc_F000_06BC
loc_F000_05FE:
  F000:05FE  b82a14         mov ax, 0x142a                         ; message
  F000:0601  1e             push ds
  F000:0602  50             push ax
  F000:0603  0e             push cs
  F000:0604  e8290e         call msg_88_spot_size
  F000:0607  e9b200         jmp loc_F000_06BC
loc_F000_060A:
  F000:060A  b82a14         mov ax, 0x142a                         ; message
  F000:060D  1e             push ds
  F000:060E  50             push ax
  F000:060F  0e             push cs
  F000:0610  e8510e         call msg_89_OLC
  F000:0613  e9a600         jmp loc_F000_06BC
loc_F000_0616:
  F000:0616  b82a14         mov ax, 0x142a                         ; message
  F000:0619  1e             push ds
  F000:061A  50             push ax
  F000:061B  0e             push cs
  F000:061C  e8850e         call msg_8A_StigX
  F000:061F  e99a00         jmp loc_F000_06BC
loc_F000_0622:
  F000:0622  b82a14         mov ax, 0x142a                         ; message
  F000:0625  1e             push ds
  F000:0626  50             push ax
  F000:0627  0e             push cs
  F000:0628  e8980e         call msg_8B_StigY
  F000:062B  e98e00         jmp loc_F000_06BC
loc_F000_062E:
  F000:062E  b82a14         mov ax, 0x142a                         ; message
  F000:0631  1e             push ds
  F000:0632  50             push ax
  F000:0633  0e             push cs
  F000:0634  e8ab0e         call msg_8C_DFCLevel
  F000:0637  e98200         jmp loc_F000_06BC
loc_F000_063A:
  F000:063A  b82a14         mov ax, 0x142a                         ; message
  F000:063D  1e             push ds
  F000:063E  50             push ax
  F000:063F  0e             push cs
  F000:0640  e8a70d         call msg_8D_mag
  F000:0643  eb77           jmp loc_F000_06BC
loc_F000_0645:
  F000:0645  b82a14         mov ax, 0x142a                         ; message
  F000:0648  1e             push ds
  F000:0649  50             push ax
  F000:064A  0e             push cs
  F000:064B  e80b04         call msg_8E_FineShiftX
  F000:064E  eb6c           jmp loc_F000_06BC
loc_F000_0650:
  F000:0650  b82a14         mov ax, 0x142a                         ; message
  F000:0653  1e             push ds
  F000:0654  50             push ax
  F000:0655  0e             push cs
  F000:0656  e81f04         call msg_8F_FineShiftY
  F000:0659  eb61           jmp loc_F000_06BC
loc_F000_065B:
  F000:065B  b82a14         mov ax, 0x142a                         ; message
  F000:065E  1e             push ds
  F000:065F  50             push ax
  F000:0660  0e             push cs
  F000:0661  e89203         call msg_90_AfcCurr
  F000:0664  eb56           jmp loc_F000_06BC
loc_F000_0666:
  F000:0666  b82a14         mov ax, 0x142a                         ; message
  F000:0669  1e             push ds
  F000:066A  50             push ax
  F000:066B  0e             push cs
  F000:066C  e8a603         call msg_91_AfcAlinX
  F000:066F  eb4b           jmp loc_F000_06BC
loc_F000_0671:
  F000:0671  b82a14         mov ax, 0x142a                         ; message
  F000:0674  1e             push ds
  F000:0675  50             push ax
  F000:0676  0e             push cs
  F000:0677  e8bd03         call msg_92_AfcAlinY
  F000:067A  eb40           jmp loc_F000_06BC
loc_F000_067C:
  F000:067C  b82a14         mov ax, 0x142a                         ; message
  F000:067F  1e             push ds
  F000:0680  50             push ax
  F000:0681  0e             push cs
  F000:0682  e8fb0e         call msg_94_Scan_rotation
  F000:0685  eb35           jmp loc_F000_06BC
loc_F000_0687:
  F000:0687  b82a14         mov ax, 0x142a                         ; message
  F000:068A  1e             push ds
  F000:068B  50             push ax
  F000:068C  0e             push cs
  F000:068D  e8740e         call msg_95_Cont
  F000:0690  eb2a           jmp loc_F000_06BC
loc_F000_0692:
  F000:0692  b82a14         mov ax, 0x142a                         ; message
  F000:0695  1e             push ds
  F000:0696  50             push ax
  F000:0697  0e             push cs
  F000:0698  e8880e         call msg_96_Brt
  F000:069B  eb1f           jmp loc_F000_06BC
loc_F000_069D:
  F000:069D  b82a14         mov ax, 0x142a                         ; message
  F000:06A0  1e             push ds
  F000:06A1  50             push ax
  F000:06A2  0e             push cs
  F000:06A3  e89c0e         call msg_97_ShadowLevel
  F000:06A6  eb14           jmp loc_F000_06BC
loc_F000_06A8:
  F000:06A8  b82a14         mov ax, 0x142a                         ; message
  F000:06AB  1e             push ds
  F000:06AC  50             push ax
  F000:06AD  0e             push cs
  F000:06AE  e8b00e         call msg_98_Suppress
  F000:06B1  eb09           jmp loc_F000_06BC
loc_F000_06B3:
  F000:06B3  b82a14         mov ax, 0x142a                         ; message
  F000:06B6  1e             push ds
  F000:06B7  50             push ax
  F000:06B8  0e             push cs
  F000:06B9  e88411         call msg_EF_version
loc_F000_06BC:
  F000:06BC  83c404         add sp, 4
loc_F000_06BF:
  F000:06BF  5f             pop di
  F000:06C0  1f             pop ds
  F000:06C1  5d             pop bp
  F000:06C2  cb             retf 

; ---------------- msg_1E80_gun_bias_adj   linear F06C3
; register for the gun bias adjustment, high byte first
; called from F000:0175
msg_1E80_gun_bias_adj:
  F000:06C3  55             push bp
  F000:06C4  8bec           mov bp, sp
  F000:06C6  1e             push ds
  F000:06C7  b84000         mov ax, 0x40
  F000:06CA  8ed8           mov ds, ax
  F000:06CC  c45e06         les bx, ptr [bp + 6]
  F000:06CF  268a4702       mov al, byte ptr es:[bx + 2]
  F000:06D3  8ae0           mov ah, al
  F000:06D5  2ac0           sub al, al
  F000:06D7  c45e06         les bx, ptr [bp + 6]
  F000:06DA  268a4f03       mov cl, byte ptr es:[bx + 3]
  F000:06DE  2aed           sub ch, ch
  F000:06E0  0bc1           or ax, cx
  F000:06E2  50             push ax
  F000:06E3  9ae92ab8f2     lcall set_reg_B0
  F000:06E8  44             inc sp
  F000:06E9  44             inc sp
  F000:06EA  9ab631b8f2     lcall mark_something_new
  F000:06EF  1f             pop ds
  F000:06F0  5d             pop bp
  F000:06F1  cb             retf 

; ---------------- msg_1E81   linear F06F2
; register B1
; called from F000:0181
msg_1E81:
  F000:06F2  55             push bp
  F000:06F3  8bec           mov bp, sp
  F000:06F5  1e             push ds
  F000:06F6  b84000         mov ax, 0x40
  F000:06F9  8ed8           mov ds, ax
  F000:06FB  c45e06         les bx, ptr [bp + 6]
  F000:06FE  268a4702       mov al, byte ptr es:[bx + 2]
  F000:0702  8ae0           mov ah, al
  F000:0704  2ac0           sub al, al
  F000:0706  c45e06         les bx, ptr [bp + 6]
  F000:0709  268a4f03       mov cl, byte ptr es:[bx + 3]
  F000:070D  2aed           sub ch, ch
  F000:070F  0bc1           or ax, cx
  F000:0711  50             push ax
  F000:0712  9a082bb8f2     lcall set_reg_B1
  F000:0717  44             inc sp
  F000:0718  44             inc sp
  F000:0719  9ab631b8f2     lcall mark_something_new
  F000:071E  1f             pop ds
  F000:071F  5d             pop bp
  F000:0720  cb             retf 

; ---------------- msg_1E82   linear F0721
; register B2
; called from F000:018D
msg_1E82:
  F000:0721  55             push bp
  F000:0722  8bec           mov bp, sp
  F000:0724  1e             push ds
  F000:0725  b84000         mov ax, 0x40
  F000:0728  8ed8           mov ds, ax
  F000:072A  c45e06         les bx, ptr [bp + 6]
  F000:072D  268a4702       mov al, byte ptr es:[bx + 2]
  F000:0731  8ae0           mov ah, al
  F000:0733  2ac0           sub al, al
  F000:0735  c45e06         les bx, ptr [bp + 6]
  F000:0738  268a4f03       mov cl, byte ptr es:[bx + 3]
  F000:073C  2aed           sub ch, ch
  F000:073E  0bc1           or ax, cx
  F000:0740  50             push ax
  F000:0741  9a272bb8f2     lcall set_reg_B2
  F000:0746  44             inc sp
  F000:0747  44             inc sp
  F000:0748  9ab631b8f2     lcall mark_something_new
  F000:074D  1f             pop ds
  F000:074E  5d             pop bp
  F000:074F  cb             retf 

; ---------------- msg_1E83   linear F0750
; register B3
; called from F000:0199
msg_1E83:
  F000:0750  55             push bp
  F000:0751  8bec           mov bp, sp
  F000:0753  1e             push ds
  F000:0754  b84000         mov ax, 0x40
  F000:0757  8ed8           mov ds, ax
  F000:0759  c45e06         les bx, ptr [bp + 6]
  F000:075C  268a4702       mov al, byte ptr es:[bx + 2]
  F000:0760  8ae0           mov ah, al
  F000:0762  2ac0           sub al, al
  F000:0764  c45e06         les bx, ptr [bp + 6]
  F000:0767  268a4f03       mov cl, byte ptr es:[bx + 3]
  F000:076B  2aed           sub ch, ch
  F000:076D  0bc1           or ax, cx
  F000:076F  50             push ax
  F000:0770  9a462bb8f2     lcall set_reg_B3
  F000:0775  44             inc sp
  F000:0776  44             inc sp
  F000:0777  9ab631b8f2     lcall mark_something_new
  F000:077C  1f             pop ds
  F000:077D  5d             pop bp
  F000:077E  cb             retf 

; ---------------- msg_1E84_OL_WD   linear F077F
; register B4
; called from F000:01A5
msg_1E84_OL_WD:
  F000:077F  55             push bp
  F000:0780  8bec           mov bp, sp
  F000:0782  1e             push ds
  F000:0783  b84000         mov ax, 0x40
  F000:0786  8ed8           mov ds, ax
  F000:0788  c45e06         les bx, ptr [bp + 6]
  F000:078B  26ff7742       push word ptr es:[bx + 0x42]
  F000:078F  9a652bb8f2     lcall set_reg_B4_OL_WD
  F000:0794  44             inc sp
  F000:0795  44             inc sp
  F000:0796  9ab631b8f2     lcall mark_something_new
  F000:079B  1f             pop ds
  F000:079C  5d             pop bp
  F000:079D  cb             retf 

; ---------------- msg_3F_WdZsensor   linear F079E
; register BD
; called from F000:0272
msg_3F_WdZsensor:
  F000:079E  55             push bp
  F000:079F  8bec           mov bp, sp
  F000:07A1  1e             push ds
  F000:07A2  b84000         mov ax, 0x40
  F000:07A5  8ed8           mov ds, ax
  F000:07A7  c45e06         les bx, ptr [bp + 6]
  F000:07AA  268a4701       mov al, byte ptr es:[bx + 1]
  F000:07AE  2ae4           sub ah, ah
  F000:07B0  50             push ax
  F000:07B1  9a002cb8f2     lcall set_reg_BD_WdZsensor
  F000:07B6  44             inc sp
  F000:07B7  44             inc sp
  F000:07B8  9ab631b8f2     lcall mark_something_new
  F000:07BD  1f             pop ds
  F000:07BE  5d             pop bp
  F000:07BF  cb             retf 

; ---------------- msg_1E85_ZsensorOff   linear F07C0
; registers B5, B6
; called from F000:01B1
msg_1E85_ZsensorOff:
  F000:07C0  55             push bp
  F000:07C1  8bec           mov bp, sp
  F000:07C3  1e             push ds
  F000:07C4  b84000         mov ax, 0x40
  F000:07C7  8ed8           mov ds, ax
  F000:07C9  c45e06         les bx, ptr [bp + 6]
  F000:07CC  26807f0200     cmp byte ptr es:[bx + 2], 0
  F000:07D1  c45e06         les bx, ptr [bp + 6]
  F000:07D4  268a4703       mov al, byte ptr es:[bx + 3]
  F000:07D8  750a           jne loc_F000_07E4
  F000:07DA  2ae4           sub ah, ah
  F000:07DC  50             push ax
  F000:07DD  9a842bb8f2     lcall set_reg_B5_ZsensorOff
  F000:07E2  eb08           jmp loc_F000_07EC
loc_F000_07E4:
  F000:07E4  2ae4           sub ah, ah
  F000:07E6  50             push ax
  F000:07E7  9aa32bb8f2     lcall set_reg_B6_ZsensorGain
loc_F000_07EC:
  F000:07EC  44             inc sp
  F000:07ED  44             inc sp
  F000:07EE  9ab631b8f2     lcall mark_something_new
  F000:07F3  1f             pop ds
  F000:07F4  5d             pop bp
  F000:07F5  cb             retf 

; ---------------- msg_1E86_VideoOff   linear F07F6
; registers B7, B8
; called from F000:01BD
msg_1E86_VideoOff:
  F000:07F6  55             push bp
  F000:07F7  8bec           mov bp, sp
  F000:07F9  1e             push ds
  F000:07FA  b84000         mov ax, 0x40
  F000:07FD  8ed8           mov ds, ax
  F000:07FF  c45e06         les bx, ptr [bp + 6]
  F000:0802  26807f0200     cmp byte ptr es:[bx + 2], 0
  F000:0807  c45e06         les bx, ptr [bp + 6]
  F000:080A  268a4703       mov al, byte ptr es:[bx + 3]
  F000:080E  750a           jne loc_F000_081A
  F000:0810  2ae4           sub ah, ah
  F000:0812  50             push ax
  F000:0813  9ac22bb8f2     lcall set_reg_B7_VideoOff
  F000:0818  eb08           jmp loc_F000_0822
loc_F000_081A:
  F000:081A  2ae4           sub ah, ah
  F000:081C  50             push ax
  F000:081D  9ae12bb8f2     lcall set_reg_B8_VideoGain
loc_F000_0822:
  F000:0822  44             inc sp
  F000:0823  44             inc sp
  F000:0824  9ab631b8f2     lcall mark_something_new
  F000:0829  1f             pop ds
  F000:082A  5d             pop bp
  F000:082B  cb             retf 

; ---------------- msg_1E87_Zsensor_A_D   linear F082C
; registers B9, BA
; called from F000:01C9
msg_1E87_Zsensor_A_D:
  F000:082C  55             push bp
  F000:082D  8bec           mov bp, sp
  F000:082F  1e             push ds
  F000:0830  b84000         mov ax, 0x40
  F000:0833  8ed8           mov ds, ax
  F000:0835  c45e06         les bx, ptr [bp + 6]
  F000:0838  26807f0200     cmp byte ptr es:[bx + 2], 0
  F000:083D  c45e06         les bx, ptr [bp + 6]
  F000:0840  268a4703       mov al, byte ptr es:[bx + 3]
  F000:0844  750a           jne loc_F000_0850
  F000:0846  2ae4           sub ah, ah
  F000:0848  50             push ax
  F000:0849  9a1f2cb8f2     lcall set_reg_B9_Zsensor_A_D
  F000:084E  eb08           jmp loc_F000_0858
loc_F000_0850:
  F000:0850  2ae4           sub ah, ah
  F000:0852  50             push ax
  F000:0853  9a3e2cb8f2     lcall set_reg_BA_Video_A_D
loc_F000_0858:
  F000:0858  44             inc sp
  F000:0859  44             inc sp
  F000:085A  9ab631b8f2     lcall mark_something_new
  F000:085F  1f             pop ds
  F000:0860  5d             pop bp
  F000:0861  cb             retf 

; ---------------- msg_1E8E   linear F0862
; register BB
; called from F000:01D5
msg_1E8E:
  F000:0862  55             push bp
  F000:0863  8bec           mov bp, sp
  F000:0865  1e             push ds
  F000:0866  b84000         mov ax, 0x40
  F000:0869  8ed8           mov ds, ax
  F000:086B  c45e06         les bx, ptr [bp + 6]
  F000:086E  26ff7742       push word ptr es:[bx + 0x42]
  F000:0872  9a5d2cb8f2     lcall set_reg_BB
  F000:0877  44             inc sp
  F000:0878  44             inc sp
  F000:0879  9ab631b8f2     lcall mark_something_new
  F000:087E  1f             pop ds
  F000:087F  5d             pop bp
  F000:0880  cb             retf 

; ---------------- msg_1E8F   linear F0881
; register BC
; called from F000:01E1
msg_1E8F:
  F000:0881  55             push bp
  F000:0882  8bec           mov bp, sp
  F000:0884  1e             push ds
  F000:0885  b84000         mov ax, 0x40
  F000:0888  8ed8           mov ds, ax
  F000:088A  c45e06         les bx, ptr [bp + 6]
  F000:088D  26ff7742       push word ptr es:[bx + 0x42]
  F000:0891  9a7c2cb8f2     lcall set_reg_BC
  F000:0896  44             inc sp
  F000:0897  44             inc sp
  F000:0898  9ab631b8f2     lcall mark_something_new
  F000:089D  1f             pop ds
  F000:089E  5d             pop bp
  F000:089F  cb             retf 

; ---------------- msg_1F01   linear F08A0
; registers A0, A2, A3
; called from F000:0224
msg_1F01:
  F000:08A0  55             push bp
  F000:08A1  8bec           mov bp, sp
  F000:08A3  1e             push ds
  F000:08A4  b84000         mov ax, 0x40
  F000:08A7  8ed8           mov ds, ax
  F000:08A9  c45e06         les bx, ptr [bp + 6]
  F000:08AC  268a4705       mov al, byte ptr es:[bx + 5]
  F000:08B0  2ae4           sub ah, ah
  F000:08B2  50             push ax
  F000:08B3  9a9429b8f2     lcall set_reg_A2
  F000:08B8  c45e06         les bx, ptr [bp + 6]
  F000:08BB  268a4707       mov al, byte ptr es:[bx + 7]
  F000:08BF  2ae4           sub ah, ah
  F000:08C1  50             push ax
  F000:08C2  9ab329b8f2     lcall set_reg_A3
  F000:08C7  c45e06         les bx, ptr [bp + 6]
  F000:08CA  268a4703       mov al, byte ptr es:[bx + 3]
  F000:08CE  2ae4           sub ah, ah
  F000:08D0  50             push ax
  F000:08D1  9a7529b8f2     lcall set_reg_A0
  F000:08D6  83c406         add sp, 6
  F000:08D9  9ab631b8f2     lcall mark_something_new
  F000:08DE  1f             pop ds
  F000:08DF  5d             pop bp
  F000:08E0  cb             retf 

; ---------------- msg_1F0A   linear F08E1
; registers AC, AE, AF
; called from F000:0248
msg_1F0A:
  F000:08E1  55             push bp
  F000:08E2  8bec           mov bp, sp
  F000:08E4  1e             push ds
  F000:08E5  b84000         mov ax, 0x40
  F000:08E8  8ed8           mov ds, ax
  F000:08EA  c45e06         les bx, ptr [bp + 6]
  F000:08ED  268a4705       mov al, byte ptr es:[bx + 5]
  F000:08F1  2ae4           sub ah, ah
  F000:08F3  50             push ax
  F000:08F4  9af129b8f2     lcall set_reg_AE
  F000:08F9  c45e06         les bx, ptr [bp + 6]
  F000:08FC  268a4707       mov al, byte ptr es:[bx + 7]
  F000:0900  2ae4           sub ah, ah
  F000:0902  50             push ax
  F000:0903  9a102ab8f2     lcall set_reg_AF
  F000:0908  c45e06         les bx, ptr [bp + 6]
  F000:090B  268a4703       mov al, byte ptr es:[bx + 3]
  F000:090F  2ae4           sub ah, ah
  F000:0911  50             push ax
  F000:0912  9ad229b8f2     lcall set_reg_AC
  F000:0917  83c406         add sp, 6
  F000:091A  9ab631b8f2     lcall mark_something_new
  F000:091F  1f             pop ds
  F000:0920  5d             pop bp
  F000:0921  cb             retf 

; ---------------- msg_1F06   linear F0922
; registers A4, A6, A7
; called from F000:023C
msg_1F06:
  F000:0922  55             push bp
  F000:0923  8bec           mov bp, sp
  F000:0925  83ec04         sub sp, 4
  F000:0928  1e             push ds
  F000:0929  b84000         mov ax, 0x40
  F000:092C  8ed8           mov ds, ax
  F000:092E  c45e06         les bx, ptr [bp + 6]
  F000:0931  268a4703       mov al, byte ptr es:[bx + 3]
  F000:0935  240f           and al, 0xf
  F000:0937  8846fe         mov byte ptr [bp - 2], al
  F000:093A  c45e06         les bx, ptr [bp + 6]
  F000:093D  268a4703       mov al, byte ptr es:[bx + 3]
  F000:0941  2ae4           sub ah, ah
  F000:0943  b104           mov cl, 4
  F000:0945  d3f8           sar ax, cl
  F000:0947  8846fd         mov byte ptr [bp - 3], al
  F000:094A  8a46fe         mov al, byte ptr [bp - 2]
  F000:094D  b103           mov cl, 3
  F000:094F  d2e0           shl al, cl
  F000:0951  0246fd         add al, byte ptr [bp - 3]
  F000:0954  8846ff         mov byte ptr [bp - 1], al
  F000:0957  c45e06         les bx, ptr [bp + 6]
  F000:095A  26ff7744       push word ptr es:[bx + 0x44]
  F000:095E  9a4e2ab8f2     lcall set_reg_A6
  F000:0963  c45e06         les bx, ptr [bp + 6]
  F000:0966  26ff7746       push word ptr es:[bx + 0x46]
  F000:096A  9a6d2ab8f2     lcall set_reg_A7
  F000:096F  8a46ff         mov al, byte ptr [bp - 1]
  F000:0972  2ae4           sub ah, ah
  F000:0974  50             push ax
  F000:0975  9a2f2ab8f2     lcall set_reg_A4
  F000:097A  83c406         add sp, 6
  F000:097D  9ab631b8f2     lcall mark_something_new
  F000:0982  1f             pop ds
  F000:0983  8be5           mov sp, bp
  F000:0985  5d             pop bp
  F000:0986  cb             retf 

; ---------------- msg_1F03   linear F0987
; registers A8, AA, AB
; called from F000:0230
msg_1F03:
  F000:0987  55             push bp
  F000:0988  8bec           mov bp, sp
  F000:098A  83ec04         sub sp, 4
  F000:098D  1e             push ds
  F000:098E  b84000         mov ax, 0x40
  F000:0991  8ed8           mov ds, ax
  F000:0993  c45e06         les bx, ptr [bp + 6]
  F000:0996  268a4703       mov al, byte ptr es:[bx + 3]
  F000:099A  240f           and al, 0xf
  F000:099C  8846fe         mov byte ptr [bp - 2], al
  F000:099F  c45e06         les bx, ptr [bp + 6]
  F000:09A2  268a4703       mov al, byte ptr es:[bx + 3]
  F000:09A6  2ae4           sub ah, ah
  F000:09A8  b104           mov cl, 4
  F000:09AA  d3f8           sar ax, cl
  F000:09AC  8846fd         mov byte ptr [bp - 3], al
  F000:09AF  8a46fe         mov al, byte ptr [bp - 2]
  F000:09B2  2ae4           sub ah, ah
  F000:09B4  8bc8           mov cx, ax
  F000:09B6  03c0           add ax, ax
  F000:09B8  03c1           add ax, cx
  F000:09BA  0246fd         add al, byte ptr [bp - 3]
  F000:09BD  8846ff         mov byte ptr [bp - 1], al
  F000:09C0  c45e06         les bx, ptr [bp + 6]
  F000:09C3  268a4705       mov al, byte ptr es:[bx + 5]
  F000:09C7  2ae4           sub ah, ah
  F000:09C9  50             push ax
  F000:09CA  9aab2ab8f2     lcall set_reg_AA
  F000:09CF  c45e06         les bx, ptr [bp + 6]
  F000:09D2  268a4707       mov al, byte ptr es:[bx + 7]
  F000:09D6  2ae4           sub ah, ah
  F000:09D8  50             push ax
  F000:09D9  9aca2ab8f2     lcall set_reg_AB
  F000:09DE  8a46ff         mov al, byte ptr [bp - 1]
  F000:09E1  2ae4           sub ah, ah
  F000:09E3  50             push ax
  F000:09E4  9a8c2ab8f2     lcall set_reg_A8
  F000:09E9  83c406         add sp, 6
  F000:09EC  9ab631b8f2     lcall mark_something_new
  F000:09F1  1f             pop ds
  F000:09F2  8be5           mov sp, bp
  F000:09F4  5d             pop bp
  F000:09F5  cb             retf 

; ---------------- msg_90_AfcCurr   linear F09F6
; register 70
; called from F000:0661
msg_90_AfcCurr:
  F000:09F6  55             push bp
  F000:09F7  8bec           mov bp, sp
  F000:09F9  1e             push ds
  F000:09FA  b84000         mov ax, 0x40
  F000:09FD  8ed8           mov ds, ax
  F000:09FF  c45e06         les bx, ptr [bp + 6]
  F000:0A02  26ff7742       push word ptr es:[bx + 0x42]
  F000:0A06  9a3d27b8f2     lcall set_reg_70_AfcCurr
  F000:0A0B  44             inc sp
  F000:0A0C  44             inc sp
  F000:0A0D  9ab631b8f2     lcall mark_something_new
  F000:0A12  1f             pop ds
  F000:0A13  5d             pop bp
  F000:0A14  cb             retf 

; ---------------- msg_91_AfcAlinX   linear F0A15
; register 62
; called from F000:066C
msg_91_AfcAlinX:
  F000:0A15  55             push bp
  F000:0A16  8bec           mov bp, sp
  F000:0A18  1e             push ds
  F000:0A19  b84000         mov ax, 0x40
  F000:0A1C  8ed8           mov ds, ax
  F000:0A1E  c45e06         les bx, ptr [bp + 6]
  F000:0A21  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0A25  2ae4           sub ah, ah
  F000:0A27  50             push ax
  F000:0A28  9a9d26b8f2     lcall set_reg_62_AfcAlinX
  F000:0A2D  44             inc sp
  F000:0A2E  44             inc sp
  F000:0A2F  9ab631b8f2     lcall mark_something_new
  F000:0A34  1f             pop ds
  F000:0A35  5d             pop bp
  F000:0A36  cb             retf 

; ---------------- msg_92_AfcAlinY   linear F0A37
; register 63
; called from F000:0677
msg_92_AfcAlinY:
  F000:0A37  55             push bp
  F000:0A38  8bec           mov bp, sp
  F000:0A3A  1e             push ds
  F000:0A3B  b84000         mov ax, 0x40
  F000:0A3E  8ed8           mov ds, ax
  F000:0A40  c45e06         les bx, ptr [bp + 6]
  F000:0A43  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0A47  2ae4           sub ah, ah
  F000:0A49  50             push ax
  F000:0A4A  9ac826b8f2     lcall set_reg_63_AfcAlinY
  F000:0A4F  44             inc sp
  F000:0A50  44             inc sp
  F000:0A51  9ab631b8f2     lcall mark_something_new
  F000:0A56  1f             pop ds
  F000:0A57  5d             pop bp
  F000:0A58  cb             retf 

; ---------------- msg_8E_FineShiftX   linear F0A59
; register 60
; called from F000:064B
msg_8E_FineShiftX:
  F000:0A59  55             push bp
  F000:0A5A  8bec           mov bp, sp
  F000:0A5C  1e             push ds
  F000:0A5D  b84000         mov ax, 0x40
  F000:0A60  8ed8           mov ds, ax
  F000:0A62  c45e06         les bx, ptr [bp + 6]
  F000:0A65  26ff7742       push word ptr es:[bx + 0x42]
  F000:0A69  9a4726b8f2     lcall set_reg_60_FineShiftX
  F000:0A6E  44             inc sp
  F000:0A6F  44             inc sp
  F000:0A70  9ab631b8f2     lcall mark_something_new
  F000:0A75  1f             pop ds
  F000:0A76  5d             pop bp
  F000:0A77  cb             retf 

; ---------------- msg_8F_FineShiftY   linear F0A78
; register 61
; called from F000:0656
msg_8F_FineShiftY:
  F000:0A78  55             push bp
  F000:0A79  8bec           mov bp, sp
  F000:0A7B  1e             push ds
  F000:0A7C  b84000         mov ax, 0x40
  F000:0A7F  8ed8           mov ds, ax
  F000:0A81  c45e06         les bx, ptr [bp + 6]
  F000:0A84  26ff7742       push word ptr es:[bx + 0x42]
  F000:0A88  9a7226b8f2     lcall set_reg_61_FineShiftY
  F000:0A8D  44             inc sp
  F000:0A8E  44             inc sp
  F000:0A8F  9ab631b8f2     lcall mark_something_new
  F000:0A94  1f             pop ds
  F000:0A95  5d             pop bp
  F000:0A96  cb             retf 

; ---------------- msg_1F00_wd   linear F0A97
; register WD, and the WD on the photo text (item 4)
; called from F000:0218
msg_1F00_wd:
  F000:0A97  55             push bp
  F000:0A98  8bec           mov bp, sp
  F000:0A9A  1e             push ds
  F000:0A9B  b84000         mov ax, 0x40
  F000:0A9E  8ed8           mov ds, ax
  F000:0AA0  c45e06         les bx, ptr [bp + 6]
  F000:0AA3  26ff7742       push word ptr es:[bx + 0x42]
  F000:0AA7  9a3725b8f2     lcall set_reg_38_WD
  F000:0AAC  9ab631b8f2     lcall mark_something_new
  F000:0AB1  2bc0           sub ax, ax
  F000:0AB3  50             push ax
  F000:0AB4  50             push ax
  F000:0AB5  c45e06         les bx, ptr [bp + 6]
  F000:0AB8  26ff7742       push word ptr es:[bx + 0x42]
  F000:0ABC  b80400         mov ax, 4
  F000:0ABF  50             push ax
  F000:0AC0  9a0300cbf6     lcall photo_text
  F000:0AC5  83c40a         add sp, 0xa
  F000:0AC8  1f             pop ds
  F000:0AC9  5d             pop bp
  F000:0ACA  cb             retf 

; ---------------- msg_63_vacuum_status   linear F0ACB
; register vacuum state. With state 5 the pressure text is cleared
; called from F000:03D8
msg_63_vacuum_status:
  F000:0ACB  55             push bp
  F000:0ACC  8bec           mov bp, sp
  F000:0ACE  1e             push ds
  F000:0ACF  b84000         mov ax, 0x40
  F000:0AD2  8ed8           mov ds, ax
  F000:0AD4  c45e06         les bx, ptr [bp + 6]
  F000:0AD7  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0ADB  2ae4           sub ah, ah
  F000:0ADD  50             push ax
  F000:0ADE  9a171fb8f2     lcall set_reg_01_EvacSeq
  F000:0AE3  44             inc sp
  F000:0AE4  44             inc sp
  F000:0AE5  9ab631b8f2     lcall mark_something_new
  F000:0AEA  c45e06         les bx, ptr [bp + 6]
  F000:0AED  26807f0105     cmp byte ptr es:[bx + 1], 5
  F000:0AF2  751a           jne loc_F000_0B0E
  F000:0AF4  2bc0           sub ax, ax
  F000:0AF6  50             push ax
  F000:0AF7  50             push ax
  F000:0AF8  2bc0           sub ax, ax
  F000:0AFA  50             push ax
  F000:0AFB  b00a           mov al, 0xa
  F000:0AFD  50             push ax
  F000:0AFE  9a0300cbf6     lcall photo_text
  F000:0B03  2bc0           sub ax, ax
  F000:0B05  50             push ax
  F000:0B06  9a1b20b8f2     lcall set_shown_pressure
  F000:0B0B  83c40a         add sp, 0xa
loc_F000_0B0E:
  F000:0B0E  1f             pop ds
  F000:0B0F  5d             pop bp
  F000:0B10  cb             retf 

; ---------------- msg_67_airlock_status   linear F0B11
; register airlock state
; called from F000:041A
msg_67_airlock_status:
  F000:0B11  55             push bp
  F000:0B12  8bec           mov bp, sp
  F000:0B14  1e             push ds
  F000:0B15  b84000         mov ax, 0x40
  F000:0B18  8ed8           mov ds, ax
  F000:0B1A  c45e06         les bx, ptr [bp + 6]
  F000:0B1D  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0B21  2ae4           sub ah, ah
  F000:0B23  50             push ax
  F000:0B24  9a8121b8f2     lcall set_reg_0F_AlcSeq
  F000:0B29  44             inc sp
  F000:0B2A  44             inc sp
  F000:0B2B  9ab631b8f2     lcall mark_something_new
  F000:0B30  1f             pop ds
  F000:0B31  5d             pop bp
  F000:0B32  cb             retf 

; ---------------- msg_64_evac_fault   linear F0B33
; register EVAC fault number
; called from F000:03E4
msg_64_evac_fault:
  F000:0B33  55             push bp
  F000:0B34  8bec           mov bp, sp
  F000:0B36  1e             push ds
  F000:0B37  b84000         mov ax, 0x40
  F000:0B3A  8ed8           mov ds, ax
  F000:0B3C  c45e06         les bx, ptr [bp + 6]
  F000:0B3F  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0B43  2ae4           sub ah, ah
  F000:0B45  50             push ax
  F000:0B46  9a421fb8f2     lcall set_reg_02_EvacErr
  F000:0B4B  44             inc sp
  F000:0B4C  44             inc sp
  F000:0B4D  9ab631b8f2     lcall mark_something_new
  F000:0B52  1f             pop ds
  F000:0B53  5d             pop bp
  F000:0B54  cb             retf 

; ---------------- msg_65_evac_switches   linear F0B55
; register EVAC switches
; called from F000:03F0
msg_65_evac_switches:
  F000:0B55  55             push bp
  F000:0B56  8bec           mov bp, sp
  F000:0B58  1e             push ds
  F000:0B59  b84000         mov ax, 0x40
  F000:0B5C  8ed8           mov ds, ax
  F000:0B5E  c45e06         les bx, ptr [bp + 6]
  F000:0B61  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0B65  2ae4           sub ah, ah
  F000:0B67  50             push ax
  F000:0B68  9a611fb8f2     lcall set_reg_03_EvacAtt
  F000:0B6D  44             inc sp
  F000:0B6E  44             inc sp
  F000:0B6F  9ab631b8f2     lcall mark_something_new
  F000:0B74  1f             pop ds
  F000:0B75  5d             pop bp
  F000:0B76  cb             retf 

; ---------------- msg_40_HT   linear F0B77
; register 10
; called from F000:027E
msg_40_HT:
  F000:0B77  55             push bp
  F000:0B78  8bec           mov bp, sp
  F000:0B7A  1e             push ds
  F000:0B7B  b84000         mov ax, 0x40
  F000:0B7E  8ed8           mov ds, ax
  F000:0B80  c45e06         les bx, ptr [bp + 6]
  F000:0B83  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0B87  2ae4           sub ah, ah
  F000:0B89  93             xchg bx, ax
  F000:0B8A  83fb04         cmp bx, 4
  F000:0B8D  772d           ja loc_F000_0BBC
  F000:0B8F  d1e3           shl bx, 1
  F000:0B91  2effa7960b     jmp word ptr cs:[bx + 0xb96]
  ; jump table, 5 entries
  F000:0B96  .dw loc_F000_0BBC   ; 0
  F000:0B98  .dw loc_F000_0BBC   ; 1
  F000:0B9A  .dw loc_F000_0BA2   ; 2
  F000:0B9C  .dw loc_F000_0BBC   ; 3
  F000:0B9E  .dw loc_F000_0BA2   ; 4
  F0BA0  .data eb 1a                                            ..
loc_F000_0BA2:
  F000:0BA2  c45e06         les bx, ptr [bp + 6]
  F000:0BA5  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0BA9  2ae4           sub ah, ah
  F000:0BAB  d1f8           sar ax, 1
  F000:0BAD  d1f8           sar ax, 1
  F000:0BAF  50             push ax
  F000:0BB0  9a4722b8f2     lcall set_reg_10_HT
  F000:0BB5  44             inc sp
  F000:0BB6  44             inc sp
  F000:0BB7  9ab631b8f2     lcall mark_something_new
loc_F000_0BBC:
  F000:0BBC  1f             pop ds
  F000:0BBD  5d             pop bp
  F000:0BBE  cb             retf 

; ---------------- msg_42_evac_request   linear F0BBF
; registers F6, FB. 4280 starts the 0.5 s wait
; called from F000:0296
msg_42_evac_request:
  F000:0BBF  55             push bp
  F000:0BC0  8bec           mov bp, sp
  F000:0BC2  1e             push ds
  F000:0BC3  b84000         mov ax, 0x40
  F000:0BC6  8ed8           mov ds, ax
  F000:0BC8  c45e06         les bx, ptr [bp + 6]
  F000:0BCB  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0BCF  2ae4           sub ah, ah
  F000:0BD1  3cf2           cmp al, 0xf2
  F000:0BD3  740a           je loc_F000_0BDF
  F000:0BD5  3cf4           cmp al, 0xf4
  F000:0BD7  7406           je loc_F000_0BDF
  F000:0BD9  3c80           cmp al, 0x80
  F000:0BDB  741f           je loc_F000_0BFC
  F000:0BDD  eb29           jmp loc_F000_0C08
loc_F000_0BDF:
  F000:0BDF  c45e06         les bx, ptr [bp + 6]
  F000:0BE2  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0BE6  250f00         and ax, 0xf
  F000:0BE9  d1f8           sar ax, 1
  F000:0BEB  d1f8           sar ax, 1
  F000:0BED  50             push ax
  F000:0BEE  9aac21b8f2     lcall set_reg_F6_EvacPermission
  F000:0BF3  44             inc sp
  F000:0BF4  44             inc sp
  F000:0BF5  9ab631b8f2     lcall mark_something_new
  F000:0BFA  eb0c           jmp loc_F000_0C08
loc_F000_0BFC:
  F000:0BFC  c70622130100   mov word ptr [0x1322], 1               ; evac_answer_wait
  F000:0C02  c7060c000000   mov word ptr [0xc], 0                  ; pc_alive
loc_F000_0C08:
  F000:0C08  1f             pop ds
  F000:0C09  5d             pop bp
  F000:0C0A  cb             retf 

; ---------------- answer_evac_request   linear F0C0B
; 0.5 s after 4280
; called from F000:221D
answer_evac_request:
  F000:0C0B  55             push bp
  F000:0C0C  8bec           mov bp, sp
  F000:0C0E  1e             push ds
  F000:0C0F  b84000         mov ax, 0x40
  F000:0C12  8ed8           mov ds, ax
  F000:0C14  833e0c0001     cmp word ptr [0xc], 1                  ; pc_alive
  F000:0C19  750c           jne loc_F000_0C27
  F000:0C1B  9a801fb8f2     lcall set_reg_FB_EvacSwitch_ON
  F000:0C20  9ab631b8f2     lcall mark_something_new
  F000:0C25  eb0b           jmp loc_F000_0C32
loc_F000_0C27:
  F000:0C27  b80142         mov ax, 0x4201
  F000:0C2A  50             push ax
  F000:0C2B  9a1f0cb8f2     lcall bus_send_2_checked
  F000:0C30  44             inc sp
  F000:0C31  44             inc sp
loc_F000_0C32:
  F000:0C32  1f             pop ds
  F000:0C33  5d             pop bp
  F000:0C34  cb             retf 

; ---------------- pc_watchdog_check   linear F0C35
; 2.5 s after 77E0
; called from F000:222E
pc_watchdog_check:
  F000:0C35  55             push bp
  F000:0C36  8bec           mov bp, sp
  F000:0C38  1e             push ds
  F000:0C39  b84000         mov ax, 0x40
  F000:0C3C  8ed8           mov ds, ax
  F000:0C3E  833e0c0001     cmp word ptr [0xc], 1                  ; pc_alive
  F000:0C43  7508           jne loc_F000_0C4D
  F000:0C45  c7060c000000   mov word ptr [0xc], 0                  ; pc_alive
  F000:0C4B  eb0f           jmp loc_F000_0C5C
loc_F000_0C4D:
  F000:0C4D  0e             push cs
  F000:0C4E  e87013         call pc_watchdog_stop
  F000:0C51  b8e177         mov ax, 0x77e1
  F000:0C54  50             push ax
  F000:0C55  9a1f0cb8f2     lcall bus_send_2_checked
  F000:0C5A  44             inc sp
  F000:0C5B  44             inc sp
loc_F000_0C5C:
  F000:0C5C  1f             pop ds
  F000:0C5D  5d             pop bp
  F000:0C5E  cb             retf 

; ---------------- msg_43_VentPermission   linear F0C5F
; register F7
; called from F000:02A2
msg_43_VentPermission:
  F000:0C5F  55             push bp
  F000:0C60  8bec           mov bp, sp
  F000:0C62  1e             push ds
  F000:0C63  b84000         mov ax, 0x40
  F000:0C66  8ed8           mov ds, ax
  F000:0C68  c45e06         les bx, ptr [bp + 6]
  F000:0C6B  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0C6F  2ae4           sub ah, ah
  F000:0C71  3cf2           cmp al, 0xf2
  F000:0C73  7404           je loc_F000_0C79
  F000:0C75  3cf4           cmp al, 0xf4
  F000:0C77  751b           jne loc_F000_0C94
loc_F000_0C79:
  F000:0C79  c45e06         les bx, ptr [bp + 6]
  F000:0C7C  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0C80  250f00         and ax, 0xf
  F000:0C83  d1f8           sar ax, 1
  F000:0C85  d1f8           sar ax, 1
  F000:0C87  50             push ax
  F000:0C88  9acb21b8f2     lcall set_reg_F7_VentPermission
  F000:0C8D  44             inc sp
  F000:0C8E  44             inc sp
  F000:0C8F  9ab631b8f2     lcall mark_something_new
loc_F000_0C94:
  F000:0C94  1f             pop ds
  F000:0C95  5d             pop bp
  F000:0C96  cb             retf 

; ---------------- msg_44_vacuum_mode   linear F0C97
; register 00, F8
; called from F000:02AE
msg_44_vacuum_mode:
  F000:0C97  55             push bp
  F000:0C98  8bec           mov bp, sp
  F000:0C9A  1e             push ds
  F000:0C9B  b84000         mov ax, 0x40
  F000:0C9E  8ed8           mov ds, ax
  F000:0CA0  c45e06         les bx, ptr [bp + 6]
  F000:0CA3  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0CA7  2ae4           sub ah, ah
  F000:0CA9  0ac0           or al, al
  F000:0CAB  7503           jne loc_F000_0CB0
  F000:0CAD  e98000         jmp loc_F000_0D30
loc_F000_0CB0:
  F000:0CB0  3c01           cmp al, 1
  F000:0CB2  747c           je loc_F000_0D30
  F000:0CB4  3c02           cmp al, 2
  F000:0CB6  740e           je loc_F000_0CC6
  F000:0CB8  3c04           cmp al, 4
  F000:0CBA  740a           je loc_F000_0CC6
  F000:0CBC  3cf2           cmp al, 0xf2
  F000:0CBE  7455           je loc_F000_0D15
  F000:0CC0  3cf4           cmp al, 0xf4
  F000:0CC2  7451           je loc_F000_0D15
  F000:0CC4  eb6a           jmp loc_F000_0D30
loc_F000_0CC6:
  F000:0CC6  c45e06         les bx, ptr [bp + 6]
  F000:0CC9  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0CCD  2ae4           sub ah, ah
  F000:0CCF  d1f8           sar ax, 1
  F000:0CD1  d1f8           sar ax, 1
  F000:0CD3  50             push ax
  F000:0CD4  9af81eb8f2     lcall set_reg_00_EvacMode
  F000:0CD9  2bc0           sub ax, ax
  F000:0CDB  50             push ax
  F000:0CDC  9a1b20b8f2     lcall set_shown_pressure
  F000:0CE1  9ab631b8f2     lcall mark_something_new
  F000:0CE6  2bc0           sub ax, ax
  F000:0CE8  50             push ax
  F000:0CE9  50             push ax
  F000:0CEA  2bc0           sub ax, ax
  F000:0CEC  50             push ax
  F000:0CED  b00a           mov al, 0xa
  F000:0CEF  50             push ax
  F000:0CF0  9a0300cbf6     lcall photo_text
  F000:0CF5  2bc0           sub ax, ax
  F000:0CF7  50             push ax
  F000:0CF8  50             push ax
  F000:0CF9  c45e06         les bx, ptr [bp + 6]
  F000:0CFC  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D00  2ae4           sub ah, ah
  F000:0D02  d1f8           sar ax, 1
  F000:0D04  d1f8           sar ax, 1
  F000:0D06  50             push ax
  F000:0D07  b81400         mov ax, 0x14
  F000:0D0A  50             push ax
  F000:0D0B  9a0300cbf6     lcall photo_text
  F000:0D10  83c414         add sp, 0x14
  F000:0D13  eb1b           jmp loc_F000_0D30
loc_F000_0D15:
  F000:0D15  c45e06         les bx, ptr [bp + 6]
  F000:0D18  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D1C  250f00         and ax, 0xf
  F000:0D1F  d1f8           sar ax, 1
  F000:0D21  d1f8           sar ax, 1
  F000:0D23  50             push ax
  F000:0D24  9aea21b8f2     lcall set_reg_F8_LvPermission
  F000:0D29  44             inc sp
  F000:0D2A  44             inc sp
  F000:0D2B  9ab631b8f2     lcall mark_something_new
loc_F000_0D30:
  F000:0D30  1f             pop ds
  F000:0D31  5d             pop bp
  F000:0D32  cb             retf 

; ---------------- msg_45_AlcEvacPermission   linear F0D33
; register F9
; called from F000:02BA
msg_45_AlcEvacPermission:
  F000:0D33  55             push bp
  F000:0D34  8bec           mov bp, sp
  F000:0D36  1e             push ds
  F000:0D37  b84000         mov ax, 0x40
  F000:0D3A  8ed8           mov ds, ax
  F000:0D3C  c45e06         les bx, ptr [bp + 6]
  F000:0D3F  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D43  2ae4           sub ah, ah
  F000:0D45  3cf2           cmp al, 0xf2
  F000:0D47  7404           je loc_F000_0D4D
  F000:0D49  3cf4           cmp al, 0xf4
  F000:0D4B  751b           jne loc_F000_0D68
loc_F000_0D4D:
  F000:0D4D  c45e06         les bx, ptr [bp + 6]
  F000:0D50  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D54  250f00         and ax, 0xf
  F000:0D57  d1f8           sar ax, 1
  F000:0D59  d1f8           sar ax, 1
  F000:0D5B  50             push ax
  F000:0D5C  9a0922b8f2     lcall set_reg_F9_AlcEvacPermission
  F000:0D61  44             inc sp
  F000:0D62  44             inc sp
  F000:0D63  9ab631b8f2     lcall mark_something_new
loc_F000_0D68:
  F000:0D68  1f             pop ds
  F000:0D69  5d             pop bp
  F000:0D6A  cb             retf 

; ---------------- msg_46_AlcVentPermission   linear F0D6B
; register FA
; called from F000:02C6
msg_46_AlcVentPermission:
  F000:0D6B  55             push bp
  F000:0D6C  8bec           mov bp, sp
  F000:0D6E  1e             push ds
  F000:0D6F  b84000         mov ax, 0x40
  F000:0D72  8ed8           mov ds, ax
  F000:0D74  c45e06         les bx, ptr [bp + 6]
  F000:0D77  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D7B  2ae4           sub ah, ah
  F000:0D7D  3cf2           cmp al, 0xf2
  F000:0D7F  7404           je loc_F000_0D85
  F000:0D81  3cf4           cmp al, 0xf4
  F000:0D83  751b           jne loc_F000_0DA0
loc_F000_0D85:
  F000:0D85  c45e06         les bx, ptr [bp + 6]
  F000:0D88  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0D8C  250f00         and ax, 0xf
  F000:0D8F  d1f8           sar ax, 1
  F000:0D91  d1f8           sar ax, 1
  F000:0D93  50             push ax
  F000:0D94  9a2822b8f2     lcall set_reg_FA_AlcVentPermission
  F000:0D99  44             inc sp
  F000:0D9A  44             inc sp
  F000:0D9B  9ab631b8f2     lcall mark_something_new
loc_F000_0DA0:
  F000:0DA0  1f             pop ds
  F000:0DA1  5d             pop bp
  F000:0DA2  cb             retf 

; ---------------- msg_61_FilaLamp   linear F0DA3
; register 16
; called from F000:03C0
msg_61_FilaLamp:
  F000:0DA3  55             push bp
  F000:0DA4  8bec           mov bp, sp
  F000:0DA6  1e             push ds
  F000:0DA7  b84000         mov ax, 0x40
  F000:0DAA  8ed8           mov ds, ax
  F000:0DAC  c45e06         les bx, ptr [bp + 6]
  F000:0DAF  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0DB3  2ae4           sub ah, ah
  F000:0DB5  50             push ax
  F000:0DB6  9a2523b8f2     lcall set_reg_16_FilaLamp
  F000:0DBB  44             inc sp
  F000:0DBC  44             inc sp
  F000:0DBD  9ab631b8f2     lcall mark_something_new
  F000:0DC2  1f             pop ds
  F000:0DC3  5d             pop bp
  F000:0DC4  cb             retf 

; ---------------- msg_62_LoadCurr   linear F0DC5
; register 15
; called from F000:03CC
msg_62_LoadCurr:
  F000:0DC5  55             push bp
  F000:0DC6  8bec           mov bp, sp
  F000:0DC8  1e             push ds
  F000:0DC9  b84000         mov ax, 0x40
  F000:0DCC  8ed8           mov ds, ax
  F000:0DCE  c45e06         les bx, ptr [bp + 6]
  F000:0DD1  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0DD5  2ae4           sub ah, ah
  F000:0DD7  50             push ax
  F000:0DD8  9a4423b8f2     lcall set_reg_15_LoadCurr
  F000:0DDD  44             inc sp
  F000:0DDE  44             inc sp
  F000:0DDF  9ab631b8f2     lcall mark_something_new
  F000:0DE4  1f             pop ds
  F000:0DE5  5d             pop bp
  F000:0DE6  cb             retf 

; ---------------- msg_47_BeamBlank   linear F0DE7
; register 24
; called from F000:02D2
msg_47_BeamBlank:
  F000:0DE7  55             push bp
  F000:0DE8  8bec           mov bp, sp
  F000:0DEA  1e             push ds
  F000:0DEB  b84000         mov ax, 0x40
  F000:0DEE  8ed8           mov ds, ax
  F000:0DF0  c45e06         les bx, ptr [bp + 6]
  F000:0DF3  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0DF7  2ae4           sub ah, ah
  F000:0DF9  93             xchg bx, ax
  F000:0DFA  83fb04         cmp bx, 4
  F000:0DFD  772d           ja loc_F000_0E2C
  F000:0DFF  d1e3           shl bx, 1
  F000:0E01  2effa7060e     jmp word ptr cs:[bx + 0xe06]
  ; jump table, 5 entries
  F000:0E06  .dw loc_F000_0E2C   ; 0
  F000:0E08  .dw loc_F000_0E2C   ; 1
  F000:0E0A  .dw loc_F000_0E12   ; 2
  F000:0E0C  .dw loc_F000_0E2C   ; 3
  F000:0E0E  .dw loc_F000_0E12   ; 4
  F0E10  .data eb 1a                                            ..
loc_F000_0E12:
  F000:0E12  c45e06         les bx, ptr [bp + 6]
  F000:0E15  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0E19  2ae4           sub ah, ah
  F000:0E1B  d1f8           sar ax, 1
  F000:0E1D  d1f8           sar ax, 1
  F000:0E1F  50             push ax
  F000:0E20  9a1b24b8f2     lcall set_reg_24_BeamBlank
  F000:0E25  44             inc sp
  F000:0E26  44             inc sp
  F000:0E27  9ab631b8f2     lcall mark_something_new
loc_F000_0E2C:
  F000:0E2C  1f             pop ds
  F000:0E2D  5d             pop bp
  F000:0E2E  cb             retf 

; ---------------- msg_48_OLCL_RESET   linear F0E2F
; register 34
; called from F000:02DE
msg_48_OLCL_RESET:
  F000:0E2F  55             push bp
  F000:0E30  8bec           mov bp, sp
  F000:0E32  1e             push ds
  F000:0E33  b84000         mov ax, 0x40
  F000:0E36  8ed8           mov ds, ax
  F000:0E38  c45e06         les bx, ptr [bp + 6]
  F000:0E3B  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0E3F  2ae4           sub ah, ah
  F000:0E41  0ac0           or al, al
  F000:0E43  743c           je loc_F000_0E81
  F000:0E45  3c01           cmp al, 1
  F000:0E47  7438           je loc_F000_0E81
  F000:0E49  3c02           cmp al, 2
  F000:0E4B  740e           je loc_F000_0E5B
  F000:0E4D  3c04           cmp al, 4
  F000:0E4F  740a           je loc_F000_0E5B
  F000:0E51  3c12           cmp al, 0x12
  F000:0E53  7411           je loc_F000_0E66
  F000:0E55  3c14           cmp al, 0x14
  F000:0E57  740d           je loc_F000_0E66
  F000:0E59  eb26           jmp loc_F000_0E81
loc_F000_0E5B:
  F000:0E5B  c45e06         les bx, ptr [bp + 6]
  F000:0E5E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0E62  2ae4           sub ah, ah
  F000:0E64  eb0a           jmp loc_F000_0E70
loc_F000_0E66:
  F000:0E66  c45e06         les bx, ptr [bp + 6]
  F000:0E69  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0E6D  250f00         and ax, 0xf
loc_F000_0E70:
  F000:0E70  d1f8           sar ax, 1
  F000:0E72  d1f8           sar ax, 1
  F000:0E74  50             push ax
  F000:0E75  9a9724b8f2     lcall set_reg_34_OLCL_RESET
  F000:0E7A  44             inc sp
  F000:0E7B  44             inc sp
  F000:0E7C  9ab631b8f2     lcall mark_something_new
loc_F000_0E81:
  F000:0E81  1f             pop ds
  F000:0E82  5d             pop bp
  F000:0E83  cb             retf 

; ---------------- msg_49_OLWobb   linear F0E84
; register 37
; called from F000:02EA
msg_49_OLWobb:
  F000:0E84  55             push bp
  F000:0E85  8bec           mov bp, sp
  F000:0E87  1e             push ds
  F000:0E88  b84000         mov ax, 0x40
  F000:0E8B  8ed8           mov ds, ax
  F000:0E8D  c45e06         les bx, ptr [bp + 6]
  F000:0E90  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0E94  2ae4           sub ah, ah
  F000:0E96  93             xchg bx, ax
  F000:0E97  83fb04         cmp bx, 4
  F000:0E9A  772d           ja loc_F000_0EC9
  F000:0E9C  d1e3           shl bx, 1
  F000:0E9E  2effa7a30e     jmp word ptr cs:[bx + 0xea3]
  ; jump table, 5 entries
  F000:0EA3  .dw loc_F000_0EC9   ; 0
  F000:0EA5  .dw loc_F000_0EC9   ; 1
  F000:0EA7  .dw loc_F000_0EAF   ; 2
  F000:0EA9  .dw loc_F000_0EC9   ; 3
  F000:0EAB  .dw loc_F000_0EAF   ; 4
  F0EAD  .data eb 1a                                            ..
loc_F000_0EAF:
  F000:0EAF  c45e06         les bx, ptr [bp + 6]
  F000:0EB2  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0EB6  2ae4           sub ah, ah
  F000:0EB8  d1f8           sar ax, 1
  F000:0EBA  d1f8           sar ax, 1
  F000:0EBC  50             push ax
  F000:0EBD  9a0c25b8f2     lcall set_reg_37_OLWobb
  F000:0EC2  44             inc sp
  F000:0EC3  44             inc sp
  F000:0EC4  9ab631b8f2     lcall mark_something_new
loc_F000_0EC9:
  F000:0EC9  1f             pop ds
  F000:0ECA  5d             pop bp
  F000:0ECB  cb             retf 

; ---------------- msg_4A_DFC   linear F0ECC
; register 36
; called from F000:02F6
msg_4A_DFC:
  F000:0ECC  55             push bp
  F000:0ECD  8bec           mov bp, sp
  F000:0ECF  1e             push ds
  F000:0ED0  b84000         mov ax, 0x40
  F000:0ED3  8ed8           mov ds, ax
  F000:0ED5  c45e06         les bx, ptr [bp + 6]
  F000:0ED8  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0EDC  2ae4           sub ah, ah
  F000:0EDE  93             xchg bx, ax
  F000:0EDF  83fb04         cmp bx, 4
  F000:0EE2  772d           ja loc_F000_0F11
  F000:0EE4  d1e3           shl bx, 1
  F000:0EE6  2effa7eb0e     jmp word ptr cs:[bx + 0xeeb]
  ; jump table, 5 entries
  F000:0EEB  .dw loc_F000_0F11   ; 0
  F000:0EED  .dw loc_F000_0F11   ; 1
  F000:0EEF  .dw loc_F000_0EF7   ; 2
  F000:0EF1  .dw loc_F000_0F11   ; 3
  F000:0EF3  .dw loc_F000_0EF7   ; 4
  F0EF5  .data eb 1a                                            ..
loc_F000_0EF7:
  F000:0EF7  c45e06         les bx, ptr [bp + 6]
  F000:0EFA  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0EFE  2ae4           sub ah, ah
  F000:0F00  d1f8           sar ax, 1
  F000:0F02  d1f8           sar ax, 1
  F000:0F04  50             push ax
  F000:0F05  9ae124b8f2     lcall set_reg_36_DFC
  F000:0F0A  44             inc sp
  F000:0F0B  44             inc sp
  F000:0F0C  9ab631b8f2     lcall mark_something_new
loc_F000_0F11:
  F000:0F11  1f             pop ds
  F000:0F12  5d             pop bp
  F000:0F13  cb             retf 

; ---------------- msg_4B_ScanSpeed   linear F0F14
; register 51
; called from F000:0302
msg_4B_ScanSpeed:
  F000:0F14  55             push bp
  F000:0F15  8bec           mov bp, sp
  F000:0F17  1e             push ds
  F000:0F18  b84000         mov ax, 0x40
  F000:0F1B  8ed8           mov ds, ax
  F000:0F1D  c45e06         les bx, ptr [bp + 6]
  F000:0F20  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0F24  25f000         and ax, 0xf0
  F000:0F27  3d8000         cmp ax, 0x80
  F000:0F2A  c45e06         les bx, ptr [bp + 6]
  F000:0F2D  7516           jne loc_F000_0F45
  F000:0F2F  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0F33  250f00         and ax, 0xf
  F000:0F36  50             push ax
  F000:0F37  9ab325b8f2     lcall set_reg_51_ScanSpeed
  F000:0F3C  44             inc sp
  F000:0F3D  44             inc sp
  F000:0F3E  9ab631b8f2     lcall mark_something_new
  F000:0F43  eb05           jmp loc_F000_0F4A
loc_F000_0F45:
  F000:0F45  26f64701f0     test byte ptr es:[bx + 1], 0xf0
loc_F000_0F4A:
  F000:0F4A  1f             pop ds
  F000:0F4B  5d             pop bp
  F000:0F4C  cb             retf 

; ---------------- msg_4D_AfcWobb   linear F0F4D
; register 71
; called from F000:030E
msg_4D_AfcWobb:
  F000:0F4D  55             push bp
  F000:0F4E  8bec           mov bp, sp
  F000:0F50  1e             push ds
  F000:0F51  b84000         mov ax, 0x40
  F000:0F54  8ed8           mov ds, ax
  F000:0F56  c45e06         les bx, ptr [bp + 6]
  F000:0F59  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0F5D  2ae4           sub ah, ah
  F000:0F5F  93             xchg bx, ax
  F000:0F60  83fb04         cmp bx, 4
  F000:0F63  772d           ja loc_F000_0F92
  F000:0F65  d1e3           shl bx, 1
  F000:0F67  2effa76c0f     jmp word ptr cs:[bx + 0xf6c]
  ; jump table, 5 entries
  F000:0F6C  .dw loc_F000_0F92   ; 0
  F000:0F6E  .dw loc_F000_0F92   ; 1
  F000:0F70  .dw loc_F000_0F78   ; 2
  F000:0F72  .dw loc_F000_0F92   ; 3
  F000:0F74  .dw loc_F000_0F78   ; 4
  F0F76  .data eb 1a                                            ..
loc_F000_0F78:
  F000:0F78  c45e06         les bx, ptr [bp + 6]
  F000:0F7B  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0F7F  2ae4           sub ah, ah
  F000:0F81  d1f8           sar ax, 1
  F000:0F83  d1f8           sar ax, 1
  F000:0F85  50             push ax
  F000:0F86  9a6827b8f2     lcall set_reg_71_AfcWobb
  F000:0F8B  44             inc sp
  F000:0F8C  44             inc sp
  F000:0F8D  9ab631b8f2     lcall mark_something_new
loc_F000_0F92:
  F000:0F92  1f             pop ds
  F000:0F93  5d             pop bp
  F000:0F94  cb             retf 

; ---------------- msg_4E_Rrd   linear F0F95
; register 53
; called from F000:031A
msg_4E_Rrd:
  F000:0F95  55             push bp
  F000:0F96  8bec           mov bp, sp
  F000:0F98  1e             push ds
  F000:0F99  b84000         mov ax, 0x40
  F000:0F9C  8ed8           mov ds, ax
  F000:0F9E  c45e06         les bx, ptr [bp + 6]
  F000:0FA1  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0FA5  2ae4           sub ah, ah
  F000:0FA7  93             xchg bx, ax
  F000:0FA8  83fb04         cmp bx, 4
  F000:0FAB  772d           ja loc_F000_0FDA
  F000:0FAD  d1e3           shl bx, 1
  F000:0FAF  2effa7b40f     jmp word ptr cs:[bx + 0xfb4]
  ; jump table, 5 entries
  F000:0FB4  .dw loc_F000_0FDA   ; 0
  F000:0FB6  .dw loc_F000_0FDA   ; 1
  F000:0FB8  .dw loc_F000_0FC0   ; 2
  F000:0FBA  .dw loc_F000_0FDA   ; 3
  F000:0FBC  .dw loc_F000_0FC0   ; 4
  F0FBE  .data eb 1a                                            ..
loc_F000_0FC0:
  F000:0FC0  c45e06         les bx, ptr [bp + 6]
  F000:0FC3  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0FC7  2ae4           sub ah, ah
  F000:0FC9  d1f8           sar ax, 1
  F000:0FCB  d1f8           sar ax, 1
  F000:0FCD  50             push ax
  F000:0FCE  9afd25b8f2     lcall set_reg_53_Rrd
  F000:0FD3  44             inc sp
  F000:0FD4  44             inc sp
  F000:0FD5  9ab631b8f2     lcall mark_something_new
loc_F000_0FDA:
  F000:0FDA  1f             pop ds
  F000:0FDB  5d             pop bp
  F000:0FDC  cb             retf 

; ---------------- msg_4F_image_signal   linear F0FDD
; register signal, port 210 bit 7 (1 for signals 5 and 6), signal name on the photo text
; called from F000:0326
msg_4F_image_signal:
  F000:0FDD  55             push bp
  F000:0FDE  8bec           mov bp, sp
  F000:0FE0  1e             push ds
  F000:0FE1  b84000         mov ax, 0x40
  F000:0FE4  8ed8           mov ds, ax
  F000:0FE6  c45e06         les bx, ptr [bp + 6]
  F000:0FE9  268a4701       mov al, byte ptr es:[bx + 1]
  F000:0FED  251f00         and ax, 0x1f
  F000:0FF0  50             push ax
  F000:0FF1  9ad127b8f2     lcall set_reg_82_Ims
  F000:0FF6  9ab631b8f2     lcall mark_something_new
  F000:0FFB  c45e06         les bx, ptr [bp + 6]
  F000:0FFE  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1002  251f00         and ax, 0x1f
  F000:1005  3d0500         cmp ax, 5
  F000:1008  740f           je loc_F000_1019
  F000:100A  c45e06         les bx, ptr [bp + 6]
  F000:100D  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1011  251f00         and ax, 0x1f
  F000:1014  3d0600         cmp ax, 6
  F000:1017  7504           jne loc_F000_101D
loc_F000_1019:
  F000:1019  b80100         mov ax, 1
  F000:101C  a92bc0         test ax, 0xc02b                        ; loc_F000_101D is inside: sub ax, ax
  F000:101F  50             push ax
  F000:1020  9ac00cd9f5     lcall out_210_bit7
  F000:1025  2bc0           sub ax, ax
  F000:1027  50             push ax
  F000:1028  50             push ax
  F000:1029  c45e06         les bx, ptr [bp + 6]
  F000:102C  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1030  251f00         and ax, 0x1f
  F000:1033  50             push ax
  F000:1034  b80900         mov ax, 9
  F000:1037  50             push ax
  F000:1038  9a0300cbf6     lcall photo_text
  F000:103D  83c40c         add sp, 0xc
  F000:1040  1f             pop ds
  F000:1041  5d             pop bp
  F000:1042  cb             retf 

; ---------------- msg_50_Polarity   linear F1043
; register 83
; called from F000:0332
msg_50_Polarity:
  F000:1043  55             push bp
  F000:1044  8bec           mov bp, sp
  F000:1046  1e             push ds
  F000:1047  b84000         mov ax, 0x40
  F000:104A  8ed8           mov ds, ax
  F000:104C  c45e06         les bx, ptr [bp + 6]
  F000:104F  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1053  2ae4           sub ah, ah
  F000:1055  93             xchg bx, ax
  F000:1056  83fb04         cmp bx, 4
  F000:1059  7749           ja loc_F000_10A4
  F000:105B  d1e3           shl bx, 1
  F000:105D  2effa76210     jmp word ptr cs:[bx + 0x1062]
  ; jump table, 5 entries
  F000:1062  .dw loc_F000_10A4   ; 0
  F000:1064  .dw loc_F000_10A4   ; 1
  F000:1066  .dw loc_F000_106E   ; 2
  F000:1068  .dw loc_F000_10A4   ; 3
  F000:106A  .dw loc_F000_106E   ; 4
  F106C  .data eb 36                                            .6
loc_F000_106E:
  F000:106E  c45e06         les bx, ptr [bp + 6]
  F000:1071  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1075  2ae4           sub ah, ah
  F000:1077  d1f8           sar ax, 1
  F000:1079  d1f8           sar ax, 1
  F000:107B  50             push ax
  F000:107C  9af027b8f2     lcall set_reg_83_Polarity
  F000:1081  9ab631b8f2     lcall mark_something_new
  F000:1086  2bc0           sub ax, ax
  F000:1088  50             push ax
  F000:1089  50             push ax
  F000:108A  c45e06         les bx, ptr [bp + 6]
  F000:108D  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1091  2ae4           sub ah, ah
  F000:1093  d1f8           sar ax, 1
  F000:1095  d1f8           sar ax, 1
  F000:1097  50             push ax
  F000:1098  b81500         mov ax, 0x15
  F000:109B  50             push ax
  F000:109C  9a0300cbf6     lcall photo_text
  F000:10A1  83c40a         add sp, 0xa
loc_F000_10A4:
  F000:10A4  1f             pop ds
  F000:10A5  5d             pop bp
  F000:10A6  cb             retf 

; ---------------- msg_51_GainFilter   linear F10A7
; register 87
; called from F000:033E
msg_51_GainFilter:
  F000:10A7  55             push bp
  F000:10A8  8bec           mov bp, sp
  F000:10AA  1e             push ds
  F000:10AB  b84000         mov ax, 0x40
  F000:10AE  8ed8           mov ds, ax
  F000:10B0  c45e06         les bx, ptr [bp + 6]
  F000:10B3  268a4701       mov al, byte ptr es:[bx + 1]
  F000:10B7  250f00         and ax, 0xf
  F000:10BA  50             push ax
  F000:10BB  9a9028b8f2     lcall set_reg_87_GainFilter
  F000:10C0  44             inc sp
  F000:10C1  44             inc sp
  F000:10C2  9ab631b8f2     lcall mark_something_new
  F000:10C7  1f             pop ds
  F000:10C8  5d             pop bp
  F000:10C9  cb             retf 

; ---------------- msg_5C_Polarity   linear F10CA
; register 85
; called from F000:039C
msg_5C_Polarity:
  F000:10CA  55             push bp
  F000:10CB  8bec           mov bp, sp
  F000:10CD  1e             push ds
  F000:10CE  b84000         mov ax, 0x40
  F000:10D1  8ed8           mov ds, ax
  F000:10D3  c45e06         les bx, ptr [bp + 6]
  F000:10D6  268a4701       mov al, byte ptr es:[bx + 1]
  F000:10DA  2ae4           sub ah, ah
  F000:10DC  93             xchg bx, ax
  F000:10DD  83fb04         cmp bx, 4
  F000:10E0  772d           ja loc_F000_110F
  F000:10E2  d1e3           shl bx, 1
  F000:10E4  2effa7e910     jmp word ptr cs:[bx + 0x10e9]
  ; jump table, 5 entries
  F000:10E9  .dw loc_F000_110F   ; 0
  F000:10EB  .dw loc_F000_110F   ; 1
  F000:10ED  .dw loc_F000_10F5   ; 2
  F000:10EF  .dw loc_F000_110F   ; 3
  F000:10F1  .dw loc_F000_10F5   ; 4
  F10F3  .data eb 1a                                            ..
loc_F000_10F5:
  F000:10F5  c45e06         les bx, ptr [bp + 6]
  F000:10F8  268a4701       mov al, byte ptr es:[bx + 1]
  F000:10FC  2ae4           sub ah, ah
  F000:10FE  d1f8           sar ax, 1
  F000:1100  d1f8           sar ax, 1
  F000:1102  50             push ax
  F000:1103  9a4628b8f2     lcall set_reg_85_Polarity
  F000:1108  44             inc sp
  F000:1109  44             inc sp
  F000:110A  9ab631b8f2     lcall mark_something_new
loc_F000_110F:
  F000:110F  1f             pop ds
  F000:1110  5d             pop bp
  F000:1111  cb             retf 

; ---------------- msg_52_ACB   linear F1112
; register 90
; called from F000:034A
msg_52_ACB:
  F000:1112  55             push bp
  F000:1113  8bec           mov bp, sp
  F000:1115  1e             push ds
  F000:1116  b84000         mov ax, 0x40
  F000:1119  8ed8           mov ds, ax
  F000:111B  c45e06         les bx, ptr [bp + 6]
  F000:111E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1122  2ae4           sub ah, ah
  F000:1124  93             xchg bx, ax
  F000:1125  83fb04         cmp bx, 4
  F000:1128  772d           ja loc_F000_1157
  F000:112A  d1e3           shl bx, 1
  F000:112C  2effa73111     jmp word ptr cs:[bx + 0x1131]
  ; jump table, 5 entries
  F000:1131  .dw loc_F000_1157   ; 0
  F000:1133  .dw loc_F000_1157   ; 1
  F000:1135  .dw loc_F000_113D   ; 2
  F000:1137  .dw loc_F000_1157   ; 3
  F000:1139  .dw loc_F000_113D   ; 4
  F113B  .data eb 1a                                            ..
loc_F000_113D:
  F000:113D  c45e06         les bx, ptr [bp + 6]
  F000:1140  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1144  2ae4           sub ah, ah
  F000:1146  d1f8           sar ax, 1
  F000:1148  d1f8           sar ax, 1
  F000:114A  50             push ax
  F000:114B  9abb28b8f2     lcall set_reg_90_ACB
  F000:1150  44             inc sp
  F000:1151  44             inc sp
  F000:1152  9ab631b8f2     lcall mark_something_new
loc_F000_1157:
  F000:1157  1f             pop ds
  F000:1158  5d             pop bp
  F000:1159  cb             retf 

; ---------------- msg_54_ASD   linear F115A
; register 91
; called from F000:0362
msg_54_ASD:
  F000:115A  55             push bp
  F000:115B  8bec           mov bp, sp
  F000:115D  1e             push ds
  F000:115E  b84000         mov ax, 0x40
  F000:1161  8ed8           mov ds, ax
  F000:1163  c45e06         les bx, ptr [bp + 6]
  F000:1166  268a4701       mov al, byte ptr es:[bx + 1]
  F000:116A  2ae4           sub ah, ah
  F000:116C  93             xchg bx, ax
  F000:116D  83fb04         cmp bx, 4
  F000:1170  772d           ja loc_F000_119F
  F000:1172  d1e3           shl bx, 1
  F000:1174  2effa77911     jmp word ptr cs:[bx + 0x1179]
  ; jump table, 5 entries
  F000:1179  .dw loc_F000_119F   ; 0
  F000:117B  .dw loc_F000_119F   ; 1
  F000:117D  .dw loc_F000_1185   ; 2
  F000:117F  .dw loc_F000_119F   ; 3
  F000:1181  .dw loc_F000_1185   ; 4
  F1183  .data eb 1a                                            ..
loc_F000_1185:
  F000:1185  c45e06         les bx, ptr [bp + 6]
  F000:1188  268a4701       mov al, byte ptr es:[bx + 1]
  F000:118C  2ae4           sub ah, ah
  F000:118E  d1f8           sar ax, 1
  F000:1190  d1f8           sar ax, 1
  F000:1192  50             push ax
  F000:1193  9ada28b8f2     lcall set_reg_91_ASD
  F000:1198  44             inc sp
  F000:1199  44             inc sp
  F000:119A  9ab631b8f2     lcall mark_something_new
loc_F000_119F:
  F000:119F  1f             pop ds
  F000:11A0  5d             pop bp
  F000:11A1  cb             retf 

; ---------------- msg_53_AFD   linear F11A2
; register 92
; called from F000:0356
msg_53_AFD:
  F000:11A2  55             push bp
  F000:11A3  8bec           mov bp, sp
  F000:11A5  1e             push ds
  F000:11A6  b84000         mov ax, 0x40
  F000:11A9  8ed8           mov ds, ax
  F000:11AB  c45e06         les bx, ptr [bp + 6]
  F000:11AE  268a4701       mov al, byte ptr es:[bx + 1]
  F000:11B2  2ae4           sub ah, ah
  F000:11B4  93             xchg bx, ax
  F000:11B5  83fb04         cmp bx, 4
  F000:11B8  772d           ja loc_F000_11E7
  F000:11BA  d1e3           shl bx, 1
  F000:11BC  2effa7c111     jmp word ptr cs:[bx + 0x11c1]
  ; jump table, 5 entries
  F000:11C1  .dw loc_F000_11E7   ; 0
  F000:11C3  .dw loc_F000_11E7   ; 1
  F000:11C5  .dw loc_F000_11CD   ; 2
  F000:11C7  .dw loc_F000_11E7   ; 3
  F000:11C9  .dw loc_F000_11CD   ; 4
  F11CB  .data eb 1a                                            ..
loc_F000_11CD:
  F000:11CD  c45e06         les bx, ptr [bp + 6]
  F000:11D0  268a4701       mov al, byte ptr es:[bx + 1]
  F000:11D4  2ae4           sub ah, ah
  F000:11D6  d1f8           sar ax, 1
  F000:11D8  d1f8           sar ax, 1
  F000:11DA  50             push ax
  F000:11DB  9af928b8f2     lcall set_reg_92_AFD
  F000:11E0  44             inc sp
  F000:11E1  44             inc sp
  F000:11E2  9ab631b8f2     lcall mark_something_new
loc_F000_11E7:
  F000:11E7  1f             pop ds
  F000:11E8  5d             pop bp
  F000:11E9  cb             retf 

; ---------------- msg_41_AGC   linear F11EA
; register 93
; called from F000:028A
msg_41_AGC:
  F000:11EA  55             push bp
  F000:11EB  8bec           mov bp, sp
  F000:11ED  1e             push ds
  F000:11EE  b84000         mov ax, 0x40
  F000:11F1  8ed8           mov ds, ax
  F000:11F3  c45e06         les bx, ptr [bp + 6]
  F000:11F6  268a4701       mov al, byte ptr es:[bx + 1]
  F000:11FA  2ae4           sub ah, ah
  F000:11FC  93             xchg bx, ax
  F000:11FD  83fb04         cmp bx, 4
  F000:1200  772d           ja loc_F000_122F
  F000:1202  d1e3           shl bx, 1
  F000:1204  2effa70912     jmp word ptr cs:[bx + 0x1209]
  ; jump table, 5 entries
  F000:1209  .dw loc_F000_122F   ; 0
  F000:120B  .dw loc_F000_122F   ; 1
  F000:120D  .dw loc_F000_1215   ; 2
  F000:120F  .dw loc_F000_122F   ; 3
  F000:1211  .dw loc_F000_1215   ; 4
  F1213  .data eb 1a                                            ..
loc_F000_1215:
  F000:1215  c45e06         les bx, ptr [bp + 6]
  F000:1218  268a4701       mov al, byte ptr es:[bx + 1]
  F000:121C  2ae4           sub ah, ah
  F000:121E  d1f8           sar ax, 1
  F000:1220  d1f8           sar ax, 1
  F000:1222  50             push ax
  F000:1223  9a1829b8f2     lcall set_reg_93_AGC
  F000:1228  44             inc sp
  F000:1229  44             inc sp
  F000:122A  9ab631b8f2     lcall mark_something_new
loc_F000_122F:
  F000:122F  1f             pop ds
  F000:1230  5d             pop bp
  F000:1231  cb             retf 

; ---------------- msg_5E_PHOTO_AUTO   linear F1232
; register 94
; called from F000:03A8
msg_5E_PHOTO_AUTO:
  F000:1232  55             push bp
  F000:1233  8bec           mov bp, sp
  F000:1235  1e             push ds
  F000:1236  b84000         mov ax, 0x40
  F000:1239  8ed8           mov ds, ax
  F000:123B  c45e06         les bx, ptr [bp + 6]
  F000:123E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1242  2ae4           sub ah, ah
  F000:1244  93             xchg bx, ax
  F000:1245  83fb04         cmp bx, 4
  F000:1248  772d           ja loc_F000_1277
  F000:124A  d1e3           shl bx, 1
  F000:124C  2effa75112     jmp word ptr cs:[bx + 0x1251]
  ; jump table, 5 entries
  F000:1251  .dw loc_F000_1277   ; 0
  F000:1253  .dw loc_F000_1277   ; 1
  F000:1255  .dw loc_F000_125D   ; 2
  F000:1257  .dw loc_F000_1277   ; 3
  F000:1259  .dw loc_F000_125D   ; 4
  F125B  .data eb 1a                                            ..
loc_F000_125D:
  F000:125D  c45e06         les bx, ptr [bp + 6]
  F000:1260  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1264  2ae4           sub ah, ah
  F000:1266  d1f8           sar ax, 1
  F000:1268  d1f8           sar ax, 1
  F000:126A  50             push ax
  F000:126B  9a3729b8f2     lcall set_reg_94_PHOTO_AUTO
  F000:1270  44             inc sp
  F000:1271  44             inc sp
  F000:1272  9ab631b8f2     lcall mark_something_new
loc_F000_1277:
  F000:1277  1f             pop ds
  F000:1278  5d             pop bp
  F000:1279  cb             retf 

; ---------------- msg_5F_ACCV_AUTO   linear F127A
; register 95
; called from F000:03B4
msg_5F_ACCV_AUTO:
  F000:127A  55             push bp
  F000:127B  8bec           mov bp, sp
  F000:127D  1e             push ds
  F000:127E  b84000         mov ax, 0x40
  F000:1281  8ed8           mov ds, ax
  F000:1283  c45e06         les bx, ptr [bp + 6]
  F000:1286  268a4701       mov al, byte ptr es:[bx + 1]
  F000:128A  2ae4           sub ah, ah
  F000:128C  93             xchg bx, ax
  F000:128D  83fb04         cmp bx, 4
  F000:1290  772d           ja loc_F000_12BF
  F000:1292  d1e3           shl bx, 1
  F000:1294  2effa79912     jmp word ptr cs:[bx + 0x1299]
  ; jump table, 5 entries
  F000:1299  .dw loc_F000_12BF   ; 0
  F000:129B  .dw loc_F000_12BF   ; 1
  F000:129D  .dw loc_F000_12A5   ; 2
  F000:129F  .dw loc_F000_12BF   ; 3
  F000:12A1  .dw loc_F000_12A5   ; 4
  F12A3  .data eb 1a                                            ..
loc_F000_12A5:
  F000:12A5  c45e06         les bx, ptr [bp + 6]
  F000:12A8  268a4701       mov al, byte ptr es:[bx + 1]
  F000:12AC  2ae4           sub ah, ah
  F000:12AE  d1f8           sar ax, 1
  F000:12B0  d1f8           sar ax, 1
  F000:12B2  50             push ax
  F000:12B3  9a5629b8f2     lcall set_reg_95_ACCV_AUTO
  F000:12B8  44             inc sp
  F000:12B9  44             inc sp
  F000:12BA  9ab631b8f2     lcall mark_something_new
loc_F000_12BF:
  F000:12BF  1f             pop ds
  F000:12C0  5d             pop bp
  F000:12C1  cb             retf 

; ---------------- msg_80_accv   linear F12C2
; register kV code, and the kV on the photo text (item 2)
; called from F000:05A4
msg_80_accv:
  F000:12C2  55             push bp
  F000:12C3  8bec           mov bp, sp
  F000:12C5  1e             push ds
  F000:12C6  b84000         mov ax, 0x40
  F000:12C9  8ed8           mov ds, ax
  F000:12CB  c45e06         les bx, ptr [bp + 6]
  F000:12CE  268a4701       mov al, byte ptr es:[bx + 1]
  F000:12D2  2ae4           sub ah, ah
  F000:12D4  50             push ax
  F000:12D5  9a6622b8f2     lcall set_reg_11_Accv
  F000:12DA  9ab631b8f2     lcall mark_something_new
  F000:12DF  2bc0           sub ax, ax
  F000:12E1  50             push ax
  F000:12E2  50             push ax
  F000:12E3  c45e06         les bx, ptr [bp + 6]
  F000:12E6  268a4701       mov al, byte ptr es:[bx + 1]
  F000:12EA  2ae4           sub ah, ah
  F000:12EC  50             push ax
  F000:12ED  b80200         mov ax, 2
  F000:12F0  50             push ax
  F000:12F1  9a0300cbf6     lcall photo_text
  F000:12F6  83c40a         add sp, 0xa
  F000:12F9  1f             pop ds
  F000:12FA  5d             pop bp
  F000:12FB  cb             retf 

; ---------------- msg_81_Fila   linear F12FC
; register 12
; called from F000:05B0
msg_81_Fila:
  F000:12FC  55             push bp
  F000:12FD  8bec           mov bp, sp
  F000:12FF  1e             push ds
  F000:1300  b84000         mov ax, 0x40
  F000:1303  8ed8           mov ds, ax
  F000:1305  c45e06         les bx, ptr [bp + 6]
  F000:1308  268a4701       mov al, byte ptr es:[bx + 1]
  F000:130C  2ae4           sub ah, ah
  F000:130E  50             push ax
  F000:130F  9a8522b8f2     lcall set_reg_12_Fila
  F000:1314  44             inc sp
  F000:1315  44             inc sp
  F000:1316  9ab631b8f2     lcall mark_something_new
  F000:131B  1f             pop ds
  F000:131C  5d             pop bp
  F000:131D  cb             retf 

; ---------------- msg_82_GunBiasC   linear F131E
; register 13
; called from F000:05BC
msg_82_GunBiasC:
  F000:131E  55             push bp
  F000:131F  8bec           mov bp, sp
  F000:1321  1e             push ds
  F000:1322  b84000         mov ax, 0x40
  F000:1325  8ed8           mov ds, ax
  F000:1327  c45e06         les bx, ptr [bp + 6]
  F000:132A  268a4701       mov al, byte ptr es:[bx + 1]
  F000:132E  2ae4           sub ah, ah
  F000:1330  50             push ax
  F000:1331  9acf22b8f2     lcall set_reg_13_GunBiasC
  F000:1336  44             inc sp
  F000:1337  44             inc sp
  F000:1338  9ab631b8f2     lcall mark_something_new
  F000:133D  1f             pop ds
  F000:133E  5d             pop bp
  F000:133F  cb             retf 

; ---------------- msg_83_GunBiasF   linear F1340
; register 14
; called from F000:05C8
msg_83_GunBiasF:
  F000:1340  55             push bp
  F000:1341  8bec           mov bp, sp
  F000:1343  1e             push ds
  F000:1344  b84000         mov ax, 0x40
  F000:1347  8ed8           mov ds, ax
  F000:1349  c45e06         les bx, ptr [bp + 6]
  F000:134C  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1350  2ae4           sub ah, ah
  F000:1352  50             push ax
  F000:1353  9afa22b8f2     lcall set_reg_14_GunBiasF
  F000:1358  44             inc sp
  F000:1359  44             inc sp
  F000:135A  9ab631b8f2     lcall mark_something_new
  F000:135F  1f             pop ds
  F000:1360  5d             pop bp
  F000:1361  cb             retf 

; ---------------- msg_84_GunAlinXT   linear F1362
; register 20
; called from F000:05D4
msg_84_GunAlinXT:
  F000:1362  55             push bp
  F000:1363  8bec           mov bp, sp
  F000:1365  1e             push ds
  F000:1366  b84000         mov ax, 0x40
  F000:1369  8ed8           mov ds, ax
  F000:136B  c45e06         les bx, ptr [bp + 6]
  F000:136E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1372  2ae4           sub ah, ah
  F000:1374  50             push ax
  F000:1375  9a6f23b8f2     lcall set_reg_20_GunAlinXT
  F000:137A  44             inc sp
  F000:137B  44             inc sp
  F000:137C  9ab631b8f2     lcall mark_something_new
  F000:1381  1f             pop ds
  F000:1382  5d             pop bp
  F000:1383  cb             retf 

; ---------------- msg_86_GunAlinYT   linear F1384
; register 21
; called from F000:05EC
msg_86_GunAlinYT:
  F000:1384  55             push bp
  F000:1385  8bec           mov bp, sp
  F000:1387  1e             push ds
  F000:1388  b84000         mov ax, 0x40
  F000:138B  8ed8           mov ds, ax
  F000:138D  c45e06         les bx, ptr [bp + 6]
  F000:1390  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1394  2ae4           sub ah, ah
  F000:1396  50             push ax
  F000:1397  9a9a23b8f2     lcall set_reg_21_GunAlinYT
  F000:139C  44             inc sp
  F000:139D  44             inc sp
  F000:139E  9ab631b8f2     lcall mark_something_new
  F000:13A3  1f             pop ds
  F000:13A4  5d             pop bp
  F000:13A5  cb             retf 

; ---------------- msg_85_GunAlinXS   linear F13A6
; register 22
; called from F000:05E0
msg_85_GunAlinXS:
  F000:13A6  55             push bp
  F000:13A7  8bec           mov bp, sp
  F000:13A9  1e             push ds
  F000:13AA  b84000         mov ax, 0x40
  F000:13AD  8ed8           mov ds, ax
  F000:13AF  c45e06         les bx, ptr [bp + 6]
  F000:13B2  268a4701       mov al, byte ptr es:[bx + 1]
  F000:13B6  2ae4           sub ah, ah
  F000:13B8  50             push ax
  F000:13B9  9ac523b8f2     lcall set_reg_22_GunAlinXS
  F000:13BE  44             inc sp
  F000:13BF  44             inc sp
  F000:13C0  9ab631b8f2     lcall mark_something_new
  F000:13C5  1f             pop ds
  F000:13C6  5d             pop bp
  F000:13C7  cb             retf 

; ---------------- msg_87_GunAlinYS   linear F13C8
; register 23
; called from F000:05F8
msg_87_GunAlinYS:
  F000:13C8  55             push bp
  F000:13C9  8bec           mov bp, sp
  F000:13CB  1e             push ds
  F000:13CC  b84000         mov ax, 0x40
  F000:13CF  8ed8           mov ds, ax
  F000:13D1  c45e06         les bx, ptr [bp + 6]
  F000:13D4  268a4701       mov al, byte ptr es:[bx + 1]
  F000:13D8  2ae4           sub ah, ah
  F000:13DA  50             push ax
  F000:13DB  9af023b8f2     lcall set_reg_23_GunAlinYS
  F000:13E0  44             inc sp
  F000:13E1  44             inc sp
  F000:13E2  9ab631b8f2     lcall mark_something_new
  F000:13E7  1f             pop ds
  F000:13E8  5d             pop bp
  F000:13E9  cb             retf 

; ---------------- msg_8D_mag   linear F13EA
; register magnification, port 170 code, and the photo text (item 3)
; called from F000:0640
msg_8D_mag:
  F000:13EA  55             push bp
  F000:13EB  8bec           mov bp, sp
  F000:13ED  1e             push ds
  F000:13EE  b84000         mov ax, 0x40
  F000:13F1  8ed8           mov ds, ax
  F000:13F3  c45e06         les bx, ptr [bp + 6]
  F000:13F6  268a4701       mov al, byte ptr es:[bx + 1]
  F000:13FA  2ae4           sub ah, ah
  F000:13FC  50             push ax
  F000:13FD  9a9425b8f2     lcall set_reg_50_Mag
  F000:1402  9ab631b8f2     lcall mark_something_new
  F000:1407  c45e06         les bx, ptr [bp + 6]
  F000:140A  26ff7701       push word ptr es:[bx + 1]
  F000:140E  9ab20dd9f5     lcall out_170_mag_code
  F000:1413  2bc0           sub ax, ax
  F000:1415  50             push ax
  F000:1416  50             push ax
  F000:1417  c45e06         les bx, ptr [bp + 6]
  F000:141A  268a4701       mov al, byte ptr es:[bx + 1]
  F000:141E  2ae4           sub ah, ah
  F000:1420  50             push ax
  F000:1421  b80300         mov ax, 3
  F000:1424  50             push ax
  F000:1425  9a0300cbf6     lcall photo_text
  F000:142A  83c40c         add sp, 0xc
  F000:142D  1f             pop ds
  F000:142E  5d             pop bp
  F000:142F  cb             retf 

; ---------------- msg_88_spot_size   linear F1430
; register condenser lens, and the spot size on the photo text (item 5)
; called from F000:0604
msg_88_spot_size:
  F000:1430  55             push bp
  F000:1431  8bec           mov bp, sp
  F000:1433  1e             push ds
  F000:1434  b84000         mov ax, 0x40
  F000:1437  8ed8           mov ds, ax
  F000:1439  c45e06         les bx, ptr [bp + 6]
  F000:143C  26ff7742       push word ptr es:[bx + 0x42]
  F000:1440  9a3a24b8f2     lcall set_reg_30_CL
  F000:1445  9ab631b8f2     lcall mark_something_new
  F000:144A  2bc0           sub ax, ax
  F000:144C  50             push ax
  F000:144D  50             push ax
  F000:144E  c45e06         les bx, ptr [bp + 6]
  F000:1451  26ff7742       push word ptr es:[bx + 0x42]
  F000:1455  b80500         mov ax, 5
  F000:1458  50             push ax
  F000:1459  9a0300cbf6     lcall photo_text
  F000:145E  83c40a         add sp, 0xa
  F000:1461  1f             pop ds
  F000:1462  5d             pop bp
  F000:1463  cb             retf 

; ---------------- msg_89_OLC   linear F1464
; registers 32, 33
; called from F000:0610
msg_89_OLC:
  F000:1464  55             push bp
  F000:1465  8bec           mov bp, sp
  F000:1467  1e             push ds
  F000:1468  b84000         mov ax, 0x40
  F000:146B  8ed8           mov ds, ax
  F000:146D  c45e06         les bx, ptr [bp + 6]
  F000:1470  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1474  2ae4           sub ah, ah
  F000:1476  0ac0           or al, al
  F000:1478  7406           je loc_F000_1480
  F000:147A  3c01           cmp al, 1
  F000:147C  7410           je loc_F000_148E
  F000:147E  eb1c           jmp loc_F000_149C
loc_F000_1480:
  F000:1480  c45e06         les bx, ptr [bp + 6]
  F000:1483  26ff7742       push word ptr es:[bx + 0x42]
  F000:1487  9a5924b8f2     lcall set_reg_32_OLC
  F000:148C  eb0c           jmp loc_F000_149A
loc_F000_148E:
  F000:148E  c45e06         les bx, ptr [bp + 6]
  F000:1491  26ff7742       push word ptr es:[bx + 0x42]
  F000:1495  9a7824b8f2     lcall set_reg_33_OLF
loc_F000_149A:
  F000:149A  44             inc sp
  F000:149B  44             inc sp
loc_F000_149C:
  F000:149C  9ab631b8f2     lcall mark_something_new
  F000:14A1  1f             pop ds
  F000:14A2  5d             pop bp
  F000:14A3  cb             retf 

; ---------------- msg_8A_StigX   linear F14A4
; register 40
; called from F000:061C
msg_8A_StigX:
  F000:14A4  55             push bp
  F000:14A5  8bec           mov bp, sp
  F000:14A7  1e             push ds
  F000:14A8  b84000         mov ax, 0x40
  F000:14AB  8ed8           mov ds, ax
  F000:14AD  c45e06         les bx, ptr [bp + 6]
  F000:14B0  26ff7742       push word ptr es:[bx + 0x42]
  F000:14B4  9a5625b8f2     lcall set_reg_40_StigX
  F000:14B9  44             inc sp
  F000:14BA  44             inc sp
  F000:14BB  9ab631b8f2     lcall mark_something_new
  F000:14C0  1f             pop ds
  F000:14C1  5d             pop bp
  F000:14C2  cb             retf 

; ---------------- msg_8B_StigY   linear F14C3
; register 41
; called from F000:0628
msg_8B_StigY:
  F000:14C3  55             push bp
  F000:14C4  8bec           mov bp, sp
  F000:14C6  1e             push ds
  F000:14C7  b84000         mov ax, 0x40
  F000:14CA  8ed8           mov ds, ax
  F000:14CC  c45e06         les bx, ptr [bp + 6]
  F000:14CF  26ff7742       push word ptr es:[bx + 0x42]
  F000:14D3  9a7525b8f2     lcall set_reg_41_StigY
  F000:14D8  44             inc sp
  F000:14D9  44             inc sp
  F000:14DA  9ab631b8f2     lcall mark_something_new
  F000:14DF  1f             pop ds
  F000:14E0  5d             pop bp
  F000:14E1  cb             retf 

; ---------------- msg_8C_DFCLevel   linear F14E2
; register 35
; called from F000:0634
msg_8C_DFCLevel:
  F000:14E2  55             push bp
  F000:14E3  8bec           mov bp, sp
  F000:14E5  1e             push ds
  F000:14E6  b84000         mov ax, 0x40
  F000:14E9  8ed8           mov ds, ax
  F000:14EB  c45e06         les bx, ptr [bp + 6]
  F000:14EE  268a4701       mov al, byte ptr es:[bx + 1]
  F000:14F2  2ae4           sub ah, ah
  F000:14F4  50             push ax
  F000:14F5  9ab624b8f2     lcall set_reg_35_DFCLevel
  F000:14FA  44             inc sp
  F000:14FB  44             inc sp
  F000:14FC  9ab631b8f2     lcall mark_something_new
  F000:1501  1f             pop ds
  F000:1502  5d             pop bp
  F000:1503  cb             retf 

; ---------------- msg_95_Cont   linear F1504
; register 80
; called from F000:068D
msg_95_Cont:
  F000:1504  55             push bp
  F000:1505  8bec           mov bp, sp
  F000:1507  1e             push ds
  F000:1508  b84000         mov ax, 0x40
  F000:150B  8ed8           mov ds, ax
  F000:150D  c45e06         les bx, ptr [bp + 6]
  F000:1510  26ff7742       push word ptr es:[bx + 0x42]
  F000:1514  9a9327b8f2     lcall set_reg_80_Cont
  F000:1519  44             inc sp
  F000:151A  44             inc sp
  F000:151B  9ab631b8f2     lcall mark_something_new
  F000:1520  1f             pop ds
  F000:1521  5d             pop bp
  F000:1522  cb             retf 

; ---------------- msg_96_Brt   linear F1523
; register 81
; called from F000:0698
msg_96_Brt:
  F000:1523  55             push bp
  F000:1524  8bec           mov bp, sp
  F000:1526  1e             push ds
  F000:1527  b84000         mov ax, 0x40
  F000:152A  8ed8           mov ds, ax
  F000:152C  c45e06         les bx, ptr [bp + 6]
  F000:152F  26ff7742       push word ptr es:[bx + 0x42]
  F000:1533  9ab227b8f2     lcall set_reg_81_Brt
  F000:1538  44             inc sp
  F000:1539  44             inc sp
  F000:153A  9ab631b8f2     lcall mark_something_new
  F000:153F  1f             pop ds
  F000:1540  5d             pop bp
  F000:1541  cb             retf 

; ---------------- msg_97_ShadowLevel   linear F1542
; register 84
; called from F000:06A3
msg_97_ShadowLevel:
  F000:1542  55             push bp
  F000:1543  8bec           mov bp, sp
  F000:1545  1e             push ds
  F000:1546  b84000         mov ax, 0x40
  F000:1549  8ed8           mov ds, ax
  F000:154B  c45e06         les bx, ptr [bp + 6]
  F000:154E  26ff7742       push word ptr es:[bx + 0x42]
  F000:1552  9a1b28b8f2     lcall set_reg_84_ShadowLevel
  F000:1557  44             inc sp
  F000:1558  44             inc sp
  F000:1559  9ab631b8f2     lcall mark_something_new
  F000:155E  1f             pop ds
  F000:155F  5d             pop bp
  F000:1560  cb             retf 

; ---------------- msg_98_Suppress   linear F1561
; register 86
; called from F000:06AE
msg_98_Suppress:
  F000:1561  55             push bp
  F000:1562  8bec           mov bp, sp
  F000:1564  1e             push ds
  F000:1565  b84000         mov ax, 0x40
  F000:1568  8ed8           mov ds, ax
  F000:156A  c45e06         les bx, ptr [bp + 6]
  F000:156D  26ff7742       push word ptr es:[bx + 0x42]
  F000:1571  9a7128b8f2     lcall set_reg_86_Suppress
  F000:1576  44             inc sp
  F000:1577  44             inc sp
  F000:1578  9ab631b8f2     lcall mark_something_new
  F000:157D  1f             pop ds
  F000:157E  5d             pop bp
  F000:157F  cb             retf 

; ---------------- msg_94_Scan_rotation   linear F1580
; register 52
; called from F000:0682
msg_94_Scan_rotation:
  F000:1580  55             push bp
  F000:1581  8bec           mov bp, sp
  F000:1583  1e             push ds
  F000:1584  b84000         mov ax, 0x40
  F000:1587  8ed8           mov ds, ax
  F000:1589  c45e06         les bx, ptr [bp + 6]
  F000:158C  26ff7748       push word ptr es:[bx + 0x48]
  F000:1590  9ad225b8f2     lcall set_reg_52_Scan_rotation
  F000:1595  44             inc sp
  F000:1596  44             inc sp
  F000:1597  9ab631b8f2     lcall mark_something_new
  F000:159C  1f             pop ds
  F000:159D  5d             pop bp
  F000:159E  cb             retf 

; ---------------- msg_70_PRD_PHOTO   linear F159F
; register C0
; called from F000:046E
msg_70_PRD_PHOTO:
  F000:159F  55             push bp
  F000:15A0  8bec           mov bp, sp
  F000:15A2  1e             push ds
  F000:15A3  b84000         mov ax, 0x40
  F000:15A6  8ed8           mov ds, ax
  F000:15A8  c45e06         les bx, ptr [bp + 6]
  F000:15AB  268a4701       mov al, byte ptr es:[bx + 1]
  F000:15AF  2ae4           sub ah, ah
  F000:15B1  93             xchg bx, ax
  F000:15B2  83fb04         cmp bx, 4
  F000:15B5  772d           ja loc_F000_15E4
  F000:15B7  d1e3           shl bx, 1
  F000:15B9  2effa7be15     jmp word ptr cs:[bx + 0x15be]
  ; jump table, 5 entries
  F000:15BE  .dw loc_F000_15E4   ; 0
  F000:15C0  .dw loc_F000_15E4   ; 1
  F000:15C2  .dw loc_F000_15CA   ; 2
  F000:15C4  .dw loc_F000_15E4   ; 3
  F000:15C6  .dw loc_F000_15CA   ; 4
  F15C8  .data eb 1a                                            ..
loc_F000_15CA:
  F000:15CA  c45e06         les bx, ptr [bp + 6]
  F000:15CD  268a4701       mov al, byte ptr es:[bx + 1]
  F000:15D1  2ae4           sub ah, ah
  F000:15D3  d1f8           sar ax, 1
  F000:15D5  d1f8           sar ax, 1
  F000:15D7  50             push ax
  F000:15D8  9a9b2cb8f2     lcall set_reg_C0_PRD_PHOTO
  F000:15DD  44             inc sp
  F000:15DE  44             inc sp
  F000:15DF  9ab631b8f2     lcall mark_something_new
loc_F000_15E4:
  F000:15E4  1f             pop ds
  F000:15E5  5d             pop bp
  F000:15E6  cb             retf 

; ---------------- msg_7100_lv   linear F15E7
; LV mode: byte 3 = 2 shows the last pressure, 4 sets the LV register from word 4 / 4
; called from F000:04BE
msg_7100_lv:
  F000:15E7  55             push bp
  F000:15E8  8bec           mov bp, sp
  F000:15EA  1e             push ds
  F000:15EB  b84000         mov ax, 0x40
  F000:15EE  8ed8           mov ds, ax
  F000:15F0  c45e06         les bx, ptr [bp + 6]
  F000:15F3  268a4703       mov al, byte ptr es:[bx + 3]
  F000:15F7  2ae4           sub ah, ah
  F000:15F9  3c02           cmp al, 2
  F000:15FB  7406           je loc_F000_1603
  F000:15FD  3c04           cmp al, 4
  F000:15FF  7418           je loc_F000_1619
  F000:1601  eb2e           jmp loc_F000_1631
loc_F000_1603:
  F000:1603  2bc0           sub ax, ax
  F000:1605  50             push ax
  F000:1606  50             push ax
  F000:1607  9a2d20b8f2     lcall get_shown_pressure
  F000:160C  50             push ax
  F000:160D  b80a00         mov ax, 0xa
  F000:1610  50             push ax
  F000:1611  9a0300cbf6     lcall photo_text
  F000:1616  83c408         add sp, 8
loc_F000_1619:
  F000:1619  c45e06         les bx, ptr [bp + 6]
  F000:161C  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1620  d1e8           shr ax, 1
  F000:1622  d1e8           shr ax, 1
  F000:1624  50             push ax
  F000:1625  9a9f1fb8f2     lcall set_reg_04_PressureAdjMode
  F000:162A  44             inc sp
  F000:162B  44             inc sp
  F000:162C  9ab631b8f2     lcall mark_something_new
loc_F000_1631:
  F000:1631  1f             pop ds
  F000:1632  5d             pop bp
  F000:1633  cb             retf 

; ---------------- msg_7102_Orifice   linear F1634
; register 05
; called from F000:04D6
msg_7102_Orifice:
  F000:1634  55             push bp
  F000:1635  8bec           mov bp, sp
  F000:1637  1e             push ds
  F000:1638  b84000         mov ax, 0x40
  F000:163B  8ed8           mov ds, ax
  F000:163D  c45e06         les bx, ptr [bp + 6]
  F000:1640  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1644  2ae4           sub ah, ah
  F000:1646  3c02           cmp al, 2
  F000:1648  7404           je loc_F000_164E
  F000:164A  3c04           cmp al, 4
  F000:164C  7518           jne loc_F000_1666
loc_F000_164E:
  F000:164E  c45e06         les bx, ptr [bp + 6]
  F000:1651  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1655  d1e8           shr ax, 1
  F000:1657  d1e8           shr ax, 1
  F000:1659  50             push ax
  F000:165A  9abe1fb8f2     lcall set_reg_05_Orifice
  F000:165F  44             inc sp
  F000:1660  44             inc sp
  F000:1661  9ab631b8f2     lcall mark_something_new
loc_F000_1666:
  F000:1666  1f             pop ds
  F000:1667  5d             pop bp
  F000:1668  cb             retf 

; ---------------- msg_7186_ValvePosition   linear F1669
; register 09
; called from F000:04EE
msg_7186_ValvePosition:
  F000:1669  55             push bp
  F000:166A  8bec           mov bp, sp
  F000:166C  1e             push ds
  F000:166D  b84000         mov ax, 0x40
  F000:1670  8ed8           mov ds, ax
  F000:1672  c45e06         les bx, ptr [bp + 6]
  F000:1675  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1679  2ae4           sub ah, ah
  F000:167B  50             push ax
  F000:167C  9a5b20b8f2     lcall set_reg_09_ValvePosition
  F000:1681  44             inc sp
  F000:1682  44             inc sp
  F000:1683  9ab631b8f2     lcall mark_something_new
  F000:1688  1f             pop ds
  F000:1689  5d             pop bp
  F000:168A  cb             retf 

; ---------------- msg_7107_lv_pressure   linear F168B
; register LV pressure, and the pressure on the photo text (item 10)
; called from F000:04FA
msg_7107_lv_pressure:
  F000:168B  55             push bp
  F000:168C  8bec           mov bp, sp
  F000:168E  1e             push ds
  F000:168F  b84000         mov ax, 0x40
  F000:1692  8ed8           mov ds, ax
  F000:1694  c45e06         les bx, ptr [bp + 6]
  F000:1697  26ff7742       push word ptr es:[bx + 0x42]
  F000:169B  9afc1fb8f2     lcall set_reg_07_ManualPressure
  F000:16A0  9ab631b8f2     lcall mark_something_new
  F000:16A5  2bc0           sub ax, ax
  F000:16A7  50             push ax
  F000:16A8  50             push ax
  F000:16A9  c45e06         les bx, ptr [bp + 6]
  F000:16AC  26ff7742       push word ptr es:[bx + 0x42]
  F000:16B0  b80a00         mov ax, 0xa
  F000:16B3  50             push ax
  F000:16B4  9a0300cbf6     lcall photo_text
  F000:16B9  83c40a         add sp, 0xa
  F000:16BC  1f             pop ds
  F000:16BD  5d             pop bp
  F000:16BE  cb             retf 

; ---------------- msg_7185_AutoPressure   linear F16BF
; register 0B
; called from F000:04E2
msg_7185_AutoPressure:
  F000:16BF  55             push bp
  F000:16C0  8bec           mov bp, sp
  F000:16C2  1e             push ds
  F000:16C3  b84000         mov ax, 0x40
  F000:16C6  8ed8           mov ds, ax
  F000:16C8  c45e06         les bx, ptr [bp + 6]
  F000:16CB  26ff7742       push word ptr es:[bx + 0x42]
  F000:16CF  9a9920b8f2     lcall set_reg_0B_AutoPressure
  F000:16D4  44             inc sp
  F000:16D5  44             inc sp
  F000:16D6  9ab631b8f2     lcall mark_something_new
  F000:16DB  1f             pop ds
  F000:16DC  5d             pop bp
  F000:16DD  cb             retf 

; ---------------- msg_7108_ArrivalPressure   linear F16DE
; register 06
; called from F000:0506
msg_7108_ArrivalPressure:
  F000:16DE  55             push bp
  F000:16DF  8bec           mov bp, sp
  F000:16E1  1e             push ds
  F000:16E2  b84000         mov ax, 0x40
  F000:16E5  8ed8           mov ds, ax
  F000:16E7  c45e06         les bx, ptr [bp + 6]
  F000:16EA  26ff7742       push word ptr es:[bx + 0x42]
  F000:16EE  9add1fb8f2     lcall set_reg_06_ArrivalPressure
  F000:16F3  44             inc sp
  F000:16F4  44             inc sp
  F000:16F5  9ab631b8f2     lcall mark_something_new
  F000:16FA  1f             pop ds
  F000:16FB  5d             pop bp
  F000:16FC  cb             retf 

; ---------------- msg_7109_ValveLockStatus   linear F16FD
; register 08
; called from F000:0512
msg_7109_ValveLockStatus:
  F000:16FD  55             push bp
  F000:16FE  8bec           mov bp, sp
  F000:1700  1e             push ds
  F000:1701  b84000         mov ax, 0x40
  F000:1704  8ed8           mov ds, ax
  F000:1706  c45e06         les bx, ptr [bp + 6]
  F000:1709  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:170D  250f00         and ax, 0xf
  F000:1710  50             push ax
  F000:1711  9a3c20b8f2     lcall set_reg_08_ValveLockStatus
  F000:1716  44             inc sp
  F000:1717  44             inc sp
  F000:1718  9ab631b8f2     lcall mark_something_new
  F000:171D  1f             pop ds
  F000:171E  5d             pop bp
  F000:171F  cb             retf 

; ---------------- msg_710A_SearchError   linear F1720
; register 0C
; called from F000:0519
msg_710A_SearchError:
  F000:1720  55             push bp
  F000:1721  8bec           mov bp, sp
  F000:1723  1e             push ds
  F000:1724  b84000         mov ax, 0x40
  F000:1727  8ed8           mov ds, ax
  F000:1729  9ac720b8f2     lcall set_reg_0C_SearchError
  F000:172E  9ab631b8f2     lcall mark_something_new
  F000:1733  1f             pop ds
  F000:1734  5d             pop bp
  F000:1735  cb             retf 

; ---------------- msg_710B_ValveErr   linear F1736
; register 48
; called from F000:0525
msg_710B_ValveErr:
  F000:1736  55             push bp
  F000:1737  8bec           mov bp, sp
  F000:1739  1e             push ds
  F000:173A  b84000         mov ax, 0x40
  F000:173D  8ed8           mov ds, ax
  F000:173F  c45e06         les bx, ptr [bp + 6]
  F000:1742  26ff7742       push word ptr es:[bx + 0x42]
  F000:1746  9ae620b8f2     lcall set_reg_48_ValveErr
  F000:174B  44             inc sp
  F000:174C  44             inc sp
  F000:174D  9ab631b8f2     lcall mark_something_new
  F000:1752  1f             pop ds
  F000:1753  5d             pop bp
  F000:1754  cb             retf 

; ---------------- msg_7142_LvValveAdjMode   linear F1755
; register 49
; called from F000:0531
msg_7142_LvValveAdjMode:
  F000:1755  55             push bp
  F000:1756  8bec           mov bp, sp
  F000:1758  1e             push ds
  F000:1759  b84000         mov ax, 0x40
  F000:175C  8ed8           mov ds, ax
  F000:175E  c45e06         les bx, ptr [bp + 6]
  F000:1761  268a4702       mov al, byte ptr es:[bx + 2]
  F000:1765  2ae4           sub ah, ah
  F000:1767  3c02           cmp al, 2
  F000:1769  7404           je loc_F000_176F
  F000:176B  3c04           cmp al, 4
  F000:176D  751a           jne loc_F000_1789
loc_F000_176F:
  F000:176F  c45e06         les bx, ptr [bp + 6]
  F000:1772  268a4702       mov al, byte ptr es:[bx + 2]
  F000:1776  2ae4           sub ah, ah
  F000:1778  d1e8           shr ax, 1
  F000:177A  d1e8           shr ax, 1
  F000:177C  50             push ax
  F000:177D  9a0521b8f2     lcall set_reg_49_LvValveAdjMode
  F000:1782  44             inc sp
  F000:1783  44             inc sp
  F000:1784  9ab631b8f2     lcall mark_something_new
loc_F000_1789:
  F000:1789  1f             pop ds
  F000:178A  5d             pop bp
  F000:178B  cb             retf 

; ---------------- msg_7143_LvMonMode   linear F178C
; register 4A
; called from F000:053D
msg_7143_LvMonMode:
  F000:178C  55             push bp
  F000:178D  8bec           mov bp, sp
  F000:178F  1e             push ds
  F000:1790  b84000         mov ax, 0x40
  F000:1793  8ed8           mov ds, ax
  F000:1795  c45e06         les bx, ptr [bp + 6]
  F000:1798  268a4702       mov al, byte ptr es:[bx + 2]
  F000:179C  2ae4           sub ah, ah
  F000:179E  3c02           cmp al, 2
  F000:17A0  7404           je loc_F000_17A6
  F000:17A2  3c04           cmp al, 4
  F000:17A4  751a           jne loc_F000_17C0
loc_F000_17A6:
  F000:17A6  c45e06         les bx, ptr [bp + 6]
  F000:17A9  268a4702       mov al, byte ptr es:[bx + 2]
  F000:17AD  2ae4           sub ah, ah
  F000:17AF  d1e8           shr ax, 1
  F000:17B1  d1e8           shr ax, 1
  F000:17B3  50             push ax
  F000:17B4  9a2421b8f2     lcall set_reg_4A_LvMonMode
  F000:17B9  44             inc sp
  F000:17BA  44             inc sp
  F000:17BB  9ab631b8f2     lcall mark_something_new
loc_F000_17C0:
  F000:17C0  1f             pop ds
  F000:17C1  5d             pop bp
  F000:17C2  cb             retf 

; ---------------- msg_71C1_lv_table   linear F17C3
; One entry of the needle table: number, gauge code, needle position
; called from F000:0549
msg_71C1_lv_table:
  F000:17C3  55             push bp
  F000:17C4  8bec           mov bp, sp
  F000:17C6  1e             push ds
  F000:17C7  b84000         mov ax, 0x40
  F000:17CA  8ed8           mov ds, ax
  F000:17CC  c45e06         les bx, ptr [bp + 6]
  F000:17CF  268a4704       mov al, byte ptr es:[bx + 4]
  F000:17D3  2ae4           sub ah, ah
  F000:17D5  50             push ax
  F000:17D6  c45e06         les bx, ptr [bp + 6]
  F000:17D9  268a4703       mov al, byte ptr es:[bx + 3]
  F000:17DD  2ae4           sub ah, ah
  F000:17DF  50             push ax
  F000:17E0  c45e06         les bx, ptr [bp + 6]
  F000:17E3  268a4702       mov al, byte ptr es:[bx + 2]
  F000:17E7  2ae4           sub ah, ah
  F000:17E9  50             push ax
  F000:17EA  9a8e31b8f2     lcall set_lv_table_entry
  F000:17EF  83c406         add sp, 6
  F000:17F2  1f             pop ds
  F000:17F3  5d             pop bp
  F000:17F4  cb             retf 

; ---------------- msg_71CF_LvTableEnd   linear F17F5
; register 4B
; called from F000:0550
msg_71CF_LvTableEnd:
  F000:17F5  55             push bp
  F000:17F6  8bec           mov bp, sp
  F000:17F8  1e             push ds
  F000:17F9  b84000         mov ax, 0x40
  F000:17FC  8ed8           mov ds, ax
  F000:17FE  9a4321b8f2     lcall set_reg_4B_LvTableEnd
  F000:1803  9ab631b8f2     lcall mark_something_new
  F000:1808  1f             pop ds
  F000:1809  5d             pop bp
  F000:180A  cb             retf 

; ---------------- msg_7101_SearchStatus   linear F180B
; register 0A
; called from F000:04CA
msg_7101_SearchStatus:
  F000:180B  55             push bp
  F000:180C  8bec           mov bp, sp
  F000:180E  1e             push ds
  F000:180F  b84000         mov ax, 0x40
  F000:1812  8ed8           mov ds, ax
  F000:1814  c45e06         les bx, ptr [bp + 6]
  F000:1817  268a4703       mov al, byte ptr es:[bx + 3]
  F000:181B  2ae4           sub ah, ah
  F000:181D  3c02           cmp al, 2
  F000:181F  7404           je loc_F000_1825
  F000:1821  3c04           cmp al, 4
  F000:1823  7518           jne loc_F000_183D
loc_F000_1825:
  F000:1825  c45e06         les bx, ptr [bp + 6]
  F000:1828  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:182C  d1e8           shr ax, 1
  F000:182E  d1e8           shr ax, 1
  F000:1830  50             push ax
  F000:1831  9a7a20b8f2     lcall set_reg_0A_SearchStatus
  F000:1836  44             inc sp
  F000:1837  44             inc sp
  F000:1838  9ab631b8f2     lcall mark_something_new
loc_F000_183D:
  F000:183D  1f             pop ds
  F000:183E  5d             pop bp
  F000:183F  cb             retf 

; ---------------- msg_EF_version   linear F1840
; version of a board into the version table
; called from F000:06B9
msg_EF_version:
  F000:1840  55             push bp
  F000:1841  8bec           mov bp, sp
  F000:1843  4c             dec sp
  F000:1844  4c             dec sp
  F000:1845  1e             push ds
  F000:1846  b84000         mov ax, 0x40
  F000:1849  8ed8           mov ds, ax
  F000:184B  c45e06         les bx, ptr [bp + 6]
  F000:184E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1852  2ae4           sub ah, ah
  F000:1854  93             xchg bx, ax
  F000:1855  83eb20         sub bx, 0x20
  F000:1858  83fb13         cmp bx, 0x13
  F000:185B  7603           jbe loc_F000_1860
  F000:185D  e95401         jmp loc_F000_19B4
loc_F000_1860:
  F000:1860  d1e3           shl bx, 1
  F000:1862  2effa76718     jmp word ptr cs:[bx + 0x1867]
  ; jump table, 20 entries
  F000:1867  .dw loc_F000_188F   ; 0
  F000:1869  .dw loc_F000_18AD   ; 1
  F000:186B  .dw loc_F000_18CB   ; 2
  F000:186D  .dw loc_F000_18E9   ; 3
  F000:186F  .dw loc_F000_1907   ; 4
  F000:1871  .dw loc_F000_1925   ; 5
  F000:1873  .dw loc_F000_19B4   ; 6
  F000:1875  .dw loc_F000_19B4   ; 7
  F000:1877  .dw loc_F000_19B4   ; 8
  F000:1879  .dw loc_F000_19B4   ; 9
  F000:187B  .dw loc_F000_19B4   ; 10
  F000:187D  .dw loc_F000_19B4   ; 11
  F000:187F  .dw loc_F000_19B4   ; 12
  F000:1881  .dw loc_F000_19B4   ; 13
  F000:1883  .dw loc_F000_19B4   ; 14
  F000:1885  .dw loc_F000_19B4   ; 15
  F000:1887  .dw loc_F000_1942   ; 16
  F000:1889  .dw loc_F000_195F   ; 17
  F000:188B  .dw loc_F000_197C   ; 18
  F000:188D  .dw loc_F000_1999   ; 19
loc_F000_188F:
  F000:188F  b80800         mov ax, 8
  F000:1892  50             push ax
  F000:1893  b80e00         mov ax, 0xe                            ; board_names, 'FIS     '
  F000:1896  1e             push ds
  F000:1897  50             push ax
  F000:1898  b83a13         mov ax, 0x133a                         ; version_table
  F000:189B  1e             push ds
  F000:189C  50             push ax
  F000:189D  9add04baf8     lcall memcpy
  F000:18A2  83c40a         add sp, 0xa
  F000:18A5  c746fe0000     mov word ptr [bp - 2], 0
  F000:18AA  e90701         jmp loc_F000_19B4
loc_F000_18AD:
  F000:18AD  b80800         mov ax, 8
  F000:18B0  50             push ax
  F000:18B1  b81700         mov ax, 0x17                           ; 'AUTO    '
  F000:18B4  1e             push ds
  F000:18B5  50             push ax
  F000:18B6  b85213         mov ax, 0x1352                         ; version_AUTO
  F000:18B9  1e             push ds
  F000:18BA  50             push ax
  F000:18BB  9add04baf8     lcall memcpy
  F000:18C0  83c40a         add sp, 0xa
  F000:18C3  c746fe0100     mov word ptr [bp - 2], 1
  F000:18C8  e9e900         jmp loc_F000_19B4
loc_F000_18CB:
  F000:18CB  b80800         mov ax, 8
  F000:18CE  50             push ax
  F000:18CF  b82000         mov ax, 0x20                           ; 'EOS     '
  F000:18D2  1e             push ds
  F000:18D3  50             push ax
  F000:18D4  b86a13         mov ax, 0x136a                         ; version_EOS
  F000:18D7  1e             push ds
  F000:18D8  50             push ax
  F000:18D9  9add04baf8     lcall memcpy
  F000:18DE  83c40a         add sp, 0xa
  F000:18E1  c746fe0200     mov word ptr [bp - 2], 2
  F000:18E6  e9cb00         jmp loc_F000_19B4
loc_F000_18E9:
  F000:18E9  b80800         mov ax, 8
  F000:18EC  50             push ax
  F000:18ED  b82900         mov ax, 0x29                           ; 'PANEL   '
  F000:18F0  1e             push ds
  F000:18F1  50             push ax
  F000:18F2  b88213         mov ax, 0x1382                         ; version_PANEL
  F000:18F5  1e             push ds
  F000:18F6  50             push ax
  F000:18F7  9add04baf8     lcall memcpy
  F000:18FC  83c40a         add sp, 0xa
  F000:18FF  c746fe0300     mov word ptr [bp - 2], 3
  F000:1904  e9ad00         jmp loc_F000_19B4
loc_F000_1907:
  F000:1907  b80800         mov ax, 8
  F000:190A  50             push ax
  F000:190B  b83200         mov ax, 0x32                           ; 'HT      '
  F000:190E  1e             push ds
  F000:190F  50             push ax
  F000:1910  b89a13         mov ax, 0x139a                         ; version_HT
  F000:1913  1e             push ds
  F000:1914  50             push ax
  F000:1915  9add04baf8     lcall memcpy
  F000:191A  83c40a         add sp, 0xa
  F000:191D  c746fe0400     mov word ptr [bp - 2], 4
  F000:1922  e98f00         jmp loc_F000_19B4
loc_F000_1925:
  F000:1925  b80800         mov ax, 8
  F000:1928  50             push ax
  F000:1929  b83b00         mov ax, 0x3b                           ; 'EVAC    '
  F000:192C  1e             push ds
  F000:192D  50             push ax
  F000:192E  b8b213         mov ax, 0x13b2                         ; version_EVAC
  F000:1931  1e             push ds
  F000:1932  50             push ax
  F000:1933  9add04baf8     lcall memcpy
  F000:1938  83c40a         add sp, 0xa
  F000:193B  c746fe0500     mov word ptr [bp - 2], 5
  F000:1940  eb72           jmp loc_F000_19B4
loc_F000_1942:
  F000:1942  b80800         mov ax, 8
  F000:1945  50             push ax
  F000:1946  b84400         mov ax, 0x44                           ; 'PRD     '
  F000:1949  1e             push ds
  F000:194A  50             push ax
  F000:194B  b8ca13         mov ax, 0x13ca                         ; version_PRD
  F000:194E  1e             push ds
  F000:194F  50             push ax
  F000:1950  9add04baf8     lcall memcpy
  F000:1955  83c40a         add sp, 0xa
  F000:1958  c746fe0600     mov word ptr [bp - 2], 6
  F000:195D  eb55           jmp loc_F000_19B4
loc_F000_195F:
  F000:195F  b80800         mov ax, 8
  F000:1962  50             push ax
  F000:1963  b84d00         mov ax, 0x4d                           ; 'LV      '
  F000:1966  1e             push ds
  F000:1967  50             push ax
  F000:1968  b8e213         mov ax, 0x13e2                         ; version_LV
  F000:196B  1e             push ds
  F000:196C  50             push ax
  F000:196D  9add04baf8     lcall memcpy
  F000:1972  83c40a         add sp, 0xa
  F000:1975  c746fe0700     mov word ptr [bp - 2], 7
  F000:197A  eb38           jmp loc_F000_19B4
loc_F000_197C:
  F000:197C  b80800         mov ax, 8
  F000:197F  50             push ax
  F000:1980  b85600         mov ax, 0x56                           ; 'OPTION  '
  F000:1983  1e             push ds
  F000:1984  50             push ax
  F000:1985  b8fa13         mov ax, 0x13fa                         ; version_OPTION
  F000:1988  1e             push ds
  F000:1989  50             push ax
  F000:198A  9add04baf8     lcall memcpy
  F000:198F  83c40a         add sp, 0xa
  F000:1992  c746fe0800     mov word ptr [bp - 2], 8
  F000:1997  eb1b           jmp loc_F000_19B4
loc_F000_1999:
  F000:1999  b80800         mov ax, 8
  F000:199C  50             push ax
  F000:199D  b85f00         mov ax, 0x5f                           ; 'LBG     '
  F000:19A0  1e             push ds
  F000:19A1  50             push ax
  F000:19A2  b81214         mov ax, 0x1412                         ; version_LBG
  F000:19A5  1e             push ds
  F000:19A6  50             push ax
  F000:19A7  9add04baf8     lcall memcpy
  F000:19AC  83c40a         add sp, 0xa
  F000:19AF  c746fe0900     mov word ptr [bp - 2], 9
loc_F000_19B4:
  F000:19B4  b81800         mov ax, 0x18
  F000:19B7  f766fe         mul word ptr [bp - 2]
  F000:19BA  93             xchg bx, ax
  F000:19BB  c687421356     mov byte ptr [bx + 0x1342], 0x56       ; version_number
  F000:19C0  b81800         mov ax, 0x18
  F000:19C3  f766fe         mul word ptr [bp - 2]
  F000:19C6  93             xchg bx, ax
  F000:19C7  c687431365     mov byte ptr [bx + 0x1343], 0x65
  F000:19CC  b81800         mov ax, 0x18
  F000:19CF  f766fe         mul word ptr [bp - 2]
  F000:19D2  93             xchg bx, ax
  F000:19D3  c687441372     mov byte ptr [bx + 0x1344], 0x72
  F000:19D8  c45e06         les bx, ptr [bp + 6]
  F000:19DB  268a4702       mov al, byte ptr es:[bx + 2]
  F000:19DF  0430           add al, 0x30
  F000:19E1  93             xchg bx, ax
  F000:19E2  b81800         mov ax, 0x18
  F000:19E5  f766fe         mul word ptr [bp - 2]
  F000:19E8  93             xchg bx, ax
  F000:19E9  88874513       mov byte ptr [bx + 0x1345], al
  F000:19ED  b81800         mov ax, 0x18
  F000:19F0  f766fe         mul word ptr [bp - 2]
  F000:19F3  93             xchg bx, ax
  F000:19F4  c68746132e     mov byte ptr [bx + 0x1346], 0x2e
  F000:19F9  c45e06         les bx, ptr [bp + 6]
  F000:19FC  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1A00  0430           add al, 0x30
  F000:1A02  93             xchg bx, ax
  F000:1A03  b81800         mov ax, 0x18
  F000:1A06  f766fe         mul word ptr [bp - 2]
  F000:1A09  93             xchg bx, ax
  F000:1A0A  88874713       mov byte ptr [bx + 0x1347], al
  F000:1A0E  c45e06         les bx, ptr [bp + 6]
  F000:1A11  268a4704       mov al, byte ptr es:[bx + 4]
  F000:1A15  0430           add al, 0x30
  F000:1A17  93             xchg bx, ax
  F000:1A18  b81800         mov ax, 0x18
  F000:1A1B  f766fe         mul word ptr [bp - 2]
  F000:1A1E  93             xchg bx, ax
  F000:1A1F  88874813       mov byte ptr [bx + 0x1348], al
  F000:1A23  b81800         mov ax, 0x18
  F000:1A26  f766fe         mul word ptr [bp - 2]
  F000:1A29  93             xchg bx, ax
  F000:1A2A  c687491320     mov byte ptr [bx + 0x1349], 0x20
  F000:1A2F  c45e06         les bx, ptr [bp + 6]
  F000:1A32  268a4705       mov al, byte ptr es:[bx + 5]
  F000:1A36  2ae4           sub ah, ah
  F000:1A38  b104           mov cl, 4
  F000:1A3A  d3f8           sar ax, cl
  F000:1A3C  0430           add al, 0x30
  F000:1A3E  93             xchg bx, ax
  F000:1A3F  b81800         mov ax, 0x18
  F000:1A42  f766fe         mul word ptr [bp - 2]
  F000:1A45  93             xchg bx, ax
  F000:1A46  88874a13       mov byte ptr [bx + 0x134a], al         ; version_date
  F000:1A4A  c45e06         les bx, ptr [bp + 6]
  F000:1A4D  268a4705       mov al, byte ptr es:[bx + 5]
  F000:1A51  240f           and al, 0xf
  F000:1A53  0430           add al, 0x30
  F000:1A55  93             xchg bx, ax
  F000:1A56  b81800         mov ax, 0x18
  F000:1A59  f766fe         mul word ptr [bp - 2]
  F000:1A5C  93             xchg bx, ax
  F000:1A5D  88874b13       mov byte ptr [bx + 0x134b], al
  F000:1A61  b81800         mov ax, 0x18
  F000:1A64  f766fe         mul word ptr [bp - 2]
  F000:1A67  93             xchg bx, ax
  F000:1A68  c6874c132f     mov byte ptr [bx + 0x134c], 0x2f
  F000:1A6D  c45e06         les bx, ptr [bp + 6]
  F000:1A70  268a4706       mov al, byte ptr es:[bx + 6]
  F000:1A74  2ae4           sub ah, ah
  F000:1A76  b104           mov cl, 4
  F000:1A78  d3f8           sar ax, cl
  F000:1A7A  0430           add al, 0x30
  F000:1A7C  93             xchg bx, ax
  F000:1A7D  b81800         mov ax, 0x18
  F000:1A80  f766fe         mul word ptr [bp - 2]
  F000:1A83  93             xchg bx, ax
  F000:1A84  88874d13       mov byte ptr [bx + 0x134d], al
  F000:1A88  c45e06         les bx, ptr [bp + 6]
  F000:1A8B  268a4706       mov al, byte ptr es:[bx + 6]
  F000:1A8F  240f           and al, 0xf
  F000:1A91  0430           add al, 0x30
  F000:1A93  93             xchg bx, ax
  F000:1A94  b81800         mov ax, 0x18
  F000:1A97  f766fe         mul word ptr [bp - 2]
  F000:1A9A  93             xchg bx, ax
  F000:1A9B  88874e13       mov byte ptr [bx + 0x134e], al
  F000:1A9F  b81800         mov ax, 0x18
  F000:1AA2  f766fe         mul word ptr [bp - 2]
  F000:1AA5  93             xchg bx, ax
  F000:1AA6  c6874f132f     mov byte ptr [bx + 0x134f], 0x2f
  F000:1AAB  c45e06         les bx, ptr [bp + 6]
  F000:1AAE  268a4707       mov al, byte ptr es:[bx + 7]
  F000:1AB2  2ae4           sub ah, ah
  F000:1AB4  b104           mov cl, 4
  F000:1AB6  d3f8           sar ax, cl
  F000:1AB8  0430           add al, 0x30
  F000:1ABA  93             xchg bx, ax
  F000:1ABB  b81800         mov ax, 0x18
  F000:1ABE  f766fe         mul word ptr [bp - 2]
  F000:1AC1  93             xchg bx, ax
  F000:1AC2  88875013       mov byte ptr [bx + 0x1350], al
  F000:1AC6  c45e06         les bx, ptr [bp + 6]
  F000:1AC9  268a4707       mov al, byte ptr es:[bx + 7]
  F000:1ACD  240f           and al, 0xf
  F000:1ACF  0430           add al, 0x30
  F000:1AD1  93             xchg bx, ax
  F000:1AD2  b81800         mov ax, 0x18
  F000:1AD5  f766fe         mul word ptr [bp - 2]
  F000:1AD8  93             xchg bx, ax
  F000:1AD9  88875113       mov byte ptr [bx + 0x1351], al
  F000:1ADD  1f             pop ds
  F000:1ADE  8be5           mov sp, bp
  F000:1AE0  5d             pop bp
  F000:1AE1  cb             retf 

; ---------------- msg_72_scan   linear F1AE2
; registers D3 to D8, DA to DD
; called from F000:055C
msg_72_scan:
  F000:1AE2  55             push bp
  F000:1AE3  8bec           mov bp, sp
  F000:1AE5  1e             push ds
  F000:1AE6  b84000         mov ax, 0x40
  F000:1AE9  8ed8           mov ds, ax
  F000:1AEB  57             push di
  F000:1AEC  c45e06         les bx, ptr [bp + 6]
  F000:1AEF  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1AF3  2ae4           sub ah, ah
  F000:1AF5  0e             push cs
  F000:1AF6  07             pop es
  F000:1AF7  bf0a1b         mov di, 0x1b0a
  F000:1AFA  b90a00         mov cx, 0xa
  F000:1AFD  f2ae           repne scasb al, byte ptr es:[di]
  F000:1AFF  7403           je loc_F000_1B04
  F000:1B01  e9c000         jmp loc_F000_1BC4
loc_F000_1B04:
  F000:1B04  2bf9           sub di, cx
  F000:1B06  2eff6512       jmp word ptr cs:[di + 0x12]
  F000:1B0A  .db 00 01 02 03 04 FF 90 91 92 93   ; searched values
  ; jump table, 10 entries
  F000:1B14  .dw loc_F000_1B28   ; 0, value 0
  F000:1B16  .dw loc_F000_1B3C   ; 1, value 1
  F000:1B18  .dw loc_F000_1B4E   ; 2, value 2
  F000:1B1A  .dw loc_F000_1B61   ; 3, value 3
  F000:1B1C  .dw loc_F000_1B73   ; 4, value 4
  F000:1B1E  .dw loc_F000_1B81   ; 5, value FF
  F000:1B20  .dw loc_F000_1B8C   ; 6, value 90
  F000:1B22  .dw loc_F000_1B9A   ; 7, value 91
  F000:1B24  .dw loc_F000_1BA8   ; 8, value 92
  F000:1B26  .dw loc_F000_1BB6   ; 9, value 93
loc_F000_1B28:
  F000:1B28  c45e06         les bx, ptr [bp + 6]
  F000:1B2B  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1B2F  d1e8           shr ax, 1
  F000:1B31  d1e8           shr ax, 1
  F000:1B33  50             push ax
  F000:1B34  9a352eb8f2     lcall set_reg_D4_BcxMode
  F000:1B39  e98600         jmp loc_F000_1BC2
loc_F000_1B3C:
  F000:1B3C  c45e06         les bx, ptr [bp + 6]
  F000:1B3F  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1B43  250f00         and ax, 0xf
  F000:1B46  50             push ax
  F000:1B47  9a512eb8f2     lcall set_reg_D5_BcxPosMode
  F000:1B4C  eb74           jmp loc_F000_1BC2
loc_F000_1B4E:
  F000:1B4E  c45e06         les bx, ptr [bp + 6]
  F000:1B51  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1B55  d1e8           shr ax, 1
  F000:1B57  d1e8           shr ax, 1
  F000:1B59  50             push ax
  F000:1B5A  9a6d2eb8f2     lcall set_reg_D6_BcxCh
  F000:1B5F  eb61           jmp loc_F000_1BC2
loc_F000_1B61:
  F000:1B61  c45e06         les bx, ptr [bp + 6]
  F000:1B64  268b4742       mov ax, word ptr es:[bx + 0x42]
  F000:1B68  250f00         and ax, 0xf
  F000:1B6B  50             push ax
  F000:1B6C  9a892eb8f2     lcall set_reg_D7_BcxSignal
  F000:1B71  eb4f           jmp loc_F000_1BC2
loc_F000_1B73:
  F000:1B73  c45e06         les bx, ptr [bp + 6]
  F000:1B76  26ff7742       push word ptr es:[bx + 0x42]
  F000:1B7A  9aa52eb8f2     lcall set_reg_D8_BcxTime
  F000:1B7F  eb41           jmp loc_F000_1BC2
loc_F000_1B81:
  F000:1B81  b80100         mov ax, 1
  F000:1B84  50             push ax
  F000:1B85  9ac12eb8f2     lcall set_reg_D3_BcxStatus
  F000:1B8A  eb36           jmp loc_F000_1BC2
loc_F000_1B8C:
  F000:1B8C  c45e06         les bx, ptr [bp + 6]
  F000:1B8F  26ff7742       push word ptr es:[bx + 0x42]
  F000:1B93  9af92eb8f2     lcall set_reg_DA_BcxHorGain
  F000:1B98  eb28           jmp loc_F000_1BC2
loc_F000_1B9A:
  F000:1B9A  c45e06         les bx, ptr [bp + 6]
  F000:1B9D  26ff7742       push word ptr es:[bx + 0x42]
  F000:1BA1  9a152fb8f2     lcall set_reg_DB_BcxVertGain
  F000:1BA6  eb1a           jmp loc_F000_1BC2
loc_F000_1BA8:
  F000:1BA8  c45e06         les bx, ptr [bp + 6]
  F000:1BAB  26ff7742       push word ptr es:[bx + 0x42]
  F000:1BAF  9a312fb8f2     lcall set_reg_DC_BcxHorOffset
  F000:1BB4  eb0c           jmp loc_F000_1BC2
loc_F000_1BB6:
  F000:1BB6  c45e06         les bx, ptr [bp + 6]
  F000:1BB9  26ff7742       push word ptr es:[bx + 0x42]
  F000:1BBD  9a4d2fb8f2     lcall set_reg_DD_BcxVertOffset
loc_F000_1BC2:
  F000:1BC2  44             inc sp
  F000:1BC3  44             inc sp
loc_F000_1BC4:
  F000:1BC4  9ab631b8f2     lcall mark_something_new
  F000:1BC9  5f             pop di
  F000:1BCA  1f             pop ds
  F000:1BCB  5d             pop bp
  F000:1BCC  cb             retf 

; ---------------- msg_59_BcxLsp   linear F1BCD
; register D2
; called from F000:0390
msg_59_BcxLsp:
  F000:1BCD  55             push bp
  F000:1BCE  8bec           mov bp, sp
  F000:1BD0  1e             push ds
  F000:1BD1  b84000         mov ax, 0x40
  F000:1BD4  8ed8           mov ds, ax
  F000:1BD6  c45e06         les bx, ptr [bp + 6]
  F000:1BD9  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1BDD  2ae4           sub ah, ah
  F000:1BDF  3c02           cmp al, 2
  F000:1BE1  7404           je loc_F000_1BE7
  F000:1BE3  3c04           cmp al, 4
  F000:1BE5  751a           jne loc_F000_1C01
loc_F000_1BE7:
  F000:1BE7  c45e06         les bx, ptr [bp + 6]
  F000:1BEA  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1BEE  2ae4           sub ah, ah
  F000:1BF0  d1f8           sar ax, 1
  F000:1BF2  d1f8           sar ax, 1
  F000:1BF4  50             push ax
  F000:1BF5  9add2eb8f2     lcall set_reg_D2_BcxLsp
  F000:1BFA  44             inc sp
  F000:1BFB  44             inc sp
  F000:1BFC  9ab631b8f2     lcall mark_something_new
loc_F000_1C01:
  F000:1C01  1f             pop ds
  F000:1C02  5d             pop bp
  F000:1C03  cb             retf 

; ---------------- msg_73_PcdMode   linear F1C04
; registers F2, F3, F4
; called from F000:0568
msg_73_PcdMode:
  F000:1C04  55             push bp
  F000:1C05  8bec           mov bp, sp
  F000:1C07  1e             push ds
  F000:1C08  b84000         mov ax, 0x40
  F000:1C0B  8ed8           mov ds, ax
  F000:1C0D  c45e06         les bx, ptr [bp + 6]
  F000:1C10  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1C14  2ae4           sub ah, ah
  F000:1C16  3c02           cmp al, 2
  F000:1C18  7412           je loc_F000_1C2C
  F000:1C1A  3c04           cmp al, 4
  F000:1C1C  7418           je loc_F000_1C36
  F000:1C1E  3c14           cmp al, 0x14
  F000:1C20  7419           je loc_F000_1C3B
  F000:1C22  3cff           cmp al, 0xff
  F000:1C24  741a           je loc_F000_1C40
  F000:1C26  3cef           cmp al, 0xef
  F000:1C28  7421           je loc_F000_1C4B
  F000:1C2A  eb2a           jmp loc_F000_1C56
loc_F000_1C2C:
  F000:1C2C  2bc0           sub ax, ax
loc_F000_1C2E:
  F000:1C2E  50             push ax
  F000:1C2F  9a392db8f2     lcall set_reg_F2_PcdMode
  F000:1C34  eb1e           jmp loc_F000_1C54
loc_F000_1C36:
  F000:1C36  b80100         mov ax, 1
  F000:1C39  ebf3           jmp loc_F000_1C2E
loc_F000_1C3B:
  F000:1C3B  b80200         mov ax, 2
  F000:1C3E  ebee           jmp loc_F000_1C2E
loc_F000_1C40:
  F000:1C40  b80100         mov ax, 1
  F000:1C43  50             push ax
  F000:1C44  9a1d2db8f2     lcall set_reg_F3_PcdStatus
  F000:1C49  eb09           jmp loc_F000_1C54
loc_F000_1C4B:
  F000:1C4B  b80100         mov ax, 1
  F000:1C4E  50             push ax
  F000:1C4F  9a552db8f2     lcall set_reg_F4_PcdWarning
loc_F000_1C54:
  F000:1C54  44             inc sp
  F000:1C55  44             inc sp
loc_F000_1C56:
  F000:1C56  9ab631b8f2     lcall mark_something_new
  F000:1C5B  1f             pop ds
  F000:1C5C  5d             pop bp
  F000:1C5D  cb             retf 

; ---------------- msg_74_VsitfStatus   linear F1C5E
; registers F0, F1
; called from F000:0574
msg_74_VsitfStatus:
  F000:1C5E  55             push bp
  F000:1C5F  8bec           mov bp, sp
  F000:1C61  1e             push ds
  F000:1C62  b84000         mov ax, 0x40
  F000:1C65  8ed8           mov ds, ax
  F000:1C67  c45e06         les bx, ptr [bp + 6]
  F000:1C6A  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1C6E  2ae4           sub ah, ah
  F000:1C70  3c02           cmp al, 2
  F000:1C72  740a           je loc_F000_1C7E
  F000:1C74  3c04           cmp al, 4
  F000:1C76  7410           je loc_F000_1C88
  F000:1C78  3cff           cmp al, 0xff
  F000:1C7A  7411           je loc_F000_1C8D
  F000:1C7C  eb1a           jmp loc_F000_1C98
loc_F000_1C7E:
  F000:1C7E  2bc0           sub ax, ax
loc_F000_1C80:
  F000:1C80  50             push ax
  F000:1C81  9a8d2db8f2     lcall set_reg_F1_VentLockMode
  F000:1C86  eb0e           jmp loc_F000_1C96
loc_F000_1C88:
  F000:1C88  b80100         mov ax, 1
  F000:1C8B  ebf3           jmp loc_F000_1C80
loc_F000_1C8D:
  F000:1C8D  b80100         mov ax, 1
  F000:1C90  50             push ax
  F000:1C91  9a712db8f2     lcall set_reg_F0_VsitfStatus
loc_F000_1C96:
  F000:1C96  44             inc sp
  F000:1C97  44             inc sp
loc_F000_1C98:
  F000:1C98  9ab631b8f2     lcall mark_something_new
  F000:1C9D  1f             pop ds
  F000:1C9E  5d             pop bp
  F000:1C9F  cb             retf 

; ---------------- msg_75   linear F1CA0
; registers C2 to C6
; called from F000:0580
msg_75:
  F000:1CA0  55             push bp
  F000:1CA1  8bec           mov bp, sp
  F000:1CA3  1e             push ds
  F000:1CA4  b84000         mov ax, 0x40
  F000:1CA7  8ed8           mov ds, ax
  F000:1CA9  57             push di
  F000:1CAA  c45e06         les bx, ptr [bp + 6]
  F000:1CAD  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1CB1  2ae4           sub ah, ah
  F000:1CB3  0e             push cs
  F000:1CB4  07             pop es
  F000:1CB5  bfc51c         mov di, 0x1cc5
  F000:1CB8  b90700         mov cx, 7
  F000:1CBB  f2ae           repne scasb al, byte ptr es:[di]
  F000:1CBD  7550           jne loc_F000_1D0F
  F000:1CBF  2bf9           sub di, cx
  F000:1CC1  2eff650c       jmp word ptr cs:[di + 0xc]
  F000:1CC5  .db 02 04 90 91 92 EF FF   ; searched values
  ; jump table, 7 entries
  F000:1CCC  .dw loc_F000_1CDA   ; 0, value 2
  F000:1CCE  .dw loc_F000_1CE4   ; 1, value 4
  F000:1CD0  .dw loc_F000_1CE9   ; 2, value 90
  F000:1CD2  .dw loc_F000_1CF3   ; 3, value 91
  F000:1CD4  .dw loc_F000_1CF8   ; 4, value 92
  F000:1CD6  .dw loc_F000_1CFD   ; 5, value EF
  F000:1CD8  .dw loc_F000_1D04   ; 6, value FF
loc_F000_1CDA:
  F000:1CDA  2bc0           sub ax, ax
loc_F000_1CDC:
  F000:1CDC  50             push ax
  F000:1CDD  9ac52db8f2     lcall set_reg_C3_EsitfExt
  F000:1CE2  eb29           jmp loc_F000_1D0D
loc_F000_1CE4:
  F000:1CE4  b80100         mov ax, 1
  F000:1CE7  ebf3           jmp loc_F000_1CDC
loc_F000_1CE9:
  F000:1CE9  2bc0           sub ax, ax
loc_F000_1CEB:
  F000:1CEB  50             push ax
  F000:1CEC  9ae12db8f2     lcall set_reg_C4_EsitfCh
  F000:1CF1  eb1a           jmp loc_F000_1D0D
loc_F000_1CF3:
  F000:1CF3  b80100         mov ax, 1
  F000:1CF6  ebf3           jmp loc_F000_1CEB
loc_F000_1CF8:
  F000:1CF8  b80200         mov ax, 2
  F000:1CFB  ebee           jmp loc_F000_1CEB
loc_F000_1CFD:
  F000:1CFD  9a192eb8f2     lcall set_reg_C6_EsitfErr
  F000:1D02  eb0b           jmp loc_F000_1D0F
loc_F000_1D04:
  F000:1D04  b80100         mov ax, 1
  F000:1D07  50             push ax
  F000:1D08  9aa92db8f2     lcall set_reg_C2_EsitfStatus
loc_F000_1D0D:
  F000:1D0D  44             inc sp
  F000:1D0E  44             inc sp
loc_F000_1D0F:
  F000:1D0F  c45e06         les bx, ptr [bp + 6]
  F000:1D12  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1D16  25f000         and ax, 0xf0
  F000:1D19  3d2000         cmp ax, 0x20
  F000:1D1C  7512           jne loc_F000_1D30
  F000:1D1E  c45e06         les bx, ptr [bp + 6]
  F000:1D21  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1D25  250f00         and ax, 0xf
  F000:1D28  50             push ax
  F000:1D29  9afd2db8f2     lcall set_reg_C5_EsitfPort
  F000:1D2E  44             inc sp
  F000:1D2F  44             inc sp
loc_F000_1D30:
  F000:1D30  9ab631b8f2     lcall mark_something_new
  F000:1D35  5f             pop di
  F000:1D36  1f             pop ds
  F000:1D37  5d             pop bp
  F000:1D38  cb             retf 

; ---------------- msg_77   linear F1D39
; registers 19, 1A, 25, E9 to EF
; called from F000:058C
msg_77:
  F000:1D39  55             push bp
  F000:1D3A  8bec           mov bp, sp
  F000:1D3C  1e             push ds
  F000:1D3D  b84000         mov ax, 0x40
  F000:1D40  8ed8           mov ds, ax
  F000:1D42  57             push di
  F000:1D43  c45e06         les bx, ptr [bp + 6]
  F000:1D46  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1D4A  2ae4           sub ah, ah
  F000:1D4C  0e             push cs
  F000:1D4D  07             pop es
  F000:1D4E  bf611d         mov di, 0x1d61
  F000:1D51  b91500         mov cx, 0x15
  F000:1D54  f2ae           repne scasb al, byte ptr es:[di]
  F000:1D56  7403           je loc_F000_1D5B
  F000:1D58  e91e01         jmp loc_F000_1E79
loc_F000_1D5B:
  F000:1D5B  2bf9           sub di, cx
  F000:1D5D  2eff6528       jmp word ptr cs:[di + 0x28]
  F000:1D61  .db 02 04 10 11 20 21 22 30 31 40 41 50 51 60 61 70 71 0F D2 D4 C0   ; searched values
  ; jump table, 21 entries
  F000:1D76  .dw loc_F000_1DA0   ; 0, value 2
  F000:1D78  .dw loc_F000_1DA0   ; 1, value 4
  F000:1D7A  .dw loc_F000_1DB6   ; 2, value 10
  F000:1D7C  .dw loc_F000_1DB6   ; 3, value 11
  F000:1D7E  .dw loc_F000_1DC9   ; 4, value 20
  F000:1D80  .dw loc_F000_1DC9   ; 5, value 21
  F000:1D82  .dw loc_F000_1DC9   ; 6, value 22
  F000:1D84  .dw loc_F000_1DDC   ; 7, value 30
  F000:1D86  .dw loc_F000_1DDC   ; 8, value 31
  F000:1D88  .dw loc_F000_1DEF   ; 9, value 40
  F000:1D8A  .dw loc_F000_1DEF   ; 10, value 41
  F000:1D8C  .dw loc_F000_1E01   ; 11, value 50
  F000:1D8E  .dw loc_F000_1E01   ; 12, value 51
  F000:1D90  .dw loc_F000_1E13   ; 13, value 60
  F000:1D92  .dw loc_F000_1E13   ; 14, value 61
  F000:1D94  .dw loc_F000_1E25   ; 15, value 70
  F000:1D96  .dw loc_F000_1E25   ; 16, value 71
  F000:1D98  .dw loc_F000_1E37   ; 17, value F
  F000:1D9A  .dw loc_F000_1E3E   ; 18, value D2
  F000:1D9C  .dw loc_F000_1E3E   ; 19, value D4
  F000:1D9E  .dw loc_F000_1E54   ; 20, value C0
loc_F000_1DA0:
  F000:1DA0  c45e06         les bx, ptr [bp + 6]
  F000:1DA3  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1DA7  2ae4           sub ah, ah
  F000:1DA9  d1f8           sar ax, 1
  F000:1DAB  d1f8           sar ax, 1
  F000:1DAD  50             push ax
  F000:1DAE  9a692fb8f2     lcall set_reg_19_FilaMode
  F000:1DB3  e9c100         jmp loc_F000_1E77
loc_F000_1DB6:
  F000:1DB6  c45e06         les bx, ptr [bp + 6]
  F000:1DB9  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1DBD  250f00         and ax, 0xf
  F000:1DC0  50             push ax
  F000:1DC1  9aa82fb8f2     lcall set_reg_E9_VT1
  F000:1DC6  e9ae00         jmp loc_F000_1E77
loc_F000_1DC9:
  F000:1DC9  c45e06         les bx, ptr [bp + 6]
  F000:1DCC  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1DD0  250f00         and ax, 0xf
  F000:1DD3  50             push ax
  F000:1DD4  9ac42fb8f2     lcall set_reg_EA_VT3
  F000:1DD9  e99b00         jmp loc_F000_1E77
loc_F000_1DDC:
  F000:1DDC  c45e06         les bx, ptr [bp + 6]
  F000:1DDF  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1DE3  250f00         and ax, 0xf
  F000:1DE6  50             push ax
  F000:1DE7  9ae02fb8f2     lcall set_reg_EB_ChamberPressure
  F000:1DEC  e98800         jmp loc_F000_1E77
loc_F000_1DEF:
  F000:1DEF  c45e06         les bx, ptr [bp + 6]
  F000:1DF2  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1DF6  250f00         and ax, 0xf
  F000:1DF9  50             push ax
  F000:1DFA  9afc2fb8f2     lcall set_reg_EC_GunPressure
  F000:1DFF  eb76           jmp loc_F000_1E77
loc_F000_1E01:
  F000:1E01  c45e06         les bx, ptr [bp + 6]
  F000:1E04  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1E08  250f00         and ax, 0xf
  F000:1E0B  50             push ax
  F000:1E0C  9a1830b8f2     lcall set_reg_ED_SipMode
  F000:1E11  eb64           jmp loc_F000_1E77
loc_F000_1E13:
  F000:1E13  c45e06         les bx, ptr [bp + 6]
  F000:1E16  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1E1A  250f00         and ax, 0xf
  F000:1E1D  50             push ax
  F000:1E1E  9a3430b8f2     lcall set_reg_EE_SipPowerMode
  F000:1E23  eb52           jmp loc_F000_1E77
loc_F000_1E25:
  F000:1E25  c45e06         les bx, ptr [bp + 6]
  F000:1E28  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1E2C  250f00         and ax, 0xf
  F000:1E2F  50             push ax
  F000:1E30  9a5030b8f2     lcall set_reg_EF_UHV_ProtectionMode
  F000:1E35  eb40           jmp loc_F000_1E77
loc_F000_1E37:
  F000:1E37  9a852fb8f2     lcall send_reg_19_answer
  F000:1E3C  eb3b           jmp loc_F000_1E79
loc_F000_1E3E:
  F000:1E3E  c45e06         les bx, ptr [bp + 6]
  F000:1E41  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1E45  250f00         and ax, 0xf
  F000:1E48  d1f8           sar ax, 1
  F000:1E4A  d1f8           sar ax, 1
  F000:1E4C  50             push ax
  F000:1E4D  9a6c30b8f2     lcall set_reg_25_EmpMode
  F000:1E52  eb23           jmp loc_F000_1E77
loc_F000_1E54:
  F000:1E54  c45e06         les bx, ptr [bp + 6]
  F000:1E57  26807f0202     cmp byte ptr es:[bx + 2], 2
  F000:1E5C  c45e06         les bx, ptr [bp + 6]
  F000:1E5F  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1E63  750a           jne loc_F000_1E6F
  F000:1E65  2ae4           sub ah, ah
  F000:1E67  50             push ax
  F000:1E68  9a8522b8f2     lcall set_reg_12_Fila
  F000:1E6D  eb08           jmp loc_F000_1E77
loc_F000_1E6F:
  F000:1E6F  2ae4           sub ah, ah
  F000:1E71  50             push ax
  F000:1E72  9ab022b8f2     lcall set_reg_1A_Fila_D_A
loc_F000_1E77:
  F000:1E77  44             inc sp
  F000:1E78  44             inc sp
loc_F000_1E79:
  F000:1E79  9ab631b8f2     lcall mark_something_new
  F000:1E7E  5f             pop di
  F000:1E7F  1f             pop ds
  F000:1E80  5d             pop bp
  F000:1E81  cb             retf 

; ---------------- msg_78_CRU_TSLD_HS_SHIC_StageTyp   linear F1E82
; register FC
; called from F000:0598
msg_78_CRU_TSLD_HS_SHIC_StageTyp:
  F000:1E82  55             push bp
  F000:1E83  8bec           mov bp, sp
  F000:1E85  1e             push ds
  F000:1E86  b84000         mov ax, 0x40
  F000:1E89  8ed8           mov ds, ax
  F000:1E8B  c45e06         les bx, ptr [bp + 6]
  F000:1E8E  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1E92  2ae4           sub ah, ah
  F000:1E94  3c80           cmp al, 0x80
  F000:1E96  7412           je loc_F000_1EAA
  F000:1E98  3c81           cmp al, 0x81
  F000:1E9A  740e           je loc_F000_1EAA
  F000:1E9C  3c82           cmp al, 0x82
  F000:1E9E  740a           je loc_F000_1EAA
  F000:1EA0  3c83           cmp al, 0x83
  F000:1EA2  7406           je loc_F000_1EAA
  F000:1EA4  3cff           cmp al, 0xff
  F000:1EA6  7416           je loc_F000_1EBE
  F000:1EA8  eb19           jmp loc_F000_1EC3
loc_F000_1EAA:
  F000:1EAA  c45e06         les bx, ptr [bp + 6]
  F000:1EAD  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1EB1  250f00         and ax, 0xf
  F000:1EB4  50             push ax
  F000:1EB5  9a8830b8f2     lcall set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp
  F000:1EBA  44             inc sp
  F000:1EBB  44             inc sp
  F000:1EBC  eb05           jmp loc_F000_1EC3
loc_F000_1EBE:
  F000:1EBE  9aa430b8f2     lcall send_reg_78_answer
loc_F000_1EC3:
  F000:1EC3  9ab631b8f2     lcall mark_something_new
  F000:1EC8  1f             pop ds
  F000:1EC9  5d             pop bp
  F000:1ECA  cb             retf 

; ---------------- msg_1E10   linear F1ECB
; answers of the gun part: 10, 12 to 16 each set a register from byte 3 / 4. 11 does nothing
; called from F000:0169
msg_1E10:
  F000:1ECB  55             push bp
  F000:1ECC  8bec           mov bp, sp
  F000:1ECE  1e             push ds
  F000:1ECF  b84000         mov ax, 0x40
  F000:1ED2  8ed8           mov ds, ax
  F000:1ED4  c45e06         les bx, ptr [bp + 6]
  F000:1ED7  268a4701       mov al, byte ptr es:[bx + 1]
  F000:1EDB  2ae4           sub ah, ah
  F000:1EDD  93             xchg bx, ax
  F000:1EDE  83eb10         sub bx, 0x10
  F000:1EE1  83fb06         cmp bx, 6
  F000:1EE4  7603           jbe loc_F000_1EE9
  F000:1EE6  e99800         jmp loc_F000_1F81
loc_F000_1EE9:
  F000:1EE9  d1e3           shl bx, 1
  F000:1EEB  2effa7f01e     jmp word ptr cs:[bx + 0x1ef0]
  ; jump table, 7 entries
  F000:1EF0  .dw loc_F000_1EFE   ; 0
  F000:1EF2  .dw loc_F000_1F81   ; 1
  F000:1EF4  .dw loc_F000_1F13   ; 2
  F000:1EF6  .dw loc_F000_1F28   ; 3
  F000:1EF8  .dw loc_F000_1F3D   ; 4
  F000:1EFA  .dw loc_F000_1F52   ; 5
  F000:1EFC  .dw loc_F000_1F67   ; 6
loc_F000_1EFE:
  F000:1EFE  c45e06         les bx, ptr [bp + 6]
  F000:1F01  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F05  2ae4           sub ah, ah
  F000:1F07  d1f8           sar ax, 1
  F000:1F09  d1f8           sar ax, 1
  F000:1F0B  50             push ax
  F000:1F0C  9ae630b8f2     lcall set_reg_C7_AGB
  F000:1F11  eb67           jmp loc_F000_1F7A
loc_F000_1F13:
  F000:1F13  c45e06         les bx, ptr [bp + 6]
  F000:1F16  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F1A  2ae4           sub ah, ah
  F000:1F1C  d1f8           sar ax, 1
  F000:1F1E  d1f8           sar ax, 1
  F000:1F20  50             push ax
  F000:1F21  9a0231b8f2     lcall set_reg_C8_OLWD_AdjMode
  F000:1F26  eb52           jmp loc_F000_1F7A
loc_F000_1F28:
  F000:1F28  c45e06         les bx, ptr [bp + 6]
  F000:1F2B  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F2F  2ae4           sub ah, ah
  F000:1F31  d1f8           sar ax, 1
  F000:1F33  d1f8           sar ax, 1
  F000:1F35  50             push ax
  F000:1F36  9a1e31b8f2     lcall set_reg_C9_AD_AdjMode
  F000:1F3B  eb3d           jmp loc_F000_1F7A
loc_F000_1F3D:
  F000:1F3D  c45e06         les bx, ptr [bp + 6]
  F000:1F40  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F44  2ae4           sub ah, ah
  F000:1F46  d1f8           sar ax, 1
  F000:1F48  d1f8           sar ax, 1
  F000:1F4A  50             push ax
  F000:1F4B  9a3a31b8f2     lcall set_reg_CA_Zsensor_AdjMode
  F000:1F50  eb28           jmp loc_F000_1F7A
loc_F000_1F52:
  F000:1F52  c45e06         les bx, ptr [bp + 6]
  F000:1F55  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F59  2ae4           sub ah, ah
  F000:1F5B  d1f8           sar ax, 1
  F000:1F5D  d1f8           sar ax, 1
  F000:1F5F  50             push ax
  F000:1F60  9a5631b8f2     lcall set_reg_CB_StigXWobbMode
  F000:1F65  eb13           jmp loc_F000_1F7A
loc_F000_1F67:
  F000:1F67  c45e06         les bx, ptr [bp + 6]
  F000:1F6A  268a4703       mov al, byte ptr es:[bx + 3]
  F000:1F6E  2ae4           sub ah, ah
  F000:1F70  d1f8           sar ax, 1
  F000:1F72  d1f8           sar ax, 1
  F000:1F74  50             push ax
  F000:1F75  9a7231b8f2     lcall set_reg_CC_StigYWobbMode
loc_F000_1F7A:
  F000:1F7A  44             inc sp
  F000:1F7B  44             inc sp
  F000:1F7C  9ab631b8f2     lcall mark_something_new
loc_F000_1F81:
  F000:1F81  1f             pop ds
  F000:1F82  5d             pop bp
  F000:1F83  cb             retf 

; ---------------- msg_68_MagRatio   linear F1F84
; register 5E
; called from F000:0426
msg_68_MagRatio:
  F000:1F84  55             push bp
  F000:1F85  8bec           mov bp, sp
  F000:1F87  1e             push ds
  F000:1F88  b84000         mov ax, 0x40
  F000:1F8B  8ed8           mov ds, ax
  F000:1F8D  c45e06         les bx, ptr [bp + 6]
  F000:1F90  26ff7742       push word ptr es:[bx + 0x42]
  F000:1F94  9a2826b8f2     lcall set_reg_5E_MagRatio
  F000:1F99  44             inc sp
  F000:1F9A  44             inc sp
  F000:1F9B  9ab631b8f2     lcall mark_something_new
  F000:1FA0  1f             pop ds
  F000:1FA1  5d             pop bp
  F000:1FA2  cb             retf 

; ---------------- pc_watchdog_start   linear F1FA3
; Clears the counter and starts the watchdog. Called when the PC sends 77E0
; called from F2B8:0BEA
pc_watchdog_start:
  F000:1FA3  55             push bp
  F000:1FA4  8bec           mov bp, sp
  F000:1FA6  1e             push ds
  F000:1FA7  b84000         mov ax, 0x40
  F000:1FAA  8ed8           mov ds, ax
  F000:1FAC  c70626130000   mov word ptr [0x1326], 0               ; pc_watchdog_ticks
  F000:1FB2  c70624130100   mov word ptr [0x1324], 1               ; pc_watchdog_on
  F000:1FB8  c7060c000000   mov word ptr [0xc], 0                  ; pc_alive
  F000:1FBE  1f             pop ds
  F000:1FBF  5d             pop bp
  F000:1FC0  cb             retf 

; ---------------- pc_watchdog_stop   linear F1FC1
; Stops the watchdog. Called when the PC sends 77E1
; called from F000:0C4E, F2B8:0BF8
pc_watchdog_stop:
  F000:1FC1  55             push bp
  F000:1FC2  8bec           mov bp, sp
  F000:1FC4  1e             push ds
  F000:1FC5  b84000         mov ax, 0x40
  F000:1FC8  8ed8           mov ds, ax
  F000:1FCA  c70624130000   mov word ptr [0x1324], 0               ; pc_watchdog_on
  F000:1FD0  1f             pop ds
  F000:1FD1  5d             pop bp
  F000:1FD2  cb             retf 

; ---------------- set_required_nodes   linear F1FD3
; fills the list of boards that must be on the bus: 20 22 24 21 25. The same for every microscope
; called from F000:21B6
set_required_nodes:
  F000:1FD3  55             push bp
  F000:1FD4  8bec           mov bp, sp
  F000:1FD6  1e             push ds
  F000:1FD7  b84000         mov ax, 0x40
  F000:1FDA  8ed8           mov ds, ax
  F000:1FDC  c606d62920     mov byte ptr [0x29d6], 0x20            ; bus_nodes
  F000:1FE1  c606d72922     mov byte ptr [0x29d7], 0x22
  F000:1FE6  c606d82924     mov byte ptr [0x29d8], 0x24
  F000:1FEB  c606d92921     mov byte ptr [0x29d9], 0x21
  F000:1FF0  c606da2925     mov byte ptr [0x29da], 0x25
  F000:1FF5  1f             pop ds
  F000:1FF6  5d             pop bp
  F000:1FF7  c3             ret 

; ---------------- init_image_board   linear F1FF8
; at power-on: frame interrupt, scan mode 1, tables, cleared memory, ports, text and own version
; called from F000:21AF
init_image_board:
  F000:1FF8  55             push bp
  F000:1FF9  8bec           mov bp, sp
  F000:1FFB  1e             push ds
  F000:1FFC  b84000         mov ax, 0x40
  F000:1FFF  8ed8           mov ds, ax
  F000:2001  2bdb           sub bx, bx
  F000:2003  8ec3           mov es, bx
  F000:2005  bbfc03         mov bx, 0x3fc
  F000:2008  26c707d600     mov word ptr es:[bx], 0xd6
  F000:200D  26c747025df2   mov word ptr es:[bx + 2], 0xf25d
  F000:2013  b80100         mov ax, 1
  F000:2016  50             push ax
  F000:2017  9a4a0bd9f5     lcall set_scan_mode
  F000:201C  9a7c03d9f5     lcall lut_hold
  F000:2021  9a5302d9f5     lcall lut_identity
  F000:2026  9a2903d9f5     lcall char_ram_clear
  F000:202B  b88000         mov ax, 0x80
  F000:202E  50             push ax
  F000:202F  b014           mov al, 0x14
  F000:2031  50             push ax
  F000:2032  9ae50cd9f5     lcall clear_banks
  F000:2037  2bc0           sub ax, ax
  F000:2039  50             push ax
  F000:203A  9a5b0ad9f5     lcall out_21A
  F000:203F  2bc0           sub ax, ax
  F000:2041  50             push ax
  F000:2042  9a6e0ad9f5     lcall out_21E
  F000:2047  2bc0           sub ax, ax
  F000:2049  50             push ax
  F000:204A  9a810ad9f5     lcall out_21C
  F000:204F  2bc0           sub ax, ax
  F000:2051  50             push ax
  F000:2052  9a940ad9f5     lcall out_214
  F000:2057  2bc0           sub ax, ax
  F000:2059  50             push ax
  F000:205A  9aa70ad9f5     lcall out_212
  F000:205F  2bc0           sub ax, ax
  F000:2061  50             push ax
  F000:2062  9a9f0cd9f5     lcall out_210_low
  F000:2067  2bc0           sub ax, ax
  F000:2069  50             push ax
  F000:206A  9ac00cd9f5     lcall out_210_bit7
  F000:206F  9ad20ad9f5     lcall port218_bit0_off
  F000:2074  9aea0ad9f5     lcall port218_bit1_off
  F000:2079  2bc0           sub ax, ax
  F000:207B  50             push ax
  F000:207C  9a0005d9f5     lcall set_memory_mode
  F000:2081  9aba0ad9f5     lcall port218_bit0_on
  F000:2086  2bc0           sub ax, ax
  F000:2088  50             push ax
  F000:2089  50             push ax
  F000:208A  2bc0           sub ax, ax
  F000:208C  50             push ax
  F000:208D  50             push ax
  F000:208E  9a0300cbf6     lcall photo_text
  F000:2093  b80800         mov ax, 8
  F000:2096  50             push ax
  F000:2097  b86800         mov ax, 0x68                           ; own_version_name, 'FIS     '
  F000:209A  1e             push ds
  F000:209B  50             push ax
  F000:209C  b83a13         mov ax, 0x133a                         ; version_table
  F000:209F  1e             push ds
  F000:20A0  50             push ax
  F000:20A1  9aa604baf8     lcall strncpy
  F000:20A6  b80800         mov ax, 8
  F000:20A9  50             push ax
  F000:20AA  b87100         mov ax, 0x71                           ; own_version_number, 'Ver1.32 '
  F000:20AD  1e             push ds
  F000:20AE  50             push ax
  F000:20AF  b84213         mov ax, 0x1342                         ; version_number
  F000:20B2  1e             push ds
  F000:20B3  50             push ax
  F000:20B4  9aa604baf8     lcall strncpy
  F000:20B9  83c432         add sp, 0x32
  F000:20BC  b80800         mov ax, 8
  F000:20BF  50             push ax
  F000:20C0  b87a00         mov ax, 0x7a                           ; own_version_date, '99/07/19'
  F000:20C3  1e             push ds
  F000:20C4  50             push ax
  F000:20C5  b84a13         mov ax, 0x134a                         ; version_date
  F000:20C8  1e             push ds
  F000:20C9  50             push ax
  F000:20CA  9aa604baf8     lcall strncpy
  F000:20CF  83c40a         add sp, 0xa
  F000:20D2  1f             pop ds
  F000:20D3  5d             pop bp
  F000:20D4  c3             ret 

; ---------------- tick_5ms   linear F20D5
; counts the times of all jobs
; called from F243:01B9
tick_5ms:
  F000:20D5  55             push bp
  F000:20D6  8bec           mov bp, sp
  F000:20D8  1e             push ds
  F000:20D9  b84000         mov ax, 0x40
  F000:20DC  8ed8           mov ds, ax
  F000:20DE  ff063213       inc word ptr [0x1332]                  ; ticks_5ms
  F000:20E2  833e321301     cmp word ptr [0x1332], 1               ; ticks_5ms
  F000:20E7  750c           jne loc_F000_20F5
  F000:20E9  c70632130000   mov word ptr [0x1332], 0               ; ticks_5ms
  F000:20EF  c70628130100   mov word ptr [0x1328], 1               ; flag_5ms
loc_F000_20F5:
  F000:20F5  ff063413       inc word ptr [0x1334]                  ; ticks_250ms
  F000:20F9  833e341332     cmp word ptr [0x1334], 0x32            ; ticks_250ms
  F000:20FE  750c           jne loc_F000_210C
  F000:2100  c70634130000   mov word ptr [0x1334], 0               ; ticks_250ms
  F000:2106  c7062a130100   mov word ptr [0x132a], 1               ; flag_250ms
loc_F000_210C:
  F000:210C  ff063613       inc word ptr [0x1336]                  ; ticks_50ms
  F000:2110  833e36130a     cmp word ptr [0x1336], 0xa             ; ticks_50ms
  F000:2115  750c           jne loc_F000_2123
  F000:2117  c70636130000   mov word ptr [0x1336], 0               ; ticks_50ms
  F000:211D  c7062c130100   mov word ptr [0x132c], 1               ; flag_50ms
loc_F000_2123:
  F000:2123  833e221301     cmp word ptr [0x1322], 1               ; evac_answer_wait
  F000:2128  751d           jne loc_F000_2147
  F000:212A  ff063813       inc word ptr [0x1338]                  ; ticks_500ms
  F000:212E  833e381364     cmp word ptr [0x1338], 0x64            ; ticks_500ms
  F000:2133  7512           jne loc_F000_2147
  F000:2135  c70638130000   mov word ptr [0x1338], 0               ; ticks_500ms
  F000:213B  c7062e130100   mov word ptr [0x132e], 1               ; flag_500ms
  F000:2141  c70622130000   mov word ptr [0x1322], 0               ; evac_answer_wait
loc_F000_2147:
  F000:2147  833e241301     cmp word ptr [0x1324], 1               ; pc_watchdog_on
  F000:214C  7518           jne loc_F000_2166
  F000:214E  ff062613       inc word ptr [0x1326]                  ; pc_watchdog_ticks
  F000:2152  813e2613f401   cmp word ptr [0x1326], 0x1f4           ; pc_watchdog_ticks
  F000:2158  750c           jne loc_F000_2166
  F000:215A  c70626130000   mov word ptr [0x1326], 0               ; pc_watchdog_ticks
  F000:2160  c70630130100   mov word ptr [0x1330], 1               ; flag_pc_silent
loc_F000_2166:
  F000:2166  1f             pop ds
  F000:2167  5d             pop bp
  F000:2168  cb             retf 

; ---------------- enable_tick   linear F2169
; starts the V50 timer interrupt, every 5 ms
; called from F000:21B3
enable_tick:
  F000:2169  55             push bp
  F000:216A  8bec           mov bp, sp
  F000:216C  1e             push ds
  F000:216D  b84000         mov ax, 0x40
  F000:2170  8ed8           mov ds, ax
  F000:2172  9a7f0123f2     lcall timers_init
  F000:2177  2bdb           sub bx, bx
  F000:2179  8ec3           mov es, bx
  F000:217B  bbe003         mov bx, 0x3e0
  F000:217E  26c7070b00     mov word ptr es:[bx], 0xb
  F000:2183  26c747025df2   mov word ptr es:[bx + 2], 0xf25d
  F000:2189  ba02f8         mov dx, 0xf802
  F000:218C  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F000:218D  24fe           and al, 0xfe
  F000:218F  ba02f8         mov dx, 0xf802
  F000:2192  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F000:2193  1f             pop ds
  F000:2194  5d             pop bp
  F000:2195  cb             retf 

; ---------------- main   linear F2196
; start-up, then the endless main loop
; called from F911:0075
main:
  F000:2196  55             push bp
  F000:2197  8bec           mov bp, sp
  F000:2199  4c             dec sp
  F000:219A  4c             dec sp
  F000:219B  1e             push ds
  F000:219C  b84000         mov ax, 0x40
  F000:219F  8ed8           mov ds, ax
  F000:21A1  c746fe0000     mov word ptr [bp - 2], 0
  F000:21A6  b80100         mov ax, 1
  F000:21A9  50             push ax
  F000:21AA  9a8b0ab8f2     lcall set_first_poll
  F000:21AF  e846fe         call init_image_board
  F000:21B2  0e             push cs
  F000:21B3  e8b3ff         call enable_tick
  F000:21B6  e81afe         call set_required_nodes
  F000:21B9  b82000         mov ax, 0x20
  F000:21BC  50             push ax
  F000:21BD  9a0b009af8     lcall bus_init
  F000:21C2  83c404         add sp, 4
  F000:21C5  9a0800d9f5     lcall palette_init
loc_F000_21CA:
  F000:21CA  0e             push cs
  F000:21CB  e832de         call bus_message
  F000:21CE  9aa2006ef2     lcall scsi_serve
  F000:21D3  9ae611b8f2     lcall photo_status_check
  F000:21D8  833e281301     cmp word ptr [0x1328], 1               ; flag_5ms
  F000:21DD  7506           jne loc_F000_21E5
  F000:21DF  c70628130000   mov word ptr [0x1328], 0               ; flag_5ms
loc_F000_21E5:
  F000:21E5  833e2a1301     cmp word ptr [0x132a], 1               ; flag_250ms
  F000:21EA  750b           jne loc_F000_21F7
  F000:21EC  9a110ad9f5     lcall freeze_pending_check
  F000:21F1  c7062a130000   mov word ptr [0x132a], 0               ; flag_250ms
loc_F000_21F7:
  F000:21F7  833e2c1301     cmp word ptr [0x132c], 1               ; flag_50ms
  F000:21FC  7517           jne loc_F000_2215
  F000:21FE  2bc0           sub ax, ax
  F000:2200  50             push ax
  F000:2201  50             push ax
  F000:2202  2bc0           sub ax, ax
  F000:2204  50             push ax
  F000:2205  40             inc ax
  F000:2206  50             push ax
  F000:2207  9a0300cbf6     lcall photo_text
  F000:220C  83c408         add sp, 8
  F000:220F  c7062c130000   mov word ptr [0x132c], 0               ; flag_50ms
loc_F000_2215:
  F000:2215  833e2e1301     cmp word ptr [0x132e], 1               ; flag_500ms
  F000:221A  750a           jne loc_F000_2226
  F000:221C  0e             push cs
  F000:221D  e8ebe9         call answer_evac_request
  F000:2220  c7062e130000   mov word ptr [0x132e], 0               ; flag_500ms
loc_F000_2226:
  F000:2226  833e301301     cmp word ptr [0x1330], 1               ; flag_pc_silent
  F000:222B  759d           jne loc_F000_21CA
  F000:222D  0e             push cs
  F000:222E  e804ea         call pc_watchdog_check
  F000:2231  c70630130000   mov word ptr [0x1330], 0               ; flag_pc_silent
  F000:2237  eb91           jmp loc_F000_21CA
  F2239  .data 1f 8b e5 5d cb                                   ...].

; ---------------- cpu_init_unused   linear F223E
; Never called. An older set-up of all V50 functions in one piece
; called from nowhere directly
cpu_init_unused:
  F000:223E  55             push bp
  F000:223F  8bec           mov bp, sp
  F000:2241  1e             push ds
  F000:2242  b84000         mov ax, 0x40
  F000:2245  8ed8           mov ds, ax
  F000:2247  b80f00         mov ax, 0xf
  F000:224A  bafeff         mov dx, 0xfffe
  F000:224D  ee             out dx, al                             ; port FFFE v50_pins = 0F
  F000:224E  b80f00         mov ax, 0xf
  F000:2251  bafdff         mov dx, 0xfffd
  F000:2254  ee             out dx, al                             ; port FFFD v50_inside_on = 0F
  F000:2255  b81000         mov ax, 0x10
  F000:2258  baf7ff         mov dx, 0xfff7
  F000:225B  ee             out dx, al                             ; port FFF7 v50h_control = 10
  F000:225C  b8f800         mov ax, 0xf8
  F000:225F  bafcff         mov dx, 0xfffc
  F000:2262  ee             out dx, al                             ; port FFFC v50_inside_at = F8
  F000:2263  b82000         mov ax, 0x20
  F000:2266  bafbff         mov dx, 0xfffb
  F000:2269  ee             out dx, al                             ; port FFFB v50_dma_at = 20
  F000:226A  2bc0           sub ax, ax
  F000:226C  bafaff         mov dx, 0xfffa
  F000:226F  ee             out dx, al                             ; port FFFA v50_interrupt_at = 00
  F000:2270  b81000         mov ax, 0x10
  F000:2273  baf8ff         mov dx, 0xfff8
  F000:2276  ee             out dx, al                             ; port FFF8 v50_serial_at = 10
  F000:2277  b80800         mov ax, 8
  F000:227A  baf9ff         mov dx, 0xfff9
  F000:227D  ee             out dx, al                             ; port FFF9 v50_timer_at = 08
  F000:227E  b89200         mov ax, 0x92
  F000:2281  baf2ff         mov dx, 0xfff2
  F000:2284  ee             out dx, al                             ; port FFF2 v50_refresh = 92
  F000:2285  b87300         mov ax, 0x73
  F000:2288  baf4ff         mov dx, 0xfff4
  F000:228B  ee             out dx, al                             ; port FFF4 v50_wait_memory = 73
  F000:228C  b80400         mov ax, 4
  F000:228F  baf5ff         mov dx, 0xfff5
  F000:2292  ee             out dx, al                             ; port FFF5 v50_wait_1 = 04
  F000:2293  b81300         mov ax, 0x13
  F000:2296  ba00f8         mov dx, 0xf800
  F000:2299  ee             out dx, al                             ; port F800 v50_interrupt_control = 13
  F000:229A  b8f800         mov ax, 0xf8
  F000:229D  ba02f8         mov dx, 0xf802
  F000:22A0  ee             out dx, al                             ; port F802 v50_interrupt_mask = F8
  F000:22A1  b80100         mov ax, 1
  F000:22A4  ba02f8         mov dx, 0xf802
  F000:22A7  ee             out dx, al                             ; port F802 v50_interrupt_mask = 01
  F000:22A8  b8ff00         mov ax, 0xff
  F000:22AB  ba02f8         mov dx, 0xf802
  F000:22AE  ee             out dx, al                             ; port F802 v50_interrupt_mask = FF
  F000:22AF  2bc0           sub ax, ax
  F000:22B1  baf0ff         mov dx, 0xfff0
  F000:22B4  ee             out dx, al                             ; port FFF0 v50_timer_clock = 00
  F000:22B5  b83600         mov ax, 0x36
  F000:22B8  ba0ef8         mov dx, 0xf80e
  F000:22BB  ee             out dx, al                             ; port F80E v50_counter_control = 36
  F000:22BC  b87600         mov ax, 0x76
  F000:22BF  ba0ef8         mov dx, 0xf80e
  F000:22C2  ee             out dx, al                             ; port F80E v50_counter_control = 76
  F000:22C3  b8b600         mov ax, 0xb6
  F000:22C6  ba0ef8         mov dx, 0xf80e
  F000:22C9  ee             out dx, al                             ; port F80E v50_counter_control = B6
  F000:22CA  2bc0           sub ax, ax
  F000:22CC  ba08f8         mov dx, 0xf808
  F000:22CF  ee             out dx, al                             ; port F808 v50_counter_0 = 00
  F000:22D0  b86000         mov ax, 0x60
  F000:22D3  ba08f8         mov dx, 0xf808
  F000:22D6  ee             out dx, al                             ; port F808 v50_counter_0 = 60
  F000:22D7  b8ff00         mov ax, 0xff
  F000:22DA  ba0af8         mov dx, 0xf80a
  F000:22DD  ee             out dx, al                             ; port F80A v50_counter_1 = FF
  F000:22DE  b80100         mov ax, 1
  F000:22E1  ba0af8         mov dx, 0xf80a
  F000:22E4  ee             out dx, al                             ; port F80A v50_counter_1 = 01
  F000:22E5  b82000         mov ax, 0x20
  F000:22E8  ba0cf8         mov dx, 0xf80c
  F000:22EB  ee             out dx, al                             ; port F80C v50_counter_2 = 20
  F000:22EC  2bc0           sub ax, ax
  F000:22EE  ba0cf8         mov dx, 0xf80c
  F000:22F1  ee             out dx, al                             ; port F80C v50_counter_2 = 00
  F000:22F2  1f             pop ds
  F000:22F3  5d             pop bp
  F000:22F4  cb             retf 

; ---------------- serial_init   linear F22F5
; V50 serial port for the RS485 bus: 8 data bits, no parity, baud divider 0x40
; called from F223:0200
serial_init:
  F223:00C5  55             push bp
  F223:00C6  8bec           mov bp, sp
  F223:00C8  1e             push ds
  F223:00C9  b84000         mov ax, 0x40
  F223:00CC  8ed8           mov ds, ax
  F223:00CE  b84000         mov ax, 0x40
  F223:00D1  bae9ff         mov dx, 0xffe9
  F223:00D4  ee             out dx, al                             ; port FFE9 v50h_baud_divider = 40
  F223:00D5  b80300         mov ax, 3
  F223:00D8  ba16f8         mov dx, 0xf816
  F223:00DB  ee             out dx, al                             ; port F816 v50_serial_mask = 03
  F223:00DC  b84e00         mov ax, 0x4e
  F223:00DF  ba14f8         mov dx, 0xf814
  F223:00E2  ee             out dx, al                             ; port F814 v50_serial_mode = 4E
  F223:00E3  b81000         mov ax, 0x10
  F223:00E6  ba12f8         mov dx, 0xf812
  F223:00E9  ee             out dx, al                             ; port F812 v50_serial_command = 10
  F223:00EA  1f             pop ds
  F223:00EB  5d             pop bp
  F223:00EC  cb             retf 

; ---------------- interrupt_controller_init   linear F231D
; V50 interrupt controller: vectors F8 to FF, all interrupts off at first
; called from F223:0203
interrupt_controller_init:
  F223:00ED  55             push bp
  F223:00EE  8bec           mov bp, sp
  F223:00F0  1e             push ds
  F223:00F1  b84000         mov ax, 0x40
  F223:00F4  8ed8           mov ds, ax
  F223:00F6  b81300         mov ax, 0x13
  F223:00F9  ba00f8         mov dx, 0xf800
  F223:00FC  ee             out dx, al                             ; port F800 v50_interrupt_control = 13
  F223:00FD  b8f800         mov ax, 0xf8
  F223:0100  ba02f8         mov dx, 0xf802
  F223:0103  ee             out dx, al                             ; port F802 v50_interrupt_mask = F8
  F223:0104  b80100         mov ax, 1
  F223:0107  ba02f8         mov dx, 0xf802
  F223:010A  ee             out dx, al                             ; port F802 v50_interrupt_mask = 01
  F223:010B  b8ff00         mov ax, 0xff
  F223:010E  ba02f8         mov dx, 0xf802
  F223:0111  ee             out dx, al                             ; port F802 v50_interrupt_mask = FF
  F223:0112  1f             pop ds
  F223:0113  5d             pop bp
  F223:0114  c3             ret 

; ---------------- timer0_init   linear F2345
; counter 0, mode 3, divider 6000 hex: the 5 ms tick
; called from F223:0189
timer0_init:
  F223:0115  55             push bp
  F223:0116  8bec           mov bp, sp
  F223:0118  4c             dec sp
  F223:0119  4c             dec sp
  F223:011A  1e             push ds
  F223:011B  b84000         mov ax, 0x40
  F223:011E  8ed8           mov ds, ax
  F223:0120  c746fe0060     mov word ptr [bp - 2], 0x6000
  F223:0125  b83600         mov ax, 0x36
  F223:0128  ba0ef8         mov dx, 0xf80e
  F223:012B  ee             out dx, al                             ; port F80E v50_counter_control = 36
  F223:012C  8a46fe         mov al, byte ptr [bp - 2]
  F223:012F  ba08f8         mov dx, 0xf808
  F223:0132  ee             out dx, al                             ; port F808 v50_counter_0
  F223:0133  8a46ff         mov al, byte ptr [bp - 1]
  F223:0136  ba08f8         mov dx, 0xf808
  F223:0139  ee             out dx, al                             ; port F808 v50_counter_0
  F223:013A  1f             pop ds
  F223:013B  8be5           mov sp, bp
  F223:013D  5d             pop bp
  F223:013E  cb             retf 

; ---------------- timer1_init   linear F236F
; counter 1, mode 3, divider 0020: clock of the serial port that the program never uses
; called from F223:018D
timer1_init:
  F223:013F  55             push bp
  F223:0140  8bec           mov bp, sp
  F223:0142  1e             push ds
  F223:0143  b84000         mov ax, 0x40
  F223:0146  8ed8           mov ds, ax
  F223:0148  b87600         mov ax, 0x76
  F223:014B  ba0ef8         mov dx, 0xf80e
  F223:014E  ee             out dx, al                             ; port F80E v50_counter_control = 76
  F223:014F  b82000         mov ax, 0x20
  F223:0152  ba0af8         mov dx, 0xf80a
  F223:0155  ee             out dx, al                             ; port F80A v50_counter_1 = 20
  F223:0156  2bc0           sub ax, ax
  F223:0158  ba0af8         mov dx, 0xf80a
  F223:015B  ee             out dx, al                             ; port F80A v50_counter_1 = 00
  F223:015C  1f             pop ds
  F223:015D  5d             pop bp
  F223:015E  cb             retf 

; ---------------- timer2_init   linear F238F
; counter 2, mode 3, divider 0020
; called from F223:0191
timer2_init:
  F223:015F  55             push bp
  F223:0160  8bec           mov bp, sp
  F223:0162  1e             push ds
  F223:0163  b84000         mov ax, 0x40
  F223:0166  8ed8           mov ds, ax
  F223:0168  b8b600         mov ax, 0xb6
  F223:016B  ba0ef8         mov dx, 0xf80e
  F223:016E  ee             out dx, al                             ; port F80E v50_counter_control = B6
  F223:016F  b82000         mov ax, 0x20
  F223:0172  ba0cf8         mov dx, 0xf80c
  F223:0175  ee             out dx, al                             ; port F80C v50_counter_2 = 20
  F223:0176  2bc0           sub ax, ax
  F223:0178  ba0cf8         mov dx, 0xf80c
  F223:017B  ee             out dx, al                             ; port F80C v50_counter_2 = 00
  F223:017C  1f             pop ds
  F223:017D  5d             pop bp
  F223:017E  cb             retf 

; ---------------- timers_init   linear F23AF
; the three V50 timers
; called from F000:2172
timers_init:
  F223:017F  55             push bp
  F223:0180  8bec           mov bp, sp
  F223:0182  1e             push ds
  F223:0183  b84000         mov ax, 0x40
  F223:0186  8ed8           mov ds, ax
  F223:0188  0e             push cs
  F223:0189  e889ff         call timer0_init
  F223:018C  0e             push cs
  F223:018D  e8afff         call timer1_init
  F223:0190  0e             push cs
  F223:0191  e8cbff         call timer2_init
  F223:0194  1f             pop ds
  F223:0195  5d             pop bp
  F223:0196  cb             retf 

; ---------------- cpu_init   linear F23C7
; V50 wait states, chip functions, serial port, interrupts
; called from F8BA:0334
cpu_init:
  F223:0197  55             push bp
  F223:0198  8bec           mov bp, sp
  F223:019A  1e             push ds
  F223:019B  b84000         mov ax, 0x40
  F223:019E  8ed8           mov ds, ax
  F223:01A0  b89200         mov ax, 0x92
  F223:01A3  baf2ff         mov dx, 0xfff2
  F223:01A6  ee             out dx, al                             ; port FFF2 v50_refresh = 92
  F223:01A7  b87300         mov ax, 0x73
  F223:01AA  baf4ff         mov dx, 0xfff4
  F223:01AD  ee             out dx, al                             ; port FFF4 v50_wait_memory = 73
  F223:01AE  2bc0           sub ax, ax
  F223:01B0  baedff         mov dx, 0xffed
  F223:01B3  ee             out dx, al                             ; port FFED v50h_register = 00
  F223:01B4  b84400         mov ax, 0x44
  F223:01B7  baf5ff         mov dx, 0xfff5
  F223:01BA  ee             out dx, al                             ; port FFF5 v50_wait_1 = 44
  F223:01BB  b80400         mov ax, 4
  F223:01BE  baf6ff         mov dx, 0xfff6
  F223:01C1  ee             out dx, al                             ; port FFF6 v50_wait_2 = 04
  F223:01C2  b80700         mov ax, 7
  F223:01C5  bafeff         mov dx, 0xfffe
  F223:01C8  ee             out dx, al                             ; port FFFE v50_pins = 07
  F223:01C9  b81000         mov ax, 0x10
  F223:01CC  baf7ff         mov dx, 0xfff7
  F223:01CF  ee             out dx, al                             ; port FFF7 v50h_control = 10
  F223:01D0  b8f800         mov ax, 0xf8
  F223:01D3  bafcff         mov dx, 0xfffc
  F223:01D6  ee             out dx, al                             ; port FFFC v50_inside_at = F8
  F223:01D7  b82000         mov ax, 0x20
  F223:01DA  bafbff         mov dx, 0xfffb
  F223:01DD  ee             out dx, al                             ; port FFFB v50_dma_at = 20
  F223:01DE  2bc0           sub ax, ax
  F223:01E0  bafaff         mov dx, 0xfffa
  F223:01E3  ee             out dx, al                             ; port FFFA v50_interrupt_at = 00
  F223:01E4  b81000         mov ax, 0x10
  F223:01E7  baf8ff         mov dx, 0xfff8
  F223:01EA  ee             out dx, al                             ; port FFF8 v50_serial_at = 10
  F223:01EB  b80800         mov ax, 8
  F223:01EE  baf9ff         mov dx, 0xfff9
  F223:01F1  ee             out dx, al                             ; port FFF9 v50_timer_at = 08
  F223:01F2  b80f00         mov ax, 0xf
  F223:01F5  bafdff         mov dx, 0xfffd
  F223:01F8  ee             out dx, al                             ; port FFFD v50_inside_on = 0F
  F223:01F9  2bc0           sub ax, ax
  F223:01FB  baf0ff         mov dx, 0xfff0
  F223:01FE  ee             out dx, al                             ; port FFF0 v50_timer_clock = 00
  F223:01FF  0e             push cs
  F223:0200  e8c2fe         call serial_init
  F223:0203  e8e7fe         call interrupt_controller_init
  F223:0206  1f             pop ds
  F223:0207  5d             pop bp
  F223:0208  cb             retf 

; ---------------- delay   linear F2439
; busy wait, in units of delay_unit
; called from F26E:00EE, F5D9:004E, F5D9:009F
delay:
  F243:0009  55             push bp
  F243:000A  8bec           mov bp, sp
  F243:000C  51             push cx
  F243:000D  8b4e06         mov cx, word ptr [bp + 6]
loc_F243_0010:
  F243:0010  e81800         call delay_unit
  F243:0013  e2fb           loop loc_F243_0010
  F243:0015  59             pop cx
  F243:0016  5d             pop bp
  F243:0017  cb             retf 

; ---------------- short_delay_unused   linear F2448
; never called
; called from nowhere directly
short_delay_unused:
  F243:0018  55             push bp
  F243:0019  8bec           mov bp, sp
  F243:001B  51             push cx
  F243:001C  8b4e06         mov cx, word ptr [bp + 6]
loc_F243_001F:
  F243:001F  e87901         call short_delay_unit
  F243:0022  e2fb           loop loc_F243_001F
  F243:0024  59             pop cx
  F243:0025  5d             pop bp
  F243:0026  cb             retf 
  F2457  .data e8 71 01 cb                                      .q..

; ---------------- delay_unit   linear F245B
; 316 NOPs, the unit of delay
; called from F243:0010
delay_unit:
  F243:002B  90             nop 
  F243:002C  90             nop 
  F243:002D  90             nop 
  F243:002E  90             nop 
  F243:002F  90             nop 
  F243:0030  90             nop 
  F243:0031  90             nop 
  F243:0032  90             nop 
  F243:0033  90             nop 
  F243:0034  90             nop 
  F243:0035  90             nop 
  F243:0036  90             nop 
  F243:0037  90             nop 
  F243:0038  90             nop 
  F243:0039  90             nop 
  F243:003A  90             nop 
  F243:003B  90             nop 
  F243:003C  90             nop 
  F243:003D  90             nop 
  F243:003E  90             nop 
  F243:003F  90             nop 
  F243:0040  90             nop 
  F243:0041  90             nop 
  F243:0042  90             nop 
  F243:0043  90             nop 
  F243:0044  90             nop 
  F243:0045  90             nop 
  F243:0046  90             nop 
  F243:0047  90             nop 
  F243:0048  90             nop 
  F243:0049  90             nop 
  F243:004A  90             nop 
  F243:004B  90             nop 
  F243:004C  90             nop 
  F243:004D  90             nop 
  F243:004E  90             nop 
  F243:004F  90             nop 
  F243:0050  90             nop 
  F243:0051  90             nop 
  F243:0052  90             nop 
  F243:0053  90             nop 
  F243:0054  90             nop 
  F243:0055  90             nop 
  F243:0056  90             nop 
  F243:0057  90             nop 
  F243:0058  90             nop 
  F243:0059  90             nop 
  F243:005A  90             nop 
  F243:005B  90             nop 
  F243:005C  90             nop 
  F243:005D  90             nop 
  F243:005E  90             nop 
  F243:005F  90             nop 
  F243:0060  90             nop 
  F243:0061  90             nop 
  F243:0062  90             nop 
  F243:0063  90             nop 
  F243:0064  90             nop 
  F243:0065  90             nop 
  F243:0066  90             nop 
  F243:0067  90             nop 
  F243:0068  90             nop 
  F243:0069  90             nop 
  F243:006A  90             nop 
  F243:006B  90             nop 
  F243:006C  90             nop 
  F243:006D  90             nop 
  F243:006E  90             nop 
  F243:006F  90             nop 
  F243:0070  90             nop 
  F243:0071  90             nop 
  F243:0072  90             nop 
  F243:0073  90             nop 
  F243:0074  90             nop 
  F243:0075  90             nop 
  F243:0076  90             nop 
  F243:0077  90             nop 
  F243:0078  90             nop 
  F243:0079  90             nop 
  F243:007A  90             nop 
  F243:007B  90             nop 
  F243:007C  90             nop 
  F243:007D  90             nop 
  F243:007E  90             nop 
  F243:007F  90             nop 
  F243:0080  90             nop 
  F243:0081  90             nop 
  F243:0082  90             nop 
  F243:0083  90             nop 
  F243:0084  90             nop 
  F243:0085  90             nop 
  F243:0086  90             nop 
  F243:0087  90             nop 
  F243:0088  90             nop 
  F243:0089  90             nop 
  F243:008A  90             nop 
  F243:008B  90             nop 
  F243:008C  90             nop 
  F243:008D  90             nop 
  F243:008E  90             nop 
  F243:008F  90             nop 
  F243:0090  90             nop 
  F243:0091  90             nop 
  F243:0092  90             nop 
  F243:0093  90             nop 
  F243:0094  90             nop 
  F243:0095  90             nop 
  F243:0096  90             nop 
  F243:0097  90             nop 
  F243:0098  90             nop 
  F243:0099  90             nop 
  F243:009A  90             nop 
  F243:009B  90             nop 
  F243:009C  90             nop 
  F243:009D  90             nop 
  F243:009E  90             nop 
  F243:009F  90             nop 
  F243:00A0  90             nop 
  F243:00A1  90             nop 
  F243:00A2  90             nop 
  F243:00A3  90             nop 
  F243:00A4  90             nop 
  F243:00A5  90             nop 
  F243:00A6  90             nop 
  F243:00A7  90             nop 
  F243:00A8  90             nop 
  F243:00A9  90             nop 
  F243:00AA  90             nop 
  F243:00AB  90             nop 
  F243:00AC  90             nop 
  F243:00AD  90             nop 
  F243:00AE  90             nop 
  F243:00AF  90             nop 
  F243:00B0  90             nop 
  F243:00B1  90             nop 
  F243:00B2  90             nop 
  F243:00B3  90             nop 
  F243:00B4  90             nop 
  F243:00B5  90             nop 
  F243:00B6  90             nop 
  F243:00B7  90             nop 
  F243:00B8  90             nop 
  F243:00B9  90             nop 
  F243:00BA  90             nop 
  F243:00BB  90             nop 
  F243:00BC  90             nop 
  F243:00BD  90             nop 
  F243:00BE  90             nop 
  F243:00BF  90             nop 
  F243:00C0  90             nop 
  F243:00C1  90             nop 
  F243:00C2  90             nop 
  F243:00C3  90             nop 
  F243:00C4  90             nop 
  F243:00C5  90             nop 
  F243:00C6  90             nop 
  F243:00C7  90             nop 
  F243:00C8  90             nop 
  F243:00C9  90             nop 
  F243:00CA  90             nop 
  F243:00CB  90             nop 
  F243:00CC  90             nop 
  F243:00CD  90             nop 
  F243:00CE  90             nop 
  F243:00CF  90             nop 
  F243:00D0  90             nop 
  F243:00D1  90             nop 
  F243:00D2  90             nop 
  F243:00D3  90             nop 
  F243:00D4  90             nop 
  F243:00D5  90             nop 
  F243:00D6  90             nop 
  F243:00D7  90             nop 
  F243:00D8  90             nop 
  F243:00D9  90             nop 
  F243:00DA  90             nop 
  F243:00DB  90             nop 
  F243:00DC  90             nop 
  F243:00DD  90             nop 
  F243:00DE  90             nop 
  F243:00DF  90             nop 
  F243:00E0  90             nop 
  F243:00E1  90             nop 
  F243:00E2  90             nop 
  F243:00E3  90             nop 
  F243:00E4  90             nop 
  F243:00E5  90             nop 
  F243:00E6  90             nop 
  F243:00E7  90             nop 
  F243:00E8  90             nop 
  F243:00E9  90             nop 
  F243:00EA  90             nop 
  F243:00EB  90             nop 
  F243:00EC  90             nop 
  F243:00ED  90             nop 
  F243:00EE  90             nop 
  F243:00EF  90             nop 
  F243:00F0  90             nop 
  F243:00F1  90             nop 
  F243:00F2  90             nop 
  F243:00F3  90             nop 
  F243:00F4  90             nop 
  F243:00F5  90             nop 
  F243:00F6  90             nop 
  F243:00F7  90             nop 
  F243:00F8  90             nop 
  F243:00F9  90             nop 
  F243:00FA  90             nop 
  F243:00FB  90             nop 
  F243:00FC  90             nop 
  F243:00FD  90             nop 
  F243:00FE  90             nop 
  F243:00FF  90             nop 
  F243:0100  90             nop 
  F243:0101  90             nop 
  F243:0102  90             nop 
  F243:0103  90             nop 
  F243:0104  90             nop 
  F243:0105  90             nop 
  F243:0106  90             nop 
  F243:0107  90             nop 
  F243:0108  90             nop 
  F243:0109  90             nop 
  F243:010A  90             nop 
  F243:010B  90             nop 
  F243:010C  90             nop 
  F243:010D  90             nop 
  F243:010E  90             nop 
  F243:010F  90             nop 
  F243:0110  90             nop 
  F243:0111  90             nop 
  F243:0112  90             nop 
  F243:0113  90             nop 
  F243:0114  90             nop 
  F243:0115  90             nop 
  F243:0116  90             nop 
  F243:0117  90             nop 
  F243:0118  90             nop 
  F243:0119  90             nop 
  F243:011A  90             nop 
  F243:011B  90             nop 
  F243:011C  90             nop 
  F243:011D  90             nop 
  F243:011E  90             nop 
  F243:011F  90             nop 
  F243:0120  90             nop 
  F243:0121  90             nop 
  F243:0122  90             nop 
  F243:0123  90             nop 
  F243:0124  90             nop 
  F243:0125  90             nop 
  F243:0126  90             nop 
  F243:0127  90             nop 
  F243:0128  90             nop 
  F243:0129  90             nop 
  F243:012A  90             nop 
  F243:012B  90             nop 
  F243:012C  90             nop 
  F243:012D  90             nop 
  F243:012E  90             nop 
  F243:012F  90             nop 
  F243:0130  90             nop 
  F243:0131  90             nop 
  F243:0132  90             nop 
  F243:0133  90             nop 
  F243:0134  90             nop 
  F243:0135  90             nop 
  F243:0136  90             nop 
  F243:0137  90             nop 
  F243:0138  90             nop 
  F243:0139  90             nop 
  F243:013A  90             nop 
  F243:013B  90             nop 
  F243:013C  90             nop 
  F243:013D  90             nop 
  F243:013E  90             nop 
  F243:013F  90             nop 
  F243:0140  90             nop 
  F243:0141  90             nop 
  F243:0142  90             nop 
  F243:0143  90             nop 
  F243:0144  90             nop 
  F243:0145  90             nop 
  F243:0146  90             nop 
  F243:0147  90             nop 
  F243:0148  90             nop 
  F243:0149  90             nop 
  F243:014A  90             nop 
  F243:014B  90             nop 
  F243:014C  90             nop 
  F243:014D  90             nop 
  F243:014E  90             nop 
  F243:014F  90             nop 
  F243:0150  90             nop 
  F243:0151  90             nop 
  F243:0152  90             nop 
  F243:0153  90             nop 
  F243:0154  90             nop 
  F243:0155  90             nop 
  F243:0156  90             nop 
  F243:0157  90             nop 
  F243:0158  90             nop 
  F243:0159  90             nop 
  F243:015A  90             nop 
  F243:015B  90             nop 
  F243:015C  90             nop 
  F243:015D  90             nop 
  F243:015E  90             nop 
  F243:015F  90             nop 
  F243:0160  90             nop 
  F243:0161  90             nop 
  F243:0162  90             nop 
  F243:0163  90             nop 
  F243:0164  90             nop 
  F243:0165  90             nop 
  F243:0166  90             nop 
  F243:0167  c3             ret 
  F2598  .data 9a 09 00 43 f2 9a 09 00 43 f2 9a 09 00 43 f2 9a  ...C....C....C..
  F25A8  .data 09 00 43 f2 9a 09 00 43 f2 9a 09 00 43 f2 9a 09  ..C....C....C...
  F25B8  .data 00 43 f2 9a 09 00 43 f2 9a 09 00 43 f2 9a 09 00  .C....C....C....
  F25C8  .data 43 f2 c3                                         C..

; ---------------- short_delay_unit   linear F25CB
; 15 NOPs, only from short_delay_unused
; called from F243:001F
short_delay_unit:
  F243:019B  90             nop 
  F243:019C  90             nop 
  F243:019D  90             nop 
  F243:019E  90             nop 
  F243:019F  90             nop 
  F243:01A0  90             nop 
  F243:01A1  90             nop 
  F243:01A2  90             nop 
  F243:01A3  90             nop 
  F243:01A4  90             nop 
  F243:01A5  90             nop 
  F243:01A6  90             nop 
  F243:01A7  90             nop 
  F243:01A8  90             nop 
  F243:01A9  90             nop 
  F243:01AA  c3             ret 

; ---------------- isr_F8_tick   linear F25DB
; interrupt F8, every 5 ms
; called from nowhere directly
isr_F8_tick:
  F243:01AB  55             push bp
  F243:01AC  8bec           mov bp, sp
  F243:01AE  50             push ax
  F243:01AF  53             push bx
  F243:01B0  51             push cx
  F243:01B1  52             push dx
  F243:01B2  06             push es
  F243:01B3  1e             push ds
  F243:01B4  b84000         mov ax, 0x40
  F243:01B7  8ed8           mov ds, ax
  F243:01B9  9ad52000f0     lcall tick_5ms
  F243:01BE  b82000         mov ax, 0x20
  F243:01C1  ba00f8         mov dx, 0xf800
  F243:01C4  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:01C5  1f             pop ds
  F243:01C6  07             pop es
  F243:01C7  5a             pop dx
  F243:01C8  59             pop cx
  F243:01C9  5b             pop bx
  F243:01CA  58             pop ax
  F243:01CB  5d             pop bp
  F243:01CC  cf             iret 

; ---------------- isr_unused_0   linear F25FD
; Never used
; called from nowhere directly
isr_unused_0:
  F243:01CD  55             push bp
  F243:01CE  8bec           mov bp, sp
  F243:01D0  50             push ax
  F243:01D1  52             push dx
  F243:01D2  1e             push ds
  F243:01D3  b84000         mov ax, 0x40
  F243:01D6  8ed8           mov ds, ax
  F243:01D8  b82000         mov ax, 0x20
  F243:01DB  ba00f8         mov dx, 0xf800
  F243:01DE  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:01DF  1f             pop ds
  F243:01E0  5a             pop dx
  F243:01E1  58             pop ax
  F243:01E2  5d             pop bp
  F243:01E3  cf             iret 

; ---------------- isr_unused_1   linear F2614
; never used
; called from nowhere directly
isr_unused_1:
  F243:01E4  55             push bp
  F243:01E5  8bec           mov bp, sp
  F243:01E7  50             push ax
  F243:01E8  52             push dx
  F243:01E9  1e             push ds
  F243:01EA  b84000         mov ax, 0x40
  F243:01ED  8ed8           mov ds, ax
  F243:01EF  b82000         mov ax, 0x20
  F243:01F2  ba00f8         mov dx, 0xf800
  F243:01F5  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:01F6  1f             pop ds
  F243:01F7  5a             pop dx
  F243:01F8  58             pop ax
  F243:01F9  5d             pop bp
  F243:01FA  cf             iret 

; ---------------- isr_mask_int3_unused   linear F262B
; never used. Would switch interrupt 3 off
; called from nowhere directly
isr_mask_int3_unused:
  F243:01FB  55             push bp
  F243:01FC  8bec           mov bp, sp
  F243:01FE  50             push ax
  F243:01FF  52             push dx
  F243:0200  1e             push ds
  F243:0201  b84000         mov ax, 0x40
  F243:0204  8ed8           mov ds, ax
  F243:0206  ba02f8         mov dx, 0xf802
  F243:0209  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F243:020A  0c08           or al, 8
  F243:020C  ba02f8         mov dx, 0xf802
  F243:020F  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F243:0210  b82000         mov ax, 0x20
  F243:0213  ba00f8         mov dx, 0xf800
  F243:0216  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:0217  ba02f8         mov dx, 0xf802
  F243:021A  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F243:021B  0c08           or al, 8
  F243:021D  ba02f8         mov dx, 0xf802
  F243:0220  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F243:0221  1f             pop ds
  F243:0222  5a             pop dx
  F243:0223  58             pop ax
  F243:0224  5d             pop bp
  F243:0225  cf             iret 

; ---------------- isr_unused_2   linear F2656
; never used
; called from nowhere directly
isr_unused_2:
  F243:0226  55             push bp
  F243:0227  8bec           mov bp, sp
  F243:0229  50             push ax
  F243:022A  52             push dx
  F243:022B  1e             push ds
  F243:022C  b84000         mov ax, 0x40
  F243:022F  8ed8           mov ds, ax
  F243:0231  b82000         mov ax, 0x20
  F243:0234  ba00f8         mov dx, 0xf800
  F243:0237  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:0238  1f             pop ds
  F243:0239  5a             pop dx
  F243:023A  58             pop ax
  F243:023B  5d             pop bp
  F243:023C  cf             iret 

; ---------------- isr_FD_scsi   linear F266D
; interrupt FD, SCSI chip
; called from nowhere directly
isr_FD_scsi:
  F243:023D  55             push bp
  F243:023E  8bec           mov bp, sp
  F243:0240  50             push ax
  F243:0241  53             push bx
  F243:0242  51             push cx
  F243:0243  52             push dx
  F243:0244  06             push es
  F243:0245  1e             push ds
  F243:0246  b84000         mov ax, 0x40
  F243:0249  8ed8           mov ds, ax
  F243:024B  9a2f016ef2     lcall scsi_interrupt
  F243:0250  b82000         mov ax, 0x20
  F243:0253  ba00f8         mov dx, 0xf800
  F243:0256  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:0257  1f             pop ds
  F243:0258  07             pop es
  F243:0259  5a             pop dx
  F243:025A  59             pop cx
  F243:025B  5b             pop bx
  F243:025C  58             pop ax
  F243:025D  5d             pop bp
  F243:025E  cf             iret 

; ---------------- isr_unused_3   linear F268F
; never used
; called from nowhere directly
isr_unused_3:
  F243:025F  55             push bp
  F243:0260  8bec           mov bp, sp
  F243:0262  50             push ax
  F243:0263  52             push dx
  F243:0264  1e             push ds
  F243:0265  b84000         mov ax, 0x40
  F243:0268  8ed8           mov ds, ax
  F243:026A  b82000         mov ax, 0x20
  F243:026D  ba00f8         mov dx, 0xf800
  F243:0270  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:0271  1f             pop ds
  F243:0272  5a             pop dx
  F243:0273  58             pop ax
  F243:0274  5d             pop bp
  F243:0275  cf             iret 

; ---------------- isr_FF_frame_end   linear F26A6
; interrupt FF, end of a frame: sets register D0, so that the PC sees the freeze
; called from nowhere directly
isr_FF_frame_end:
  F243:0276  55             push bp
  F243:0277  8bec           mov bp, sp
  F243:0279  50             push ax
  F243:027A  53             push bx
  F243:027B  51             push cx
  F243:027C  52             push dx
  F243:027D  06             push es
  F243:027E  1e             push ds
  F243:027F  b84000         mov ax, 0x40
  F243:0282  8ed8           mov ds, ax
  F243:0284  9ae52cb8f2     lcall set_reg_D0_V_BLK
  F243:0289  9ab631b8f2     lcall mark_something_new
  F243:028E  b82000         mov ax, 0x20
  F243:0291  ba00f8         mov dx, 0xf800
  F243:0294  ee             out dx, al                             ; port F800 v50_interrupt_control = 20
  F243:0295  1f             pop ds
  F243:0296  07             pop es
  F243:0297  5a             pop dx
  F243:0298  59             pop cx
  F243:0299  5b             pop bx
  F243:029A  58             pop ax
  F243:029B  5d             pop bp
  F243:029C  cf             iret 

; ---------------- empty_unused_1   linear F26CD
; never used
; called from nowhere directly
empty_unused_1:
  F243:029D  55             push bp
  F243:029E  8bec           mov bp, sp
  F243:02A0  50             push ax
  F243:02A1  1e             push ds
  F243:02A2  b84000         mov ax, 0x40
  F243:02A5  8ed8           mov ds, ax
  F243:02A7  1f             pop ds
  F243:02A8  58             pop ax
  F243:02A9  5d             pop bp
  F243:02AA  cf             iret 

; ---------------- empty_unused_2   linear F26DB
; never used
; called from nowhere directly
empty_unused_2:
  F243:02AB  55             push bp
  F243:02AC  8bec           mov bp, sp
  F243:02AE  50             push ax
  F243:02AF  1e             push ds
  F243:02B0  b84000         mov ax, 0x40
  F243:02B3  8ed8           mov ds, ax
  F243:02B5  1f             pop ds
  F243:02B6  58             pop ax
  F243:02B7  5d             pop bp
  F243:02B8  cf             iret 

; ---------------- scsi_init   linear F26E9
; SCSI chip: own address from port 200, clock, start
; called from F8BA:0339
scsi_init:
  F26E:0009  55             push bp
  F26E:000A  8bec           mov bp, sp
  F26E:000C  4c             dec sp
  F26E:000D  4c             dec sp
  F26E:000E  1e             push ds
  F26E:000F  b84000         mov ax, 0x40
  F26E:0012  8ed8           mov ds, ax
  F26E:0014  2bdb           sub bx, bx
  F26E:0016  8ec3           mov es, bx
  F26E:0018  bbf403         mov bx, 0x3f4
  F26E:001B  26c7079d00     mov word ptr es:[bx], 0x9d
  F26E:0020  26c747025df2   mov word ptr es:[bx + 2], 0xf25d
  F26E:0026  b80300         mov ax, 3
  F26E:0029  ba20f8         mov dx, 0xf820
  F26E:002C  ee             out dx, al                             ; port F820 v50_dma_init = 03
  F26E:002D  b80100         mov ax, 1
  F26E:0030  ba28f8         mov dx, 0xf828
  F26E:0033  ef             out dx, ax                             ; port F828 v50_dma_control = 01
  F26E:0034  2bc0           sub ax, ax
  F26E:0036  ba2001         mov dx, 0x120
  F26E:0039  ee             out dx, al                             ; port 0120 scsi_own_number = 00
  F26E:003A  2bc0           sub ax, ax
  F26E:003C  ba2401         mov dx, 0x124
  F26E:003F  ee             out dx, al                             ; port 0124 scsi_command = 00
  F26E:0040  2bc0           sub ax, ax
  F26E:0042  ba3001         mov dx, 0x130
  F26E:0045  ee             out dx, al                             ; port 0130 scsi_phase = 00
  F26E:0046  2bc0           sub ax, ax
  F26E:0048  ba3801         mov dx, 0x138
  F26E:004B  ee             out dx, al                             ; port 0138 scsi_count_high = 00
  F26E:004C  2bc0           sub ax, ax
  F26E:004E  ba3a01         mov dx, 0x13a
  F26E:0051  ee             out dx, al                             ; port 013A scsi_count_middle = 00
  F26E:0052  2bc0           sub ax, ax
  F26E:0054  ba3c01         mov dx, 0x13c
  F26E:0057  ee             out dx, al                             ; port 013C scsi_count_low = 00
  F26E:0058  2bc0           sub ax, ax
  F26E:005A  ba3601         mov dx, 0x136
  F26E:005D  ee             out dx, al                             ; port 0136 scsi_temp = 00
  F26E:005E  b88000         mov ax, 0x80
  F26E:0061  ba2201         mov dx, 0x122
  F26E:0064  ee             out dx, al                             ; port 0122 scsi_control = 80
  F26E:0065  b81700         mov ax, 0x17
  F26E:0068  ba2201         mov dx, 0x122
  F26E:006B  ee             out dx, al                             ; port 0122 scsi_control = 17
  F26E:006C  c746fe0000     mov word ptr [bp - 2], 0
  F26E:0071  eb03           jmp loc_F26E_0076
loc_F26E_0073:
  F26E:0073  ff46fe         inc word ptr [bp - 2]
loc_F26E_0076:
  F26E:0076  837efe10       cmp word ptr [bp - 2], 0x10
  F26E:007A  7cf7           jl loc_F26E_0073
  F26E:007C  b81000         mov ax, 0x10
  F26E:007F  ba2401         mov dx, 0x124
  F26E:0082  ee             out dx, al                             ; port 0124 scsi_command = 10
  F26E:0083  2bc0           sub ax, ax
  F26E:0085  ba2401         mov dx, 0x124
  F26E:0088  ee             out dx, al                             ; port 0124 scsi_command = 00
  F26E:0089  ba0002         mov dx, 0x200
  F26E:008C  ec             in al, dx                              ; port 0200 scsi_address_switch
  F26E:008D  f6d0           not al
  F26E:008F  ba2001         mov dx, 0x120
  F26E:0092  ee             out dx, al                             ; port 0120 scsi_own_number
  F26E:0093  ba02f8         mov dx, 0xf802
  F26E:0096  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F26E:0097  24df           and al, 0xdf
  F26E:0099  ba02f8         mov dx, 0xf802
  F26E:009C  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F26E:009D  1f             pop ds
  F26E:009E  8be5           mov sp, bp
  F26E:00A0  5d             pop bp
  F26E:00A1  cb             retf 

; ---------------- scsi_serve   linear F2782
; main loop: runs a command that has arrived
; called from F000:21CE
scsi_serve:
  F26E:00A2  55             push bp
  F26E:00A3  8bec           mov bp, sp
  F26E:00A5  83ec0a         sub sp, 0xa
  F26E:00A8  1e             push ds
  F26E:00A9  b84000         mov ax, 0x40
  F26E:00AC  8ed8           mov ds, ax
  F26E:00AE  56             push si
  F26E:00AF  57             push di
  F26E:00B0  0e             push cs
  F26E:00B1  e86c00         call scsi_is_selected
  F26E:00B4  0ac0           or al, al
  F26E:00B6  743e           je loc_F26E_00F6
  F26E:00B8  1e             push ds
  F26E:00B9  8d46f6         lea ax, [bp - 0xa]
  F26E:00BC  50             push ax
  F26E:00BD  0e             push cs
  F26E:00BE  e8ac00         call scsi_get_command
  F26E:00C1  83c404         add sp, 4
  F26E:00C4  83ec0a         sub sp, 0xa
  F26E:00C7  8bfc           mov di, sp
  F26E:00C9  8d46f6         lea ax, [bp - 0xa]
  F26E:00CC  8bf0           mov si, ax
  F26E:00CE  16             push ss
  F26E:00CF  07             pop es
  F26E:00D0  a5             movsw word ptr es:[di], word ptr [si]
  F26E:00D1  a5             movsw word ptr es:[di], word ptr [si]
  F26E:00D2  a5             movsw word ptr es:[di], word ptr [si]
  F26E:00D3  a5             movsw word ptr es:[di], word ptr [si]
  F26E:00D4  a5             movsw word ptr es:[di], word ptr [si]
  F26E:00D5  9a8601b8f2     lcall scsi_dispatch
  F26E:00DA  0e             push cs
  F26E:00DB  e8b901         call scsi_send_status
  F26E:00DE  0e             push cs
  F26E:00DF  e80702         call scsi_send_message
  F26E:00E2  0e             push cs
  F26E:00E3  e82900         call scsi_clear_selected
  F26E:00E6  0e             push cs
  F26E:00E7  e89b01         call scsi_bus_free
  F26E:00EA  b80900         mov ax, 9
  F26E:00ED  50             push ax
  F26E:00EE  9a090043f2     lcall delay
  F26E:00F3  83c40c         add sp, 0xc
loc_F26E_00F6:
  F26E:00F6  5f             pop di
  F26E:00F7  5e             pop si
  F26E:00F8  1f             pop ds
  F26E:00F9  8be5           mov sp, bp
  F26E:00FB  5d             pop bp
  F26E:00FC  cb             retf 

; ---------------- scsi_set_selected   linear F27DD
; Notes that the PC has selected the board
; called from F26E:014D
scsi_set_selected:
  F26E:00FD  55             push bp
  F26E:00FE  8bec           mov bp, sp
  F26E:0100  1e             push ds
  F26E:0101  b84000         mov ax, 0x40
  F26E:0104  8ed8           mov ds, ax
  F26E:0106  8a4606         mov al, byte ptr [bp + 6]
  F26E:0109  a28400         mov byte ptr [0x84], al                ; scsi_command_waiting
  F26E:010C  1f             pop ds
  F26E:010D  5d             pop bp
  F26E:010E  cb             retf 

; ---------------- scsi_clear_selected   linear F27EF
; command done
; called from F26E:00E3
scsi_clear_selected:
  F26E:010F  55             push bp
  F26E:0110  8bec           mov bp, sp
  F26E:0112  1e             push ds
  F26E:0113  b84000         mov ax, 0x40
  F26E:0116  8ed8           mov ds, ax
  F26E:0118  c606840000     mov byte ptr [0x84], 0                 ; scsi_command_waiting
  F26E:011D  1f             pop ds
  F26E:011E  5d             pop bp
  F26E:011F  cb             retf 

; ---------------- scsi_is_selected   linear F2800
; 1 = a command waits
; called from F26E:00B1
scsi_is_selected:
  F26E:0120  55             push bp
  F26E:0121  8bec           mov bp, sp
  F26E:0123  1e             push ds
  F26E:0124  b84000         mov ax, 0x40
  F26E:0127  8ed8           mov ds, ax
  F26E:0129  a08400         mov al, byte ptr [0x84]                ; scsi_command_waiting
  F26E:012C  1f             pop ds
  F26E:012D  5d             pop bp
  F26E:012E  cb             retf 

; ---------------- scsi_interrupt   linear F280F
; SCSI interrupt: remembers a selection, and waits for the end of a bus reset
; called from F243:024B
scsi_interrupt:
  F26E:012F  55             push bp
  F26E:0130  8bec           mov bp, sp
  F26E:0132  1e             push ds
  F26E:0133  b84000         mov ax, 0x40
  F26E:0136  8ed8           mov ds, ax
  F26E:0138  ba2801         mov dx, 0x128
  F26E:013B  ec             in al, dx                              ; port 0128 scsi_interrupt_status
  F26E:013C  a880           test al, 0x80
  F26E:013E  7412           je loc_F26E_0152
  F26E:0140  ba2801         mov dx, 0x128
  F26E:0143  ec             in al, dx                              ; port 0128 scsi_interrupt_status
  F26E:0144  ba2801         mov dx, 0x128
  F26E:0147  ee             out dx, al                             ; port 0128 scsi_interrupt_status
  F26E:0148  b80100         mov ax, 1
  F26E:014B  50             push ax
  F26E:014C  0e             push cs
  F26E:014D  e8adff         call scsi_set_selected
  F26E:0150  44             inc sp
  F26E:0151  44             inc sp
loc_F26E_0152:
  F26E:0152  ba2801         mov dx, 0x128
  F26E:0155  ec             in al, dx                              ; port 0128 scsi_interrupt_status
  F26E:0156  a801           test al, 1
  F26E:0158  7410           je loc_F26E_016A
loc_F26E_015A:
  F26E:015A  ba2c01         mov dx, 0x12c
  F26E:015D  ec             in al, dx                              ; port 012C scsi_state
  F26E:015E  a808           test al, 8
  F26E:0160  75f8           jne loc_F26E_015A
  F26E:0162  ba2801         mov dx, 0x128
  F26E:0165  ec             in al, dx                              ; port 0128 scsi_interrupt_status
  F26E:0166  ba2801         mov dx, 0x128
  F26E:0169  ee             out dx, al                             ; port 0128 scsi_interrupt_status
loc_F26E_016A:
  F26E:016A  1f             pop ds
  F26E:016B  5d             pop bp
  F26E:016C  cb             retf 

; ---------------- scsi_get_command   linear F284D
; the message and the 6 or 10 command bytes, one by one with REQ and ACK by hand. No time limit
; called from F26E:00BE
scsi_get_command:
  F26E:016D  55             push bp
  F26E:016E  8bec           mov bp, sp
  F26E:0170  83ec0c         sub sp, 0xc
  F26E:0173  1e             push ds
  F26E:0174  b84000         mov ax, 0x40
  F26E:0177  8ed8           mov ds, ax
  F26E:0179  56             push si
  F26E:017A  57             push di
  F26E:017B  ba2a01         mov dx, 0x12a
  F26E:017E  ec             in al, dx                              ; port 012A scsi_lines
  F26E:017F  a820           test al, 0x20
  F26E:0181  7429           je loc_F26E_01AC
  F26E:0183  b80600         mov ax, 6
  F26E:0186  ba3001         mov dx, 0x130
  F26E:0189  ee             out dx, al                             ; port 0130 scsi_phase = 06
  F26E:018A  b8e000         mov ax, 0xe0
  F26E:018D  ba2401         mov dx, 0x124
  F26E:0190  ee             out dx, al                             ; port 0124 scsi_command = E0
loc_F26E_0191:
  F26E:0191  ba2a01         mov dx, 0x12a
  F26E:0194  ec             in al, dx                              ; port 012A scsi_lines
  F26E:0195  a840           test al, 0x40
  F26E:0197  74f8           je loc_F26E_0191
  F26E:0199  ba3601         mov dx, 0x136
  F26E:019C  ec             in al, dx                              ; port 0136 scsi_temp
  F26E:019D  b8c000         mov ax, 0xc0
  F26E:01A0  ba2401         mov dx, 0x124
  F26E:01A3  ee             out dx, al                             ; port 0124 scsi_command = C0
loc_F26E_01A4:
  F26E:01A4  ba2a01         mov dx, 0x12a
  F26E:01A7  ec             in al, dx                              ; port 012A scsi_lines
  F26E:01A8  a840           test al, 0x40
  F26E:01AA  75f8           jne loc_F26E_01A4
loc_F26E_01AC:
  F26E:01AC  b80200         mov ax, 2
  F26E:01AF  ba3001         mov dx, 0x130
  F26E:01B2  ee             out dx, al                             ; port 0130 scsi_phase = 02
  F26E:01B3  c746f40000     mov word ptr [bp - 0xc], 0
  F26E:01B8  eb2c           jmp loc_F26E_01E6
loc_F26E_01BA:
  F26E:01BA  b8e000         mov ax, 0xe0
  F26E:01BD  ba2401         mov dx, 0x124
  F26E:01C0  ee             out dx, al                             ; port 0124 scsi_command = E0
loc_F26E_01C1:
  F26E:01C1  ba2a01         mov dx, 0x12a
  F26E:01C4  ec             in al, dx                              ; port 012A scsi_lines
  F26E:01C5  a840           test al, 0x40
  F26E:01C7  74f8           je loc_F26E_01C1
  F26E:01C9  ba3601         mov dx, 0x136
  F26E:01CC  ec             in al, dx                              ; port 0136 scsi_temp
  F26E:01CD  8b5ef4         mov bx, word ptr [bp - 0xc]
  F26E:01D0  8887aa14       mov byte ptr [bx + 0x14aa], al         ; scsi_command
  F26E:01D4  b8c000         mov ax, 0xc0
  F26E:01D7  ba2401         mov dx, 0x124
  F26E:01DA  ee             out dx, al                             ; port 0124 scsi_command = C0
loc_F26E_01DB:
  F26E:01DB  ba2a01         mov dx, 0x12a
  F26E:01DE  ec             in al, dx                              ; port 012A scsi_lines
  F26E:01DF  a840           test al, 0x40
  F26E:01E1  75f8           jne loc_F26E_01DB
  F26E:01E3  ff46f4         inc word ptr [bp - 0xc]
loc_F26E_01E6:
  F26E:01E6  837ef406       cmp word ptr [bp - 0xc], 6
  F26E:01EA  7cce           jl loc_F26E_01BA
  F26E:01EC  a0aa14         mov al, byte ptr [0x14aa]              ; scsi_command
  F26E:01EF  25e000         and ax, 0xe0
  F26E:01F2  3de000         cmp ax, 0xe0
  F26E:01F5  7539           jne loc_F26E_0230
  F26E:01F7  c746f40600     mov word ptr [bp - 0xc], 6
  F26E:01FC  eb2c           jmp loc_F26E_022A
loc_F26E_01FE:
  F26E:01FE  b8e000         mov ax, 0xe0
  F26E:0201  ba2401         mov dx, 0x124
  F26E:0204  ee             out dx, al                             ; port 0124 scsi_command = E0
loc_F26E_0205:
  F26E:0205  ba2a01         mov dx, 0x12a
  F26E:0208  ec             in al, dx                              ; port 012A scsi_lines
  F26E:0209  a840           test al, 0x40
  F26E:020B  74f8           je loc_F26E_0205
  F26E:020D  ba3601         mov dx, 0x136
  F26E:0210  ec             in al, dx                              ; port 0136 scsi_temp
  F26E:0211  8b5ef4         mov bx, word ptr [bp - 0xc]
  F26E:0214  8887aa14       mov byte ptr [bx + 0x14aa], al         ; scsi_command
  F26E:0218  b8c000         mov ax, 0xc0
  F26E:021B  ba2401         mov dx, 0x124
  F26E:021E  ee             out dx, al                             ; port 0124 scsi_command = C0
loc_F26E_021F:
  F26E:021F  ba2a01         mov dx, 0x12a
  F26E:0222  ec             in al, dx                              ; port 012A scsi_lines
  F26E:0223  a840           test al, 0x40
  F26E:0225  75f8           jne loc_F26E_021F
  F26E:0227  ff46f4         inc word ptr [bp - 0xc]
loc_F26E_022A:
  F26E:022A  837ef40a       cmp word ptr [bp - 0xc], 0xa
  F26E:022E  7cce           jl loc_F26E_01FE
loc_F26E_0230:
  F26E:0230  a0aa14         mov al, byte ptr [0x14aa]              ; scsi_command
  F26E:0233  8846f6         mov byte ptr [bp - 0xa], al
  F26E:0236  a0ab14         mov al, byte ptr [0x14ab]
  F26E:0239  8846f7         mov byte ptr [bp - 9], al
  F26E:023C  a0ac14         mov al, byte ptr [0x14ac]
  F26E:023F  8846f8         mov byte ptr [bp - 8], al
  F26E:0242  a0ad14         mov al, byte ptr [0x14ad]
  F26E:0245  8846f9         mov byte ptr [bp - 7], al
  F26E:0248  a0ae14         mov al, byte ptr [0x14ae]
  F26E:024B  8846fa         mov byte ptr [bp - 6], al
  F26E:024E  a0af14         mov al, byte ptr [0x14af]
  F26E:0251  8846fb         mov byte ptr [bp - 5], al
  F26E:0254  a0b014         mov al, byte ptr [0x14b0]
  F26E:0257  8846fc         mov byte ptr [bp - 4], al
  F26E:025A  a0b114         mov al, byte ptr [0x14b1]
  F26E:025D  8846fd         mov byte ptr [bp - 3], al
  F26E:0260  a0b214         mov al, byte ptr [0x14b2]
  F26E:0263  8846fe         mov byte ptr [bp - 2], al
  F26E:0266  a0b314         mov al, byte ptr [0x14b3]
  F26E:0269  8846ff         mov byte ptr [bp - 1], al
  F26E:026C  8d46f6         lea ax, [bp - 0xa]
  F26E:026F  96             xchg si, ax
  F26E:0270  8b4606         mov ax, word ptr [bp + 6]
  F26E:0273  8b5608         mov dx, word ptr [bp + 8]
  F26E:0276  97             xchg di, ax
  F26E:0277  8ec2           mov es, dx
  F26E:0279  a5             movsw word ptr es:[di], word ptr [si]
  F26E:027A  a5             movsw word ptr es:[di], word ptr [si]
  F26E:027B  a5             movsw word ptr es:[di], word ptr [si]
  F26E:027C  a5             movsw word ptr es:[di], word ptr [si]
  F26E:027D  a5             movsw word ptr es:[di], word ptr [si]
  F26E:027E  5f             pop di
  F26E:027F  5e             pop si
  F26E:0280  1f             pop ds
  F26E:0281  8be5           mov sp, bp
  F26E:0283  5d             pop bp
  F26E:0284  cb             retf 

; ---------------- scsi_bus_free   linear F2965
; Lets all SCSI lines go
; called from F26E:00E7
scsi_bus_free:
  F26E:0285  55             push bp
  F26E:0286  8bec           mov bp, sp
  F26E:0288  1e             push ds
  F26E:0289  b84000         mov ax, 0x40
  F26E:028C  8ed8           mov ds, ax
  F26E:028E  2bc0           sub ax, ax
  F26E:0290  ba2401         mov dx, 0x124
  F26E:0293  ee             out dx, al                             ; port 0124 scsi_command = 00
  F26E:0294  1f             pop ds
  F26E:0295  5d             pop bp
  F26E:0296  cb             retf 

; ---------------- scsi_send_status   linear F2977
; Status phase: sends the status byte
; called from F26E:00DB
scsi_send_status:
  F26E:0297  55             push bp
  F26E:0298  8bec           mov bp, sp
  F26E:029A  1e             push ds
  F26E:029B  b84000         mov ax, 0x40
  F26E:029E  8ed8           mov ds, ax
  F26E:02A0  b80300         mov ax, 3
  F26E:02A3  ba3001         mov dx, 0x130
  F26E:02A6  ee             out dx, al                             ; port 0130 scsi_phase = 03
loc_F26E_02A7:
  F26E:02A7  ba2a01         mov dx, 0x12a
  F26E:02AA  ec             in al, dx                              ; port 012A scsi_lines
  F26E:02AB  3c0b           cmp al, 0xb
  F26E:02AD  75f8           jne loc_F26E_02A7
  F26E:02AF  a08500         mov al, byte ptr [0x85]                ; scsi_status_byte
  F26E:02B2  ba3601         mov dx, 0x136
  F26E:02B5  ee             out dx, al                             ; port 0136 scsi_temp
  F26E:02B6  b8e000         mov ax, 0xe0
  F26E:02B9  ba2401         mov dx, 0x124
  F26E:02BC  ee             out dx, al                             ; port 0124 scsi_command = E0
loc_F26E_02BD:
  F26E:02BD  ba2a01         mov dx, 0x12a
  F26E:02C0  ec             in al, dx                              ; port 012A scsi_lines
  F26E:02C1  a840           test al, 0x40
  F26E:02C3  74f8           je loc_F26E_02BD
  F26E:02C5  b8c000         mov ax, 0xc0
  F26E:02C8  ba2401         mov dx, 0x124
  F26E:02CB  ee             out dx, al                             ; port 0124 scsi_command = C0
loc_F26E_02CC:
  F26E:02CC  ba2a01         mov dx, 0x12a
  F26E:02CF  ec             in al, dx                              ; port 012A scsi_lines
  F26E:02D0  a840           test al, 0x40
  F26E:02D2  75f8           jne loc_F26E_02CC
  F26E:02D4  1f             pop ds
  F26E:02D5  5d             pop bp
  F26E:02D6  cb             retf 

; ---------------- scsi_set_status   linear F29B7
; 0 good, 2 check condition
; called from F2B8:044C, F2B8:05BF, F2B8:0686, F2B8:07FA, F2B8:096E, F2B8:09DE, F2B8:0A68, F2B8:0A81, F2B8:0ACE, F2B8:0AF9, F2B8:0B41, F2B8:0B98 and 21 more
scsi_set_status:
  F26E:02D7  55             push bp
  F26E:02D8  8bec           mov bp, sp
  F26E:02DA  1e             push ds
  F26E:02DB  b84000         mov ax, 0x40
  F26E:02DE  8ed8           mov ds, ax
  F26E:02E0  8a4606         mov al, byte ptr [bp + 6]
  F26E:02E3  a28500         mov byte ptr [0x85], al                ; scsi_status_byte
  F26E:02E6  1f             pop ds
  F26E:02E7  5d             pop bp
  F26E:02E8  cb             retf 

; ---------------- scsi_send_message   linear F29C9
; status byte, then message 00
; called from F26E:00DF
scsi_send_message:
  F26E:02E9  55             push bp
  F26E:02EA  8bec           mov bp, sp
  F26E:02EC  1e             push ds
  F26E:02ED  b84000         mov ax, 0x40
  F26E:02F0  8ed8           mov ds, ax
  F26E:02F2  b80700         mov ax, 7
  F26E:02F5  ba3001         mov dx, 0x130
  F26E:02F8  ee             out dx, al                             ; port 0130 scsi_phase = 07
loc_F26E_02F9:
  F26E:02F9  ba2a01         mov dx, 0x12a
  F26E:02FC  ec             in al, dx                              ; port 012A scsi_lines
  F26E:02FD  3c0f           cmp al, 0xf
  F26E:02FF  75f8           jne loc_F26E_02F9
  F26E:0301  2bc0           sub ax, ax
  F26E:0303  ba3601         mov dx, 0x136
  F26E:0306  ee             out dx, al                             ; port 0136 scsi_temp = 00
  F26E:0307  b8e000         mov ax, 0xe0
  F26E:030A  ba2401         mov dx, 0x124
  F26E:030D  ee             out dx, al                             ; port 0124 scsi_command = E0
loc_F26E_030E:
  F26E:030E  ba2a01         mov dx, 0x12a
  F26E:0311  ec             in al, dx                              ; port 012A scsi_lines
  F26E:0312  a840           test al, 0x40
  F26E:0314  74f8           je loc_F26E_030E
  F26E:0316  b8c000         mov ax, 0xc0
  F26E:0319  ba2401         mov dx, 0x124
  F26E:031C  ee             out dx, al                             ; port 0124 scsi_command = C0
loc_F26E_031D:
  F26E:031D  ba2a01         mov dx, 0x12a
  F26E:0320  ec             in al, dx                              ; port 012A scsi_lines
  F26E:0321  a840           test al, 0x40
  F26E:0323  75f8           jne loc_F26E_031D
  F26E:0325  1f             pop ds
  F26E:0326  5d             pop bp
  F26E:0327  cb             retf 

; ---------------- dma_setup   linear F2A08
; V50 DMA channel for the transfer: direction, address, length
; called from F2B8:05A7, F2B8:0661, F2B8:0761, F2B8:0796, F2B8:07CB, F2B8:08DB, F2B8:0912, F2B8:0949, F2B8:09C3, F2B8:0A06, F2B8:0B26, F2B8:0B7D and 17 more
dma_setup:
  F26E:0328  55             push bp
  F26E:0329  8bec           mov bp, sp
  F26E:032B  83ec08         sub sp, 8
  F26E:032E  1e             push ds
  F26E:032F  b84000         mov ax, 0x40
  F26E:0332  8ed8           mov ds, ax
  F26E:0334  2bc0           sub ax, ax
  F26E:0336  ba21f8         mov dx, 0xf821
  F26E:0339  ee             out dx, al                             ; port F821 v50_dma_channel = 00
  F26E:033A  837e0600       cmp word ptr [bp + 6], 0
  F26E:033E  7405           je loc_F26E_0345
  F26E:0340  b84400         mov ax, 0x44
  F26E:0343  eb03           jmp loc_F26E_0348
loc_F26E_0345:
  F26E:0345  b84800         mov ax, 0x48
loc_F26E_0348:
  F26E:0348  ba2af8         mov dx, 0xf82a
  F26E:034B  ee             out dx, al                             ; port F82A v50_dma_mode
  F26E:034C  8b4608         mov ax, word ptr [bp + 8]
  F26E:034F  2bd2           sub dx, dx
  F26E:0351  8946fc         mov word ptr [bp - 4], ax
  F26E:0354  8956fe         mov word ptr [bp - 2], dx
  F26E:0357  8b460a         mov ax, word ptr [bp + 0xa]
  F26E:035A  2bd2           sub dx, dx
  F26E:035C  8946f8         mov word ptr [bp - 8], ax
  F26E:035F  8956fa         mov word ptr [bp - 6], dx
  F26E:0362  8b46f8         mov ax, word ptr [bp - 8]
  F26E:0365  8b56fa         mov dx, word ptr [bp - 6]
  F26E:0368  b90400         mov cx, 4
loc_F26E_036B:
  F26E:036B  d1e0           shl ax, 1
  F26E:036D  d1d2           rcl dx, 1
  F26E:036F  e2fa           loop loc_F26E_036B
  F26E:0371  8946f8         mov word ptr [bp - 8], ax
  F26E:0374  8956fa         mov word ptr [bp - 6], dx
  F26E:0377  8b46fc         mov ax, word ptr [bp - 4]
  F26E:037A  8b56fe         mov dx, word ptr [bp - 2]
  F26E:037D  0146f8         add word ptr [bp - 8], ax
  F26E:0380  1156fa         adc word ptr [bp - 6], dx
  F26E:0383  8b46f8         mov ax, word ptr [bp - 8]
  F26E:0386  ba24f8         mov dx, 0xf824
  F26E:0389  ef             out dx, ax                             ; port F824 v50_dma_address
  F26E:038A  8a46fa         mov al, byte ptr [bp - 6]
  F26E:038D  ba26f8         mov dx, 0xf826
  F26E:0390  ee             out dx, al                             ; port F826 v50_dma_address_high
  F26E:0391  8b460c         mov ax, word ptr [bp + 0xc]
  F26E:0394  48             dec ax
  F26E:0395  ba22f8         mov dx, 0xf822
  F26E:0398  ef             out dx, ax                             ; port F822 v50_dma_count
  F26E:0399  b80e00         mov ax, 0xe
  F26E:039C  ba2ff8         mov dx, 0xf82f
  F26E:039F  ee             out dx, al                             ; port F82F v50_dma_mask = 0E
  F26E:03A0  1f             pop ds
  F26E:03A1  8be5           mov sp, bp
  F26E:03A3  5d             pop bp
  F26E:03A4  cb             retf 

; ---------------- dma_setup_2   linear F2A85
; exact copy of dma_setup, only for command D0
; called from F2B8:1237
dma_setup_2:
  F26E:03A5  55             push bp
  F26E:03A6  8bec           mov bp, sp
  F26E:03A8  83ec08         sub sp, 8
  F26E:03AB  1e             push ds
  F26E:03AC  b84000         mov ax, 0x40
  F26E:03AF  8ed8           mov ds, ax
  F26E:03B1  2bc0           sub ax, ax
  F26E:03B3  ba21f8         mov dx, 0xf821
  F26E:03B6  ee             out dx, al                             ; port F821 v50_dma_channel = 00
  F26E:03B7  837e0600       cmp word ptr [bp + 6], 0
  F26E:03BB  7405           je loc_F26E_03C2
  F26E:03BD  b84400         mov ax, 0x44
  F26E:03C0  eb03           jmp loc_F26E_03C5
loc_F26E_03C2:
  F26E:03C2  b84800         mov ax, 0x48
loc_F26E_03C5:
  F26E:03C5  ba2af8         mov dx, 0xf82a
  F26E:03C8  ee             out dx, al                             ; port F82A v50_dma_mode
  F26E:03C9  8b4608         mov ax, word ptr [bp + 8]
  F26E:03CC  2bd2           sub dx, dx
  F26E:03CE  8946fc         mov word ptr [bp - 4], ax
  F26E:03D1  8956fe         mov word ptr [bp - 2], dx
  F26E:03D4  8b460a         mov ax, word ptr [bp + 0xa]
  F26E:03D7  2bd2           sub dx, dx
  F26E:03D9  8946f8         mov word ptr [bp - 8], ax
  F26E:03DC  8956fa         mov word ptr [bp - 6], dx
  F26E:03DF  8b46f8         mov ax, word ptr [bp - 8]
  F26E:03E2  8b56fa         mov dx, word ptr [bp - 6]
  F26E:03E5  b90400         mov cx, 4
loc_F26E_03E8:
  F26E:03E8  d1e0           shl ax, 1
  F26E:03EA  d1d2           rcl dx, 1
  F26E:03EC  e2fa           loop loc_F26E_03E8
  F26E:03EE  8946f8         mov word ptr [bp - 8], ax
  F26E:03F1  8956fa         mov word ptr [bp - 6], dx
  F26E:03F4  8b46fc         mov ax, word ptr [bp - 4]
  F26E:03F7  8b56fe         mov dx, word ptr [bp - 2]
  F26E:03FA  0146f8         add word ptr [bp - 8], ax
  F26E:03FD  1156fa         adc word ptr [bp - 6], dx
  F26E:0400  8b46f8         mov ax, word ptr [bp - 8]
  F26E:0403  ba24f8         mov dx, 0xf824
  F26E:0406  ef             out dx, ax                             ; port F824 v50_dma_address
  F26E:0407  8a46fa         mov al, byte ptr [bp - 6]
  F26E:040A  ba26f8         mov dx, 0xf826
  F26E:040D  ee             out dx, al                             ; port F826 v50_dma_address_high
  F26E:040E  8b460c         mov ax, word ptr [bp + 0xc]
  F26E:0411  48             dec ax
  F26E:0412  ba22f8         mov dx, 0xf822
  F26E:0415  ef             out dx, ax                             ; port F822 v50_dma_count
  F26E:0416  b80e00         mov ax, 0xe
  F26E:0419  ba2ff8         mov dx, 0xf82f
  F26E:041C  ee             out dx, al                             ; port F82F v50_dma_mask = 0E
  F26E:041D  1f             pop ds
  F26E:041E  8be5           mov sp, bp
  F26E:0420  5d             pop bp
  F26E:0421  cb             retf 

; ---------------- scsi_data_phase   linear F2B02
; starts the SCSI data phase, length up to 65535
; called from F2B8:05B2, F2B8:09D1, F2B8:0A15, F2B8:0B34, F2B8:0B8B, F2B8:0BCC, F2B8:0CBA, F2B8:0D2F, F2B8:0DCE, F2B8:0F4B, F2B8:1249, F2B8:166C and 11 more
scsi_data_phase:
  F26E:0422  55             push bp
  F26E:0423  8bec           mov bp, sp
  F26E:0425  1e             push ds
  F26E:0426  b84000         mov ax, 0x40
  F26E:0429  8ed8           mov ds, ax
  F26E:042B  837e0600       cmp word ptr [bp + 6], 0
  F26E:042F  7405           je loc_F26E_0436
  F26E:0431  b88000         mov ax, 0x80
  F26E:0434  eb03           jmp loc_F26E_0439
loc_F26E_0436:
  F26E:0436  b88100         mov ax, 0x81
loc_F26E_0439:
  F26E:0439  ba3001         mov dx, 0x130
  F26E:043C  ee             out dx, al                             ; port 0130 scsi_phase
  F26E:043D  2bc0           sub ax, ax
  F26E:043F  ba3801         mov dx, 0x138
  F26E:0442  ee             out dx, al                             ; port 0138 scsi_count_high = 00
  F26E:0443  8a4609         mov al, byte ptr [bp + 9]
  F26E:0446  ba3a01         mov dx, 0x13a
  F26E:0449  ee             out dx, al                             ; port 013A scsi_count_middle
  F26E:044A  8a4608         mov al, byte ptr [bp + 8]
  F26E:044D  ba3c01         mov dx, 0x13c
  F26E:0450  ee             out dx, al                             ; port 013C scsi_count_low
  F26E:0451  1f             pop ds
  F26E:0452  5d             pop bp
  F26E:0453  cb             retf 

; ---------------- scsi_data_phase_long   linear F2B34
; starts the SCSI data phase, length up to 65536
; called from F2B8:0670, F2B8:076F, F2B8:07A1, F2B8:07D6, F2B8:08EA, F2B8:091E, F2B8:0955
scsi_data_phase_long:
  F26E:0454  55             push bp
  F26E:0455  8bec           mov bp, sp
  F26E:0457  1e             push ds
  F26E:0458  b84000         mov ax, 0x40
  F26E:045B  8ed8           mov ds, ax
  F26E:045D  837e0600       cmp word ptr [bp + 6], 0
  F26E:0461  7405           je loc_F26E_0468
  F26E:0463  b88000         mov ax, 0x80
  F26E:0466  eb03           jmp loc_F26E_046B
loc_F26E_0468:
  F26E:0468  b88100         mov ax, 0x81
loc_F26E_046B:
  F26E:046B  ba3001         mov dx, 0x130
  F26E:046E  ee             out dx, al                             ; port 0130 scsi_phase
  F26E:046F  8a460a         mov al, byte ptr [bp + 0xa]
  F26E:0472  ba3801         mov dx, 0x138
  F26E:0475  ee             out dx, al                             ; port 0138 scsi_count_high
  F26E:0476  8a4609         mov al, byte ptr [bp + 9]
  F26E:0479  ba3a01         mov dx, 0x13a
  F26E:047C  ee             out dx, al                             ; port 013A scsi_count_middle
  F26E:047D  8a4608         mov al, byte ptr [bp + 8]
  F26E:0480  ba3c01         mov dx, 0x13c
  F26E:0483  ee             out dx, al                             ; port 013C scsi_count_low
  F26E:0484  1f             pop ds
  F26E:0485  5d             pop bp
  F26E:0486  cb             retf 

; ---------------- scsi_run_transfer   linear F2B67
; waits for the end with no time limit
; called from F2B8:05B7, F2B8:0675, F2B8:07A6, F2B8:07DE, F2B8:0923, F2B8:095D, F2B8:09D6, F2B8:0A1A, F2B8:0B39, F2B8:0B90, F2B8:0BD1, F2B8:0CBF and 16 more
scsi_run_transfer:
  F26E:0487  55             push bp
  F26E:0488  8bec           mov bp, sp
  F26E:048A  1e             push ds
  F26E:048B  b84000         mov ax, 0x40
  F26E:048E  8ed8           mov ds, ax
  F26E:0490  b88000         mov ax, 0x80
  F26E:0493  ba2401         mov dx, 0x124
  F26E:0496  ee             out dx, al                             ; port 0124 scsi_command = 80
loc_F26E_0497:
  F26E:0497  ba2801         mov dx, 0x128
  F26E:049A  ec             in al, dx                              ; port 0128 scsi_interrupt_status
  F26E:049B  a810           test al, 0x10
  F26E:049D  74f8           je loc_F26E_0497
  F26E:049F  b81000         mov ax, 0x10
  F26E:04A2  ba2801         mov dx, 0x128
  F26E:04A5  ee             out dx, al                             ; port 0128 scsi_interrupt_status = 10
  F26E:04A6  1f             pop ds
  F26E:04A7  5d             pop bp
  F26E:04A8  cb             retf 

; ---------------- msg_6E_lv_tables   linear F2B89
; Receives four LV tables: 6E 08 start or clear, 09 choose, 0A size, 0B step, 0C one value
; called from F000:0460
msg_6E_lv_tables:
  F2B8:0009  55             push bp
  F2B8:000A  8bec           mov bp, sp
  F2B8:000C  1e             push ds
  F2B8:000D  b84000         mov ax, 0x40
  F2B8:0010  8ed8           mov ds, ax
  F2B8:0012  c45e06         les bx, ptr [bp + 6]
  F2B8:0015  268a4701       mov al, byte ptr es:[bx + 1]
  F2B8:0019  2ae4           sub ah, ah
  F2B8:001B  93             xchg bx, ax
  F2B8:001C  83eb08         sub bx, 8
  F2B8:001F  83fb04         cmp bx, 4
  F2B8:0022  7603           jbe loc_F2B8_0027
  F2B8:0024  e95c01         jmp loc_F2B8_0183
loc_F2B8_0027:
  F2B8:0027  d1e3           shl bx, 1
  F2B8:0029  2effa72e00     jmp word ptr cs:[bx + 0x2e]
  ; jump table, 5 entries
  F2B8:002E  .dw loc_F2B8_0038   ; 0
  F2B8:0030  .dw loc_F2B8_007E   ; 1
  F2B8:0032  .dw loc_F2B8_00EC   ; 2
  F2B8:0034  .dw loc_F2B8_0135   ; 3
  F2B8:0036  .dw loc_F2B8_0153   ; 4
loc_F2B8_0038:
  F2B8:0038  c45e06         les bx, ptr [bp + 6]
  F2B8:003B  268b4742       mov ax, word ptr es:[bx + 0x42]
  F2B8:003F  0bc0           or ax, ax
  F2B8:0041  7408           je loc_F2B8_004B
  F2B8:0043  3d0400         cmp ax, 4
  F2B8:0046  7413           je loc_F2B8_005B
  F2B8:0048  e93801         jmp loc_F2B8_0183
loc_F2B8_004B:
  F2B8:004B  2bc0           sub ax, ax
loc_F2B8_004D:
  F2B8:004D  50             push ax
  F2B8:004E  0e             push cs
  F2B8:004F  e8af2c         call set_reg_D1
  F2B8:0052  44             inc sp
  F2B8:0053  44             inc sp
  F2B8:0054  0e             push cs
  F2B8:0055  e85e31         call mark_something_new
  F2B8:0058  e92801         jmp loc_F2B8_0183
loc_F2B8_005B:
  F2B8:005B  c7063e1a0000   mov word ptr [0x1a3e], 0               ; lv_table_0
  F2B8:0061  c706481c0000   mov word ptr [0x1c48], 0               ; lv_table_1
  F2B8:0067  c706521e0000   mov word ptr [0x1e52], 0               ; lv_table_2
  F2B8:006D  c7065c200000   mov word ptr [0x205c], 0               ; lv_table_3
  F2B8:0073  c7066c19ff00   mov word ptr [0x196c], 0xff            ; lv_table_now
  F2B8:0079  b80100         mov ax, 1
  F2B8:007C  ebcf           jmp loc_F2B8_004D
loc_F2B8_007E:
  F2B8:007E  c45e06         les bx, ptr [bp + 6]
  F2B8:0081  268b5f42       mov bx, word ptr es:[bx + 0x42]
  F2B8:0085  83fb07         cmp bx, 7
  F2B8:0088  7603           jbe loc_F2B8_008D
  F2B8:008A  e9f600         jmp loc_F2B8_0183
loc_F2B8_008D:
  F2B8:008D  d1e3           shl bx, 1
  F2B8:008F  2effa79400     jmp word ptr cs:[bx + 0x94]
  ; jump table, 8 entries
  F2B8:0094  .dw loc_F2B8_00A4   ; 0
  F2B8:0096  .dw loc_F2B8_00B9   ; 1
  F2B8:0098  .dw loc_F2B8_00C2   ; 2
  F2B8:009A  .dw loc_F2B8_00B9   ; 3
  F2B8:009C  .dw loc_F2B8_00D0   ; 4
  F2B8:009E  .dw loc_F2B8_00B9   ; 5
  F2B8:00A0  .dw loc_F2B8_00DE   ; 6
  F2B8:00A2  .dw loc_F2B8_00B9   ; 7
loc_F2B8_00A4:
  F2B8:00A4  c7063e1a0100   mov word ptr [0x1a3e], 1               ; lv_table_0
  F2B8:00AA  c7066c190000   mov word ptr [0x196c], 0               ; lv_table_now
loc_F2B8_00B0:
  F2B8:00B0  c7066e190000   mov word ptr [0x196e], 0               ; lv_table_position
  F2B8:00B6  e9ca00         jmp loc_F2B8_0183
loc_F2B8_00B9:
  F2B8:00B9  c7066c19ff00   mov word ptr [0x196c], 0xff            ; lv_table_now
  F2B8:00BF  e9c100         jmp loc_F2B8_0183
loc_F2B8_00C2:
  F2B8:00C2  c706481c0100   mov word ptr [0x1c48], 1               ; lv_table_1
  F2B8:00C8  c7066c190100   mov word ptr [0x196c], 1               ; lv_table_now
  F2B8:00CE  ebe0           jmp loc_F2B8_00B0
loc_F2B8_00D0:
  F2B8:00D0  c706521e0100   mov word ptr [0x1e52], 1               ; lv_table_2
  F2B8:00D6  c7066c190200   mov word ptr [0x196c], 2               ; lv_table_now
  F2B8:00DC  ebd2           jmp loc_F2B8_00B0
loc_F2B8_00DE:
  F2B8:00DE  c7065c200100   mov word ptr [0x205c], 1               ; lv_table_3
  F2B8:00E4  c7066c190300   mov word ptr [0x196c], 3               ; lv_table_now
  F2B8:00EA  ebc4           jmp loc_F2B8_00B0
loc_F2B8_00EC:
  F2B8:00EC  813e6c19ff00   cmp word ptr [0x196c], 0xff            ; lv_table_now
  F2B8:00F2  7503           jne loc_F2B8_00F7
  F2B8:00F4  e98c00         jmp loc_F2B8_0183
loc_F2B8_00F7:
  F2B8:00F7  c45e06         les bx, ptr [bp + 6]
  F2B8:00FA  268b4742       mov ax, word ptr es:[bx + 0x42]
  F2B8:00FE  93             xchg bx, ax
  F2B8:00FF  b80a02         mov ax, 0x20a
  F2B8:0102  f7266c19       mul word ptr [0x196c]                  ; lv_table_now
  F2B8:0106  93             xchg bx, ax
  F2B8:0107  8987401a       mov word ptr [bx + 0x1a40], ax         ; lv_table_size_1
  F2B8:010B  c45e06         les bx, ptr [bp + 6]
  F2B8:010E  268b4744       mov ax, word ptr es:[bx + 0x44]
  F2B8:0112  93             xchg bx, ax
  F2B8:0113  b80a02         mov ax, 0x20a
  F2B8:0116  f7266c19       mul word ptr [0x196c]                  ; lv_table_now
  F2B8:011A  93             xchg bx, ax
  F2B8:011B  8987421a       mov word ptr [bx + 0x1a42], ax         ; lv_table_size_2
  F2B8:011F  c45e06         les bx, ptr [bp + 6]
  F2B8:0122  268b4746       mov ax, word ptr es:[bx + 0x46]
  F2B8:0126  93             xchg bx, ax
  F2B8:0127  b80a02         mov ax, 0x20a
  F2B8:012A  f7266c19       mul word ptr [0x196c]                  ; lv_table_now
  F2B8:012E  93             xchg bx, ax
  F2B8:012F  8987441a       mov word ptr [bx + 0x1a44], ax         ; lv_table_size_3
  F2B8:0133  eb4e           jmp loc_F2B8_0183
loc_F2B8_0135:
  F2B8:0135  813e6c19ff00   cmp word ptr [0x196c], 0xff            ; lv_table_now
  F2B8:013B  7446           je loc_F2B8_0183
  F2B8:013D  c45e06         les bx, ptr [bp + 6]
  F2B8:0140  268b4742       mov ax, word ptr es:[bx + 0x42]
  F2B8:0144  93             xchg bx, ax
  F2B8:0145  b80a02         mov ax, 0x20a
  F2B8:0148  f7266c19       mul word ptr [0x196c]                  ; lv_table_now
  F2B8:014C  93             xchg bx, ax
  F2B8:014D  8987461a       mov word ptr [bx + 0x1a46], ax         ; lv_table_step
  F2B8:0151  eb30           jmp loc_F2B8_0183
loc_F2B8_0153:
  F2B8:0153  813e6c19ff00   cmp word ptr [0x196c], 0xff            ; lv_table_now
  F2B8:0159  7428           je loc_F2B8_0183
  F2B8:015B  813e6e190001   cmp word ptr [0x196e], 0x100           ; lv_table_position
  F2B8:0161  7d20           jge loc_F2B8_0183
  F2B8:0163  c45e06         les bx, ptr [bp + 6]
  F2B8:0166  26ff7742       push word ptr es:[bx + 0x42]
  F2B8:016A  b80a02         mov ax, 0x20a
  F2B8:016D  f7266c19       mul word ptr [0x196c]                  ; lv_table_now
  F2B8:0171  8b1e6e19       mov bx, word ptr [0x196e]              ; lv_table_position
  F2B8:0175  d1e3           shl bx, 1
  F2B8:0177  03c3           add ax, bx
  F2B8:0179  93             xchg bx, ax
  F2B8:017A  58             pop ax
  F2B8:017B  8987481a       mov word ptr [bx + 0x1a48], ax         ; lv_table_values
  F2B8:017F  ff066e19       inc word ptr [0x196e]                  ; lv_table_position
loc_F2B8_0183:
  F2B8:0183  1f             pop ds
  F2B8:0184  5d             pop bp
  F2B8:0185  cb             retf 

; ---------------- scsi_dispatch   linear F2D06
; finds the routine for the SCSI command. An unknown command gives good status and does nothing
; called from F26E:00D5
scsi_dispatch:
  F2B8:0186  55             push bp
  F2B8:0187  8bec           mov bp, sp
  F2B8:0189  1e             push ds
  F2B8:018A  b84000         mov ax, 0x40
  F2B8:018D  8ed8           mov ds, ax
  F2B8:018F  56             push si
  F2B8:0190  57             push di
  F2B8:0191  8a4606         mov al, byte ptr [bp + 6]
  F2B8:0194  2ae4           sub ah, ah
  F2B8:0196  0e             push cs
  F2B8:0197  07             pop es
  F2B8:0198  bfab01         mov di, 0x1ab
  F2B8:019B  b91b00         mov cx, 0x1b
  F2B8:019E  f2ae           repne scasb al, byte ptr es:[di]
  F2B8:01A0  7403           je loc_F2B8_01A5
  F2B8:01A2  e9a402         jmp loc_F2B8_0449
loc_F2B8_01A5:
  F2B8:01A5  2bf9           sub di, cx
  F2B8:01A7  2eff6534       jmp word ptr cs:[di + 0x34]
  F2B8:01AB  .db 00 02 03 12 C0 C2 C3 C4 C5 C6 C7 C8 CA CC CE D0 D2 D3 DC DD E0 E8 EA EC DE D4 D5   ; searched values
  ; jump table, 27 entries
  F2B8:01C6  .dw loc_F2B8_01FC   ; 0, value 0
  F2B8:01C8  .dw loc_F2B8_0202   ; 1, value 2
  F2B8:01CA  .dw loc_F2B8_020E   ; 2, value 3
  F2B8:01CC  .dw loc_F2B8_0217   ; 3, value 12
  F2B8:01CE  .dw loc_F2B8_0231   ; 4, value C0
  F2B8:01D0  .dw loc_F2B8_0264   ; 5, value C2
  F2B8:01D2  .dw loc_F2B8_027A   ; 6, value C3
  F2B8:01D4  .dw loc_F2B8_0284   ; 7, value C4
  F2B8:01D6  .dw loc_F2B8_029B   ; 8, value C5
  F2B8:01D8  .dw loc_F2B8_02B3   ; 9, value C6
  F2B8:01DA  .dw loc_F2B8_02CB   ; 10, value C7
  F2B8:01DC  .dw loc_F2B8_02E3   ; 11, value C8
  F2B8:01DE  .dw loc_F2B8_02FB   ; 12, value CA
  F2B8:01E0  .dw loc_F2B8_0313   ; 13, value CC
  F2B8:01E2  .dw loc_F2B8_032B   ; 14, value CE
  F2B8:01E4  .dw loc_F2B8_0343   ; 15, value D0
  F2B8:01E6  .dw loc_F2B8_034C   ; 16, value D2
  F2B8:01E8  .dw loc_F2B8_0360   ; 17, value D3
  F2B8:01EA  .dw loc_F2B8_0373   ; 18, value DC
  F2B8:01EC  .dw loc_F2B8_038A   ; 19, value DD
  F2B8:01EE  .dw loc_F2B8_03A1   ; 20, value E0
  F2B8:01F0  .dw loc_F2B8_03B9   ; 21, value E8
  F2B8:01F2  .dw loc_F2B8_03D1   ; 22, value EA
  F2B8:01F4  .dw loc_F2B8_03E9   ; 23, value EC
  F2B8:01F6  .dw loc_F2B8_0401   ; 24, value DE
  F2B8:01F8  .dw loc_F2B8_0419   ; 25, value D4
  F2B8:01FA  .dw loc_F2B8_0431   ; 26, value D5
loc_F2B8_01FC:
  F2B8:01FC  e87608         call cdb_00_test_ready
  F2B8:01FF  e95102         jmp loc_F2B8_0453
loc_F2B8_0202:
  F2B8:0202  e8a708         call cdb_02_anything_new
  F2B8:0205  c7060c000100   mov word ptr [0xc], 1                  ; pc_alive
  F2B8:020B  e94502         jmp loc_F2B8_0453
loc_F2B8_020E:
  F2B8:020E  ff760a         push word ptr [bp + 0xa]
  F2B8:0211  e8ef08         call cdb_03_request_sense
  F2B8:0214  e93a02         jmp loc_F2B8_0451
loc_F2B8_0217:
  F2B8:0217  83ec0a         sub sp, 0xa
  F2B8:021A  8bfc           mov di, sp
  F2B8:021C  8d4606         lea ax, [bp + 6]
  F2B8:021F  8bf0           mov si, ax
  F2B8:0221  16             push ss
  F2B8:0222  07             pop es
  F2B8:0223  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0224  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0225  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0226  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0227  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0228  e82d09         call cdb_12_inquiry
loc_F2B8_022B:
  F2B8:022B  83c40a         add sp, 0xa
  F2B8:022E  e92202         jmp loc_F2B8_0453
loc_F2B8_0231:
  F2B8:0231  807e0a03       cmp byte ptr [bp + 0xa], 3
  F2B8:0235  7509           jne loc_F2B8_0240
  F2B8:0237  ff760a         push word ptr [bp + 0xa]
  F2B8:023A  e86609         call cdb_C0_bus_send_2
  F2B8:023D  e91102         jmp loc_F2B8_0451
loc_F2B8_0240:
  F2B8:0240  807e0a05       cmp byte ptr [bp + 0xa], 5
  F2B8:0244  7509           jne loc_F2B8_024F
  F2B8:0246  ff760a         push word ptr [bp + 0xa]
  F2B8:0249  e8440a         call cdb_C0_bus_send_4
  F2B8:024C  e90202         jmp loc_F2B8_0451
loc_F2B8_024F:
  F2B8:024F  807e0a09       cmp byte ptr [bp + 0xa], 9
  F2B8:0253  ff760a         push word ptr [bp + 0xa]
  F2B8:0256  7506           jne loc_F2B8_025E
  F2B8:0258  e8aa0a         call cdb_C0_bus_send_8
  F2B8:025B  e9f301         jmp loc_F2B8_0451
loc_F2B8_025E:
  F2B8:025E  e8460b         call cdb_C0_bus_send_n
  F2B8:0261  e9ed01         jmp loc_F2B8_0451
loc_F2B8_0264:
  F2B8:0264  83ec0a         sub sp, 0xa
  F2B8:0267  8bfc           mov di, sp
  F2B8:0269  8d4606         lea ax, [bp + 6]
  F2B8:026C  8bf0           mov si, ax
  F2B8:026E  16             push ss
  F2B8:026F  07             pop es
  F2B8:0270  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0271  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0272  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0273  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0274  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0275  e8860b         call cdb_C2_scan_mode
  F2B8:0278  ebb1           jmp loc_F2B8_022B
loc_F2B8_027A:
  F2B8:027A  ff760a         push word ptr [bp + 0xa]
  F2B8:027D  0e             push cs
  F2B8:027E  e8a00c         call cdb_C3_image_setting
  F2B8:0281  e9cd01         jmp loc_F2B8_0451
loc_F2B8_0284:
  F2B8:0284  83ec0a         sub sp, 0xa
  F2B8:0287  8bfc           mov di, sp
  F2B8:0289  8d4606         lea ax, [bp + 6]
  F2B8:028C  8bf0           mov si, ax
  F2B8:028E  16             push ss
  F2B8:028F  07             pop es
  F2B8:0290  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0291  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0292  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0293  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0294  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0295  0e             push cs
  F2B8:0296  e8c915         call cdb_C4_read_vacuum
  F2B8:0299  eb90           jmp loc_F2B8_022B
loc_F2B8_029B:
  F2B8:029B  83ec0a         sub sp, 0xa
  F2B8:029E  8bfc           mov di, sp
  F2B8:02A0  8d4606         lea ax, [bp + 6]
  F2B8:02A3  8bf0           mov si, ax
  F2B8:02A5  16             push ss
  F2B8:02A6  07             pop es
  F2B8:02A7  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02A8  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02A9  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02AA  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02AB  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02AC  0e             push cs
  F2B8:02AD  e88116         call cdb_C5_read_lv
  F2B8:02B0  e978ff         jmp loc_F2B8_022B
loc_F2B8_02B3:
  F2B8:02B3  83ec0a         sub sp, 0xa
  F2B8:02B6  8bfc           mov di, sp
  F2B8:02B8  8d4606         lea ax, [bp + 6]
  F2B8:02BB  8bf0           mov si, ax
  F2B8:02BD  16             push ss
  F2B8:02BE  07             pop es
  F2B8:02BF  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02C0  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02C1  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02C2  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02C3  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02C4  0e             push cs
  F2B8:02C5  e8bd13         call cdb_C6_read_gun
  F2B8:02C8  e960ff         jmp loc_F2B8_022B
loc_F2B8_02CB:
  F2B8:02CB  83ec0a         sub sp, 0xa
  F2B8:02CE  8bfc           mov di, sp
  F2B8:02D0  8d4606         lea ax, [bp + 6]
  F2B8:02D3  8bf0           mov si, ax
  F2B8:02D5  16             push ss
  F2B8:02D6  07             pop es
  F2B8:02D7  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02D8  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02D9  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02DA  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02DB  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02DC  0e             push cs
  F2B8:02DD  e8c414         call cdb_C7_read_lab6
  F2B8:02E0  e948ff         jmp loc_F2B8_022B
loc_F2B8_02E3:
  F2B8:02E3  83ec0a         sub sp, 0xa
  F2B8:02E6  8bfc           mov di, sp
  F2B8:02E8  8d4606         lea ax, [bp + 6]
  F2B8:02EB  8bf0           mov si, ax
  F2B8:02ED  16             push ss
  F2B8:02EE  07             pop es
  F2B8:02EF  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02F0  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02F1  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02F2  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02F3  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:02F4  0e             push cs
  F2B8:02F5  e86d0f         call cdb_C8_read_optics
  F2B8:02F8  e930ff         jmp loc_F2B8_022B
loc_F2B8_02FB:
  F2B8:02FB  83ec0a         sub sp, 0xa
  F2B8:02FE  8bfc           mov di, sp
  F2B8:0300  8d4606         lea ax, [bp + 6]
  F2B8:0303  8bf0           mov si, ax
  F2B8:0305  16             push ss
  F2B8:0306  07             pop es
  F2B8:0307  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0308  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0309  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:030A  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:030B  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:030C  0e             push cs
  F2B8:030D  e89917         call cdb_CA_read_auto
  F2B8:0310  e918ff         jmp loc_F2B8_022B
loc_F2B8_0313:
  F2B8:0313  83ec0a         sub sp, 0xa
  F2B8:0316  8bfc           mov di, sp
  F2B8:0318  8d4606         lea ax, [bp + 6]
  F2B8:031B  8bf0           mov si, ax
  F2B8:031D  16             push ss
  F2B8:031E  07             pop es
  F2B8:031F  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0320  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0321  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0322  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0323  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0324  0e             push cs
  F2B8:0325  e80919         call cdb_CC_read_system
  F2B8:0328  e900ff         jmp loc_F2B8_022B
loc_F2B8_032B:
  F2B8:032B  83ec0a         sub sp, 0xa
  F2B8:032E  8bfc           mov di, sp
  F2B8:0330  8d4606         lea ax, [bp + 6]
  F2B8:0333  8bf0           mov si, ax
  F2B8:0335  16             push ss
  F2B8:0336  07             pop es
  F2B8:0337  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0338  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0339  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:033A  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:033B  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:033C  0e             push cs
  F2B8:033D  e87919         call cdb_CE_read_options
  F2B8:0340  e9e8fe         jmp loc_F2B8_022B
loc_F2B8_0343:
  F2B8:0343  ff760a         push word ptr [bp + 0xa]
  F2B8:0346  e8d30e         call cdb_D0_read_all_registers
  F2B8:0349  e90501         jmp loc_F2B8_0451
loc_F2B8_034C:
  F2B8:034C  2bc0           sub ax, ax
  F2B8:034E  50             push ax
  F2B8:034F  8a4607         mov al, byte ptr [bp + 7]
  F2B8:0352  2ae4           sub ah, ah
  F2B8:0354  50             push ax
  F2B8:0355  9af305d9f5     lcall cdb_D2_test_pattern
loc_F2B8_035A:
  F2B8:035A  83c404         add sp, 4
  F2B8:035D  e9f300         jmp loc_F2B8_0453
loc_F2B8_0360:
  F2B8:0360  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0363  2ae4           sub ah, ah
  F2B8:0365  50             push ax
  F2B8:0366  8a4607         mov al, byte ptr [bp + 7]
  F2B8:0369  2ae4           sub ah, ah
  F2B8:036B  50             push ax
  F2B8:036C  9a3f05d9f5     lcall cdb_D3_fill_bank
  F2B8:0371  ebe7           jmp loc_F2B8_035A
loc_F2B8_0373:
  F2B8:0373  83ec0a         sub sp, 0xa
  F2B8:0376  8bfc           mov di, sp
  F2B8:0378  8d4606         lea ax, [bp + 6]
  F2B8:037B  8bf0           mov si, ax
  F2B8:037D  16             push ss
  F2B8:037E  07             pop es
  F2B8:037F  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0380  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0381  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0382  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0383  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0384  e8f405         call cdb_DC_read_port
  F2B8:0387  e9a1fe         jmp loc_F2B8_022B
loc_F2B8_038A:
  F2B8:038A  83ec0a         sub sp, 0xa
  F2B8:038D  8bfc           mov di, sp
  F2B8:038F  8d4606         lea ax, [bp + 6]
  F2B8:0392  8bf0           mov si, ax
  F2B8:0394  16             push ss
  F2B8:0395  07             pop es
  F2B8:0396  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0397  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0398  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0399  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:039A  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:039B  e84d06         call cdb_DD_write_port
  F2B8:039E  e98afe         jmp loc_F2B8_022B
loc_F2B8_03A1:
  F2B8:03A1  83ec0a         sub sp, 0xa
  F2B8:03A4  8bfc           mov di, sp
  F2B8:03A6  8d4606         lea ax, [bp + 6]
  F2B8:03A9  8bf0           mov si, ax
  F2B8:03AB  16             push ss
  F2B8:03AC  07             pop es
  F2B8:03AD  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03AE  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03AF  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03B0  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03B1  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03B2  0e             push cs
  F2B8:03B3  e81602         call cdb_E0_write_lut
  F2B8:03B6  e972fe         jmp loc_F2B8_022B
loc_F2B8_03B9:
  F2B8:03B9  83ec0a         sub sp, 0xa
  F2B8:03BC  8bfc           mov di, sp
  F2B8:03BE  8d4606         lea ax, [bp + 6]
  F2B8:03C1  8bf0           mov si, ax
  F2B8:03C3  16             push ss
  F2B8:03C4  07             pop es
  F2B8:03C5  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03C6  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03C7  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03C8  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03C9  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03CA  0e             push cs
  F2B8:03CB  e8c502         call cdb_E8_read_image
  F2B8:03CE  e95afe         jmp loc_F2B8_022B
loc_F2B8_03D1:
  F2B8:03D1  83ec0a         sub sp, 0xa
  F2B8:03D4  8bfc           mov di, sp
  F2B8:03D6  8d4606         lea ax, [bp + 6]
  F2B8:03D9  8bf0           mov si, ax
  F2B8:03DB  16             push ss
  F2B8:03DC  07             pop es
  F2B8:03DD  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03DE  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03DF  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03E0  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03E1  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03E2  0e             push cs
  F2B8:03E3  e82104         call cdb_EA_write_image
  F2B8:03E6  e942fe         jmp loc_F2B8_022B
loc_F2B8_03E9:
  F2B8:03E9  83ec0a         sub sp, 0xa
  F2B8:03EC  8bfc           mov di, sp
  F2B8:03EE  8d4606         lea ax, [bp + 6]
  F2B8:03F1  8bf0           mov si, ax
  F2B8:03F3  16             push ss
  F2B8:03F4  07             pop es
  F2B8:03F5  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03F6  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03F7  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03F8  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03F9  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:03FA  0e             push cs
  F2B8:03FB  e88101         call cdb_EC_read_line_profile
  F2B8:03FE  e92afe         jmp loc_F2B8_022B
loc_F2B8_0401:
  F2B8:0401  83ec0a         sub sp, 0xa
  F2B8:0404  8bfc           mov di, sp
  F2B8:0406  8d4606         lea ax, [bp + 6]
  F2B8:0409  8bf0           mov si, ax
  F2B8:040B  16             push ss
  F2B8:040C  07             pop es
  F2B8:040D  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:040E  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:040F  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0410  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0411  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0412  0e             push cs
  F2B8:0413  e8f719         call cdb_DE_read_version
  F2B8:0416  e912fe         jmp loc_F2B8_022B
loc_F2B8_0419:
  F2B8:0419  83ec0a         sub sp, 0xa
  F2B8:041C  8bfc           mov di, sp
  F2B8:041E  8d4606         lea ax, [bp + 6]
  F2B8:0421  8bf0           mov si, ax
  F2B8:0423  16             push ss
  F2B8:0424  07             pop es
  F2B8:0425  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0426  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0427  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0428  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0429  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:042A  0e             push cs
  F2B8:042B  e8261a         call cdb_D4_read_lv_table_head
  F2B8:042E  e9fafd         jmp loc_F2B8_022B
loc_F2B8_0431:
  F2B8:0431  83ec0a         sub sp, 0xa
  F2B8:0434  8bfc           mov di, sp
  F2B8:0436  8d4606         lea ax, [bp + 6]
  F2B8:0439  8bf0           mov si, ax
  F2B8:043B  16             push ss
  F2B8:043C  07             pop es
  F2B8:043D  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:043E  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:043F  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0440  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0441  a5             movsw word ptr es:[di], word ptr [si]
  F2B8:0442  0e             push cs
  F2B8:0443  e8551a         call cdb_D5_read_lv_table
  F2B8:0446  e9e2fd         jmp loc_F2B8_022B
loc_F2B8_0449:
  F2B8:0449  2bc0           sub ax, ax
  F2B8:044B  50             push ax
  F2B8:044C  9ad7026ef2     lcall scsi_set_status
loc_F2B8_0451:
  F2B8:0451  44             inc sp
  F2B8:0452  44             inc sp
loc_F2B8_0453:
  F2B8:0453  5f             pop di
  F2B8:0454  5e             pop si
  F2B8:0455  1f             pop ds
  F2B8:0456  5d             pop bp
  F2B8:0457  cb             retf 

; ---------------- line_profile_clear   linear F2FD8
; clears the 640 bytes
; called from F2B8:04C9, F2B8:0EAB
line_profile_clear:
  F2B8:0458  55             push bp
  F2B8:0459  8bec           mov bp, sp
  F2B8:045B  1e             push ds
  F2B8:045C  b84000         mov ax, 0x40
  F2B8:045F  8ed8           mov ds, ax
  F2B8:0461  b88002         mov ax, 0x280
  F2B8:0464  50             push ax
  F2B8:0465  2bc0           sub ax, ax
  F2B8:0467  50             push ax
  F2B8:0468  b8ec16         mov ax, 0x16ec                         ; line_profile
  F2B8:046B  1e             push ds
  F2B8:046C  50             push ax
  F2B8:046D  9afd02baf8     lcall memset
  F2B8:0472  83c408         add sp, 8
  F2B8:0475  1f             pop ds
  F2B8:0476  5d             pop bp
  F2B8:0477  cb             retf 

; ---------------- line_profile_test_unused   linear F2FF8
; Never called. Fills the line profile with a ramp
; called from nowhere directly
line_profile_test_unused:
  F2B8:0478  55             push bp
  F2B8:0479  8bec           mov bp, sp
  F2B8:047B  83ec04         sub sp, 4
  F2B8:047E  1e             push ds
  F2B8:047F  b84000         mov ax, 0x40
  F2B8:0482  8ed8           mov ds, ax
  F2B8:0484  c646fd00       mov byte ptr [bp - 3], 0
  F2B8:0488  c746fe0000     mov word ptr [bp - 2], 0
  F2B8:048D  eb10           jmp loc_F2B8_049F
loc_F2B8_048F:
  F2B8:048F  8b5efe         mov bx, word ptr [bp - 2]
  F2B8:0492  8a46fd         mov al, byte ptr [bp - 3]
  F2B8:0495  8887ec16       mov byte ptr [bx + 0x16ec], al         ; line_profile
  F2B8:0499  fe46fd         inc byte ptr [bp - 3]
  F2B8:049C  ff46fe         inc word ptr [bp - 2]
loc_F2B8_049F:
  F2B8:049F  817efe8002     cmp word ptr [bp - 2], 0x280
  F2B8:04A4  7ce9           jl loc_F2B8_048F
  F2B8:04A6  1f             pop ds
  F2B8:04A7  8be5           mov sp, bp
  F2B8:04A9  5d             pop bp
  F2B8:04AA  cb             retf 

; ---------------- msg_6B_line_profile   linear F302B
; 16 samples of the line profile, taken as they are or averaged with the old ones
; called from F000:0431
msg_6B_line_profile:
  F2B8:04AB  55             push bp
  F2B8:04AC  8bec           mov bp, sp
  F2B8:04AE  83ec04         sub sp, 4
  F2B8:04B1  1e             push ds
  F2B8:04B2  b84000         mov ax, 0x40
  F2B8:04B5  8ed8           mov ds, ax
  F2B8:04B7  c45e06         les bx, ptr [bp + 6]
  F2B8:04BA  26807f0100     cmp byte ptr es:[bx + 1], 0
  F2B8:04BF  750b           jne loc_F2B8_04CC
  F2B8:04C1  26807f0200     cmp byte ptr es:[bx + 2], 0
  F2B8:04C6  7504           jne loc_F2B8_04CC
  F2B8:04C8  0e             push cs
  F2B8:04C9  e88cff         call line_profile_clear
loc_F2B8_04CC:
  F2B8:04CC  c45e06         les bx, ptr [bp + 6]
  F2B8:04CF  26807f0100     cmp byte ptr es:[bx + 1], 0
  F2B8:04D4  752b           jne loc_F2B8_0501
  F2B8:04D6  b81000         mov ax, 0x10
  F2B8:04D9  50             push ax
  F2B8:04DA  8b4606         mov ax, word ptr [bp + 6]
  F2B8:04DD  8b5608         mov dx, word ptr [bp + 8]
  F2B8:04E0  050300         add ax, 3
  F2B8:04E3  52             push dx
  F2B8:04E4  50             push ax
  F2B8:04E5  c45e06         les bx, ptr [bp + 6]
  F2B8:04E8  268a4702       mov al, byte ptr es:[bx + 2]
  F2B8:04EC  2ae4           sub ah, ah
  F2B8:04EE  b104           mov cl, 4
  F2B8:04F0  d3e0           shl ax, cl
  F2B8:04F2  05ec16         add ax, 0x16ec
  F2B8:04F5  1e             push ds
  F2B8:04F6  50             push ax
  F2B8:04F7  9add04baf8     lcall memcpy
  F2B8:04FC  83c40a         add sp, 0xa
  F2B8:04FF  eb52           jmp loc_F2B8_0553
loc_F2B8_0501:
  F2B8:0501  c746fe0000     mov word ptr [bp - 2], 0
  F2B8:0506  eb45           jmp loc_F2B8_054D
loc_F2B8_0508:
  F2B8:0508  c45e06         les bx, ptr [bp + 6]
  F2B8:050B  268a4702       mov al, byte ptr es:[bx + 2]
  F2B8:050F  2ae4           sub ah, ah
  F2B8:0511  b104           mov cl, 4
  F2B8:0513  d3e0           shl ax, cl
  F2B8:0515  0346fe         add ax, word ptr [bp - 2]
  F2B8:0518  93             xchg bx, ax
  F2B8:0519  8a87ec16       mov al, byte ptr [bx + 0x16ec]         ; line_profile
  F2B8:051D  2ae4           sub ah, ah
  F2B8:051F  8b4efe         mov cx, word ptr [bp - 2]
  F2B8:0522  c45e06         les bx, ptr [bp + 6]
  F2B8:0525  03d9           add bx, cx
  F2B8:0527  268a4f03       mov cl, byte ptr es:[bx + 3]
  F2B8:052B  2aed           sub ch, ch
  F2B8:052D  03c1           add ax, cx
  F2B8:052F  8946fc         mov word ptr [bp - 4], ax
  F2B8:0532  d1f8           sar ax, 1
  F2B8:0534  c45e06         les bx, ptr [bp + 6]
  F2B8:0537  268a4f02       mov cl, byte ptr es:[bx + 2]
  F2B8:053B  2aed           sub ch, ch
  F2B8:053D  8bd9           mov bx, cx
  F2B8:053F  b104           mov cl, 4
  F2B8:0541  d3e3           shl bx, cl
  F2B8:0543  035efe         add bx, word ptr [bp - 2]
  F2B8:0546  8887ec16       mov byte ptr [bx + 0x16ec], al         ; line_profile
  F2B8:054A  ff46fe         inc word ptr [bp - 2]
loc_F2B8_054D:
  F2B8:054D  837efe10       cmp word ptr [bp - 2], 0x10
  F2B8:0551  7cb5           jl loc_F2B8_0508
loc_F2B8_0553:
  F2B8:0553  c606501601     mov byte ptr [0x1650], 1               ; reg_D9_new
  F2B8:0558  c6065116d9     mov byte ptr [0x1651], 0xd9
  F2B8:055D  c45e06         les bx, ptr [bp + 6]
  F2B8:0560  268a4701       mov al, byte ptr es:[bx + 1]
  F2B8:0564  8ae0           mov ah, al
  F2B8:0566  2ac0           sub al, al
  F2B8:0568  c45e06         les bx, ptr [bp + 6]
  F2B8:056B  268a4f02       mov cl, byte ptr es:[bx + 2]
  F2B8:056F  2aed           sub ch, ch
  F2B8:0571  0bc1           or ax, cx
  F2B8:0573  a35216         mov word ptr [0x1652], ax              ; reg_D9_value
  F2B8:0576  0e             push cs
  F2B8:0577  e83c2c         call mark_something_new
  F2B8:057A  1f             pop ds
  F2B8:057B  8be5           mov sp, bp
  F2B8:057D  5d             pop bp
  F2B8:057E  cb             retf 

; ---------------- cdb_EC_read_line_profile   linear F30FF
; EC: line profile. Length in bytes 7 and 8
; called from F2B8:03FB
cdb_EC_read_line_profile:
  F2B8:057F  55             push bp
  F2B8:0580  8bec           mov bp, sp
  F2B8:0582  4c             dec sp
  F2B8:0583  4c             dec sp
  F2B8:0584  1e             push ds
  F2B8:0585  b84000         mov ax, 0x40
  F2B8:0588  8ed8           mov ds, ax
  F2B8:058A  8a460d         mov al, byte ptr [bp + 0xd]
  F2B8:058D  8ae0           mov ah, al
  F2B8:058F  2ac0           sub al, al
  F2B8:0591  8946fe         mov word ptr [bp - 2], ax
  F2B8:0594  8a460e         mov al, byte ptr [bp + 0xe]
  F2B8:0597  2ae4           sub ah, ah
  F2B8:0599  0146fe         add word ptr [bp - 2], ax
  F2B8:059C  ff76fe         push word ptr [bp - 2]
  F2B8:059F  b8ec16         mov ax, 0x16ec                         ; line_profile
  F2B8:05A2  1e             push ds
  F2B8:05A3  50             push ax
  F2B8:05A4  2bc0           sub ax, ax
  F2B8:05A6  50             push ax
  F2B8:05A7  9a28036ef2     lcall dma_setup
  F2B8:05AC  ff76fe         push word ptr [bp - 2]
  F2B8:05AF  2bc0           sub ax, ax
  F2B8:05B1  50             push ax
  F2B8:05B2  9a22046ef2     lcall scsi_data_phase
  F2B8:05B7  9a87046ef2     lcall scsi_run_transfer
  F2B8:05BC  2bc0           sub ax, ax
  F2B8:05BE  50             push ax
  F2B8:05BF  9ad7026ef2     lcall scsi_set_status
  F2B8:05C4  83c40e         add sp, 0xe
  F2B8:05C7  1f             pop ds
  F2B8:05C8  8be5           mov sp, bp
  F2B8:05CA  5d             pop bp
  F2B8:05CB  cb             retf 

; ---------------- cdb_E0_write_lut   linear F314C
; E0: writes half of the averaging table
; called from F2B8:03B3
cdb_E0_write_lut:
  F2B8:05CC  55             push bp
  F2B8:05CD  8bec           mov bp, sp
  F2B8:05CF  83ec0e         sub sp, 0xe
  F2B8:05D2  1e             push ds
  F2B8:05D3  b84000         mov ax, 0x40
  F2B8:05D6  8ed8           mov ds, ax
  F2B8:05D8  8a460d         mov al, byte ptr [bp + 0xd]
  F2B8:05DB  8ae0           mov ah, al
  F2B8:05DD  2ac0           sub al, al
  F2B8:05DF  8946fe         mov word ptr [bp - 2], ax
  F2B8:05E2  8a460e         mov al, byte ptr [bp + 0xe]
  F2B8:05E5  2ae4           sub ah, ah
  F2B8:05E7  0146fe         add word ptr [bp - 2], ax
  F2B8:05EA  c746fc0080     mov word ptr [bp - 4], 0x8000
  F2B8:05EF  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:05F2  8ae0           mov ah, al
  F2B8:05F4  2ac0           sub al, al
  F2B8:05F6  8946fa         mov word ptr [bp - 6], ax
  F2B8:05F9  8a460b         mov al, byte ptr [bp + 0xb]
  F2B8:05FC  2ae4           sub ah, ah
  F2B8:05FE  0146fa         add word ptr [bp - 6], ax
  F2B8:0601  8b46fc         mov ax, word ptr [bp - 4]
  F2B8:0604  2bd2           sub dx, dx
  F2B8:0606  b91000         mov cx, 0x10
loc_F2B8_0609:
  F2B8:0609  d1e0           shl ax, 1
  F2B8:060B  d1d2           rcl dx, 1
  F2B8:060D  e2fa           loop loc_F2B8_0609
  F2B8:060F  0346fa         add ax, word ptr [bp - 6]
  F2B8:0612  83d200         adc dx, 0
  F2B8:0615  8946f2         mov word ptr [bp - 0xe], ax
  F2B8:0618  8956f4         mov word ptr [bp - 0xc], dx
  F2B8:061B  837efe00       cmp word ptr [bp - 2], 0
  F2B8:061F  750c           jne loc_F2B8_062D
  F2B8:0621  c746f60000     mov word ptr [bp - 0xa], 0
  F2B8:0626  c746f80100     mov word ptr [bp - 8], 1
  F2B8:062B  eb0b           jmp loc_F2B8_0638
loc_F2B8_062D:
  F2B8:062D  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:0630  2bd2           sub dx, dx
  F2B8:0632  8946f6         mov word ptr [bp - 0xa], ax
  F2B8:0635  8956f8         mov word ptr [bp - 8], dx
loc_F2B8_0638:
  F2B8:0638  807e0800       cmp byte ptr [bp + 8], 0
  F2B8:063C  7505           jne loc_F2B8_0643
  F2B8:063E  b81e00         mov ax, 0x1e
  F2B8:0641  eb03           jmp loc_F2B8_0646
loc_F2B8_0643:
  F2B8:0643  b81f00         mov ax, 0x1f
loc_F2B8_0646:
  F2B8:0646  50             push ax
  F2B8:0647  9a480ad9f5     lcall select_bank
loc_F2B8_064C:
  F2B8:064C  ba5001         mov dx, 0x150
  F2B8:064F  ec             in al, dx                              ; port 0150 status_in
  F2B8:0650  a880           test al, 0x80
  F2B8:0652  74f8           je loc_F2B8_064C
  F2B8:0654  ff76fe         push word ptr [bp - 2]
  F2B8:0657  ff76f4         push word ptr [bp - 0xc]
  F2B8:065A  ff76f2         push word ptr [bp - 0xe]
  F2B8:065D  b80100         mov ax, 1
  F2B8:0660  50             push ax
  F2B8:0661  9a28036ef2     lcall dma_setup
  F2B8:0666  ff76f8         push word ptr [bp - 8]
  F2B8:0669  ff76f6         push word ptr [bp - 0xa]
  F2B8:066C  b80100         mov ax, 1
  F2B8:066F  50             push ax
  F2B8:0670  9a54046ef2     lcall scsi_data_phase_long
  F2B8:0675  9a87046ef2     lcall scsi_run_transfer
  F2B8:067A  b88000         mov ax, 0x80
  F2B8:067D  50             push ax
  F2B8:067E  9a480ad9f5     lcall select_bank
  F2B8:0683  2bc0           sub ax, ax
  F2B8:0685  50             push ax
  F2B8:0686  9ad7026ef2     lcall scsi_set_status
  F2B8:068B  83c414         add sp, 0x14
  F2B8:068E  1f             pop ds
  F2B8:068F  8be5           mov sp, bp
  F2B8:0691  5d             pop bp
  F2B8:0692  cb             retf 

; ---------------- cdb_E8_read_image   linear F3213
; E8: reads the image memory
; called from F2B8:03CB
cdb_E8_read_image:
  F2B8:0693  55             push bp
  F2B8:0694  8bec           mov bp, sp
  F2B8:0696  83ec14         sub sp, 0x14
  F2B8:0699  1e             push ds
  F2B8:069A  b84000         mov ax, 0x40
  F2B8:069D  8ed8           mov ds, ax
  F2B8:069F  8a4609         mov al, byte ptr [bp + 9]
  F2B8:06A2  2ae4           sub ah, ah
  F2B8:06A4  d1e8           shr ax, 1
  F2B8:06A6  d1e8           shr ax, 1
  F2B8:06A8  8846f1         mov byte ptr [bp - 0xf], al
  F2B8:06AB  807e0903       cmp byte ptr [bp + 9], 3
  F2B8:06AF  7604           jbe loc_F2B8_06B5
  F2B8:06B1  80660903       and byte ptr [bp + 9], 3
loc_F2B8_06B5:
  F2B8:06B5  8a460d         mov al, byte ptr [bp + 0xd]
  F2B8:06B8  8ae0           mov ah, al
  F2B8:06BA  2ac0           sub al, al
  F2B8:06BC  8946fe         mov word ptr [bp - 2], ax
  F2B8:06BF  8a460e         mov al, byte ptr [bp + 0xe]
  F2B8:06C2  2ae4           sub ah, ah
  F2B8:06C4  0146fe         add word ptr [bp - 2], ax
  F2B8:06C7  8a4609         mov al, byte ptr [bp + 9]
  F2B8:06CA  2ae4           sub ah, ah
  F2B8:06CC  b10c           mov cl, 0xc
  F2B8:06CE  d3e0           shl ax, cl
  F2B8:06D0  8946f8         mov word ptr [bp - 8], ax
  F2B8:06D3  816ef80080     sub word ptr [bp - 8], 0x8000
  F2B8:06D8  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:06DB  8ae0           mov ah, al
  F2B8:06DD  2ac0           sub al, al
  F2B8:06DF  8946f6         mov word ptr [bp - 0xa], ax
  F2B8:06E2  8a460b         mov al, byte ptr [bp + 0xb]
  F2B8:06E5  2ae4           sub ah, ah
  F2B8:06E7  0146f6         add word ptr [bp - 0xa], ax
  F2B8:06EA  8b46f8         mov ax, word ptr [bp - 8]
  F2B8:06ED  2bd2           sub dx, dx
  F2B8:06EF  b91000         mov cx, 0x10
loc_F2B8_06F2:
  F2B8:06F2  d1e0           shl ax, 1
  F2B8:06F4  d1d2           rcl dx, 1
  F2B8:06F6  e2fa           loop loc_F2B8_06F2
  F2B8:06F8  0346f6         add ax, word ptr [bp - 0xa]
  F2B8:06FB  83d200         adc dx, 0
  F2B8:06FE  8946ec         mov word ptr [bp - 0x14], ax
  F2B8:0701  8956ee         mov word ptr [bp - 0x12], dx
  F2B8:0704  837efe00       cmp word ptr [bp - 2], 0
  F2B8:0708  750c           jne loc_F2B8_0716
  F2B8:070A  c746f20000     mov word ptr [bp - 0xe], 0
  F2B8:070F  c746f40100     mov word ptr [bp - 0xc], 1
  F2B8:0714  eb0b           jmp loc_F2B8_0721
loc_F2B8_0716:
  F2B8:0716  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:0719  2bd2           sub dx, dx
  F2B8:071B  8946f2         mov word ptr [bp - 0xe], ax
  F2B8:071E  8956f4         mov word ptr [bp - 0xc], dx
loc_F2B8_0721:
  F2B8:0721  9a1a0bd9f5     lcall port218_bit3_on
  F2B8:0726  ff76f1         push word ptr [bp - 0xf]
  F2B8:0729  9a480ad9f5     lcall select_bank
  F2B8:072E  44             inc sp
  F2B8:072F  44             inc sp
loc_F2B8_0730:
  F2B8:0730  ba5001         mov dx, 0x150
  F2B8:0733  ec             in al, dx                              ; port 0150 status_in
  F2B8:0734  a880           test al, 0x80
  F2B8:0736  74f8           je loc_F2B8_0730
  F2B8:0738  807e0903       cmp byte ptr [bp + 9], 3
  F2B8:073C  7517           jne loc_F2B8_0755
  F2B8:073E  8b46f6         mov ax, word ptr [bp - 0xa]
  F2B8:0741  2bd2           sub dx, dx
  F2B8:0743  0346f2         add ax, word ptr [bp - 0xe]
  F2B8:0746  1356f4         adc dx, word ptr [bp - 0xc]
  F2B8:0749  83fa01         cmp dx, 1
  F2B8:074C  772b           ja loc_F2B8_0779
  F2B8:074E  7505           jne loc_F2B8_0755
  F2B8:0750  3d0000         cmp ax, 0
  F2B8:0753  7724           ja loc_F2B8_0779
loc_F2B8_0755:
  F2B8:0755  ff76fe         push word ptr [bp - 2]
  F2B8:0758  ff76ee         push word ptr [bp - 0x12]
  F2B8:075B  ff76ec         push word ptr [bp - 0x14]
  F2B8:075E  2bc0           sub ax, ax
  F2B8:0760  50             push ax
  F2B8:0761  9a28036ef2     lcall dma_setup
  F2B8:0766  ff76f4         push word ptr [bp - 0xc]
  F2B8:0769  ff76f2         push word ptr [bp - 0xe]
  F2B8:076C  2bc0           sub ax, ax
  F2B8:076E  50             push ax
  F2B8:076F  9a54046ef2     lcall scsi_data_phase_long
  F2B8:0774  83c40e         add sp, 0xe
  F2B8:0777  eb65           jmp loc_F2B8_07DE
loc_F2B8_0779:
  F2B8:0779  2bc0           sub ax, ax
  F2B8:077B  2b46f6         sub ax, word ptr [bp - 0xa]
  F2B8:077E  8946fc         mov word ptr [bp - 4], ax
  F2B8:0781  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:0784  2b46fc         sub ax, word ptr [bp - 4]
  F2B8:0787  8946fa         mov word ptr [bp - 6], ax
  F2B8:078A  ff76fc         push word ptr [bp - 4]
  F2B8:078D  ff76ee         push word ptr [bp - 0x12]
  F2B8:0790  ff76ec         push word ptr [bp - 0x14]
  F2B8:0793  2bc0           sub ax, ax
  F2B8:0795  50             push ax
  F2B8:0796  9a28036ef2     lcall dma_setup
  F2B8:079B  ff76fc         push word ptr [bp - 4]
  F2B8:079E  2bc0           sub ax, ax
  F2B8:07A0  50             push ax
  F2B8:07A1  9a54046ef2     lcall scsi_data_phase_long
  F2B8:07A6  9a87046ef2     lcall scsi_run_transfer
  F2B8:07AB  8a46f1         mov al, byte ptr [bp - 0xf]
  F2B8:07AE  40             inc ax
  F2B8:07AF  50             push ax
  F2B8:07B0  9a480ad9f5     lcall select_bank
  F2B8:07B5  c746ec0000     mov word ptr [bp - 0x14], 0
  F2B8:07BA  c746ee0080     mov word ptr [bp - 0x12], 0x8000
  F2B8:07BF  ff76fa         push word ptr [bp - 6]
  F2B8:07C2  ff76ee         push word ptr [bp - 0x12]
  F2B8:07C5  ff76ec         push word ptr [bp - 0x14]
  F2B8:07C8  2bc0           sub ax, ax
  F2B8:07CA  50             push ax
  F2B8:07CB  9a28036ef2     lcall dma_setup
  F2B8:07D0  ff76fa         push word ptr [bp - 6]
  F2B8:07D3  2bc0           sub ax, ax
  F2B8:07D5  50             push ax
  F2B8:07D6  9a54046ef2     lcall scsi_data_phase_long
  F2B8:07DB  83c41a         add sp, 0x1a
loc_F2B8_07DE:
  F2B8:07DE  9a87046ef2     lcall scsi_run_transfer
  F2B8:07E3  b88000         mov ax, 0x80
  F2B8:07E6  50             push ax
  F2B8:07E7  9a480ad9f5     lcall select_bank
  F2B8:07EC  9a3005d9f5     lcall get_memory_mode
  F2B8:07F1  50             push ax
  F2B8:07F2  9a0005d9f5     lcall set_memory_mode
  F2B8:07F7  2bc0           sub ax, ax
  F2B8:07F9  50             push ax
  F2B8:07FA  9ad7026ef2     lcall scsi_set_status
  F2B8:07FF  83c406         add sp, 6
  F2B8:0802  1f             pop ds
  F2B8:0803  8be5           mov sp, bp
  F2B8:0805  5d             pop bp
  F2B8:0806  cb             retf 

; ---------------- cdb_EA_write_image   linear F3387
; EA: writes the image memory
; called from F2B8:03E3
cdb_EA_write_image:
  F2B8:0807  55             push bp
  F2B8:0808  8bec           mov bp, sp
  F2B8:080A  83ec14         sub sp, 0x14
  F2B8:080D  1e             push ds
  F2B8:080E  b84000         mov ax, 0x40
  F2B8:0811  8ed8           mov ds, ax
  F2B8:0813  8a4609         mov al, byte ptr [bp + 9]
  F2B8:0816  2ae4           sub ah, ah
  F2B8:0818  d1e8           shr ax, 1
  F2B8:081A  d1e8           shr ax, 1
  F2B8:081C  8846f1         mov byte ptr [bp - 0xf], al
  F2B8:081F  807e0903       cmp byte ptr [bp + 9], 3
  F2B8:0823  7604           jbe loc_F2B8_0829
  F2B8:0825  80660903       and byte ptr [bp + 9], 3
loc_F2B8_0829:
  F2B8:0829  8a460d         mov al, byte ptr [bp + 0xd]
  F2B8:082C  8ae0           mov ah, al
  F2B8:082E  2ac0           sub al, al
  F2B8:0830  8946fe         mov word ptr [bp - 2], ax
  F2B8:0833  8a460e         mov al, byte ptr [bp + 0xe]
  F2B8:0836  2ae4           sub ah, ah
  F2B8:0838  0146fe         add word ptr [bp - 2], ax
  F2B8:083B  8a4609         mov al, byte ptr [bp + 9]
  F2B8:083E  2ae4           sub ah, ah
  F2B8:0840  b10c           mov cl, 0xc
  F2B8:0842  d3e0           shl ax, cl
  F2B8:0844  8946f8         mov word ptr [bp - 8], ax
  F2B8:0847  816ef80080     sub word ptr [bp - 8], 0x8000
  F2B8:084C  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:084F  8ae0           mov ah, al
  F2B8:0851  2ac0           sub al, al
  F2B8:0853  8946f6         mov word ptr [bp - 0xa], ax
  F2B8:0856  8a460b         mov al, byte ptr [bp + 0xb]
  F2B8:0859  2ae4           sub ah, ah
  F2B8:085B  0146f6         add word ptr [bp - 0xa], ax
  F2B8:085E  8b46f8         mov ax, word ptr [bp - 8]
  F2B8:0861  2bd2           sub dx, dx
  F2B8:0863  b91000         mov cx, 0x10
loc_F2B8_0866:
  F2B8:0866  d1e0           shl ax, 1
  F2B8:0868  d1d2           rcl dx, 1
  F2B8:086A  e2fa           loop loc_F2B8_0866
  F2B8:086C  0346f6         add ax, word ptr [bp - 0xa]
  F2B8:086F  83d200         adc dx, 0
  F2B8:0872  8946ec         mov word ptr [bp - 0x14], ax
  F2B8:0875  8956ee         mov word ptr [bp - 0x12], dx
  F2B8:0878  837efe00       cmp word ptr [bp - 2], 0
  F2B8:087C  750c           jne loc_F2B8_088A
  F2B8:087E  c746f20000     mov word ptr [bp - 0xe], 0
  F2B8:0883  c746f40100     mov word ptr [bp - 0xc], 1
  F2B8:0888  eb0b           jmp loc_F2B8_0895
loc_F2B8_088A:
  F2B8:088A  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:088D  2bd2           sub dx, dx
  F2B8:088F  8946f2         mov word ptr [bp - 0xe], ax
  F2B8:0892  8956f4         mov word ptr [bp - 0xc], dx
loc_F2B8_0895:
  F2B8:0895  b80100         mov ax, 1
  F2B8:0898  50             push ax
  F2B8:0899  9a0005d9f5     lcall set_memory_mode
  F2B8:089E  ff76f1         push word ptr [bp - 0xf]
  F2B8:08A1  9a480ad9f5     lcall select_bank
  F2B8:08A6  83c404         add sp, 4
loc_F2B8_08A9:
  F2B8:08A9  ba5001         mov dx, 0x150
  F2B8:08AC  ec             in al, dx                              ; port 0150 status_in
  F2B8:08AD  a880           test al, 0x80
  F2B8:08AF  74f8           je loc_F2B8_08A9
  F2B8:08B1  807e0903       cmp byte ptr [bp + 9], 3
  F2B8:08B5  7517           jne loc_F2B8_08CE
  F2B8:08B7  8b46f6         mov ax, word ptr [bp - 0xa]
  F2B8:08BA  2bd2           sub dx, dx
  F2B8:08BC  0346f2         add ax, word ptr [bp - 0xe]
  F2B8:08BF  1356f4         adc dx, word ptr [bp - 0xc]
  F2B8:08C2  83fa01         cmp dx, 1
  F2B8:08C5  772d           ja loc_F2B8_08F4
  F2B8:08C7  7505           jne loc_F2B8_08CE
  F2B8:08C9  3d0000         cmp ax, 0
  F2B8:08CC  7726           ja loc_F2B8_08F4
loc_F2B8_08CE:
  F2B8:08CE  ff76fe         push word ptr [bp - 2]
  F2B8:08D1  ff76ee         push word ptr [bp - 0x12]
  F2B8:08D4  ff76ec         push word ptr [bp - 0x14]
  F2B8:08D7  b80100         mov ax, 1
  F2B8:08DA  50             push ax
  F2B8:08DB  9a28036ef2     lcall dma_setup
  F2B8:08E0  ff76f4         push word ptr [bp - 0xc]
  F2B8:08E3  ff76f2         push word ptr [bp - 0xe]
  F2B8:08E6  b80100         mov ax, 1
  F2B8:08E9  50             push ax
  F2B8:08EA  9a54046ef2     lcall scsi_data_phase_long
  F2B8:08EF  83c40e         add sp, 0xe
  F2B8:08F2  eb69           jmp loc_F2B8_095D
loc_F2B8_08F4:
  F2B8:08F4  2bc0           sub ax, ax
  F2B8:08F6  2b46f6         sub ax, word ptr [bp - 0xa]
  F2B8:08F9  8946fc         mov word ptr [bp - 4], ax
  F2B8:08FC  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:08FF  2b46fc         sub ax, word ptr [bp - 4]
  F2B8:0902  8946fa         mov word ptr [bp - 6], ax
  F2B8:0905  ff76fc         push word ptr [bp - 4]
  F2B8:0908  ff76ee         push word ptr [bp - 0x12]
  F2B8:090B  ff76ec         push word ptr [bp - 0x14]
  F2B8:090E  b80100         mov ax, 1
  F2B8:0911  50             push ax
  F2B8:0912  9a28036ef2     lcall dma_setup
  F2B8:0917  ff76fc         push word ptr [bp - 4]
  F2B8:091A  b80100         mov ax, 1
  F2B8:091D  50             push ax
  F2B8:091E  9a54046ef2     lcall scsi_data_phase_long
  F2B8:0923  9a87046ef2     lcall scsi_run_transfer
  F2B8:0928  8a46f1         mov al, byte ptr [bp - 0xf]
  F2B8:092B  40             inc ax
  F2B8:092C  50             push ax
  F2B8:092D  9a480ad9f5     lcall select_bank
  F2B8:0932  c746ec0000     mov word ptr [bp - 0x14], 0
  F2B8:0937  c746ee0080     mov word ptr [bp - 0x12], 0x8000
  F2B8:093C  ff76fa         push word ptr [bp - 6]
  F2B8:093F  ff76ee         push word ptr [bp - 0x12]
  F2B8:0942  ff76ec         push word ptr [bp - 0x14]
  F2B8:0945  b80100         mov ax, 1
  F2B8:0948  50             push ax
  F2B8:0949  9a28036ef2     lcall dma_setup
  F2B8:094E  ff76fa         push word ptr [bp - 6]
  F2B8:0951  b80100         mov ax, 1
  F2B8:0954  50             push ax
  F2B8:0955  9a54046ef2     lcall scsi_data_phase_long
  F2B8:095A  83c41a         add sp, 0x1a
loc_F2B8_095D:
  F2B8:095D  9a87046ef2     lcall scsi_run_transfer
  F2B8:0962  b88000         mov ax, 0x80
  F2B8:0965  50             push ax
  F2B8:0966  9a480ad9f5     lcall select_bank
  F2B8:096B  2bc0           sub ax, ax
  F2B8:096D  50             push ax
  F2B8:096E  9ad7026ef2     lcall scsi_set_status
  F2B8:0973  83c404         add sp, 4
  F2B8:0976  1f             pop ds
  F2B8:0977  8be5           mov sp, bp
  F2B8:0979  5d             pop bp
  F2B8:097A  cb             retf 

; ---------------- cdb_DC_read_port   linear F34FB
; DC: reads any port
; called from F2B8:0384
cdb_DC_read_port:
  F2B8:097B  55             push bp
  F2B8:097C  8bec           mov bp, sp
  F2B8:097E  4c             dec sp
  F2B8:097F  4c             dec sp
  F2B8:0980  1e             push ds
  F2B8:0981  b84000         mov ax, 0x40
  F2B8:0984  8ed8           mov ds, ax
  F2B8:0986  8a4606         mov al, byte ptr [bp + 6]
  F2B8:0989  2ae4           sub ah, ah
  F2B8:098B  8946fe         mov word ptr [bp - 2], ax
  F2B8:098E  b108           mov cl, 8
  F2B8:0990  d366fe         shl word ptr [bp - 2], cl
  F2B8:0993  8a4607         mov al, byte ptr [bp + 7]
  F2B8:0996  2ae4           sub ah, ah
  F2B8:0998  0146fe         add word ptr [bp - 2], ax
  F2B8:099B  807e0500       cmp byte ptr [bp + 5], 0
  F2B8:099F  7507           jne loc_F2B8_09A8
  F2B8:09A1  8b56fe         mov dx, word ptr [bp - 2]
  F2B8:09A4  ec             in al, dx                              ; port ?
  F2B8:09A5  98             cwde 
  F2B8:09A6  eb0a           jmp loc_F2B8_09B2
loc_F2B8_09A8:
  F2B8:09A8  807e0501       cmp byte ptr [bp + 5], 1
  F2B8:09AC  7507           jne loc_F2B8_09B5
  F2B8:09AE  8b56fe         mov dx, word ptr [bp - 2]
  F2B8:09B1  ed             in ax, dx                              ; port ?
loc_F2B8_09B2:
  F2B8:09B2  a37019         mov word ptr [0x1970], ax              ; dc_buffer
loc_F2B8_09B5:
  F2B8:09B5  8a4608         mov al, byte ptr [bp + 8]
  F2B8:09B8  2ae4           sub ah, ah
  F2B8:09BA  50             push ax
  F2B8:09BB  b87019         mov ax, 0x1970                         ; dc_buffer
  F2B8:09BE  1e             push ds
  F2B8:09BF  50             push ax
  F2B8:09C0  2bc0           sub ax, ax
  F2B8:09C2  50             push ax
  F2B8:09C3  9a28036ef2     lcall dma_setup
  F2B8:09C8  8a4608         mov al, byte ptr [bp + 8]
  F2B8:09CB  2ae4           sub ah, ah
  F2B8:09CD  50             push ax
  F2B8:09CE  2bc0           sub ax, ax
  F2B8:09D0  50             push ax
  F2B8:09D1  9a22046ef2     lcall scsi_data_phase
  F2B8:09D6  9a87046ef2     lcall scsi_run_transfer
  F2B8:09DB  2bc0           sub ax, ax
  F2B8:09DD  50             push ax
  F2B8:09DE  9ad7026ef2     lcall scsi_set_status
  F2B8:09E3  83c40e         add sp, 0xe
  F2B8:09E6  1f             pop ds
  F2B8:09E7  8be5           mov sp, bp
  F2B8:09E9  5d             pop bp
  F2B8:09EA  c3             ret 

; ---------------- cdb_DD_write_port   linear F356B
; DD: writes any port
; called from F2B8:039B
cdb_DD_write_port:
  F2B8:09EB  55             push bp
  F2B8:09EC  8bec           mov bp, sp
  F2B8:09EE  83ec04         sub sp, 4
  F2B8:09F1  1e             push ds
  F2B8:09F2  b84000         mov ax, 0x40
  F2B8:09F5  8ed8           mov ds, ax
  F2B8:09F7  8a4608         mov al, byte ptr [bp + 8]
  F2B8:09FA  2ae4           sub ah, ah
  F2B8:09FC  50             push ax
  F2B8:09FD  b87219         mov ax, 0x1972                         ; dd_buffer
  F2B8:0A00  1e             push ds
  F2B8:0A01  50             push ax
  F2B8:0A02  b80100         mov ax, 1
  F2B8:0A05  50             push ax
  F2B8:0A06  9a28036ef2     lcall dma_setup
  F2B8:0A0B  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0A0E  2ae4           sub ah, ah
  F2B8:0A10  50             push ax
  F2B8:0A11  b80100         mov ax, 1
  F2B8:0A14  50             push ax
  F2B8:0A15  9a22046ef2     lcall scsi_data_phase
  F2B8:0A1A  9a87046ef2     lcall scsi_run_transfer
  F2B8:0A1F  8a4606         mov al, byte ptr [bp + 6]
  F2B8:0A22  2ae4           sub ah, ah
  F2B8:0A24  8946fe         mov word ptr [bp - 2], ax
  F2B8:0A27  b108           mov cl, 8
  F2B8:0A29  d366fe         shl word ptr [bp - 2], cl
  F2B8:0A2C  8a4607         mov al, byte ptr [bp + 7]
  F2B8:0A2F  2ae4           sub ah, ah
  F2B8:0A31  0146fe         add word ptr [bp - 2], ax
  F2B8:0A34  807e0500       cmp byte ptr [bp + 5], 0
  F2B8:0A38  7509           jne loc_F2B8_0A43
  F2B8:0A3A  8b56fe         mov dx, word ptr [bp - 2]
  F2B8:0A3D  a07219         mov al, byte ptr [0x1972]              ; dd_buffer
  F2B8:0A40  ee             out dx, al                             ; port ?
  F2B8:0A41  eb22           jmp loc_F2B8_0A65
loc_F2B8_0A43:
  F2B8:0A43  807e0501       cmp byte ptr [bp + 5], 1
  F2B8:0A47  751c           jne loc_F2B8_0A65
  F2B8:0A49  a07319         mov al, byte ptr [0x1973]
  F2B8:0A4C  2ae4           sub ah, ah
  F2B8:0A4E  8946fc         mov word ptr [bp - 4], ax
  F2B8:0A51  b108           mov cl, 8
  F2B8:0A53  d366fc         shl word ptr [bp - 4], cl
  F2B8:0A56  a07219         mov al, byte ptr [0x1972]              ; dd_buffer
  F2B8:0A59  2ae4           sub ah, ah
  F2B8:0A5B  0146fc         add word ptr [bp - 4], ax
  F2B8:0A5E  8b56fe         mov dx, word ptr [bp - 2]
  F2B8:0A61  8b46fc         mov ax, word ptr [bp - 4]
  F2B8:0A64  ef             out dx, ax                             ; port ?
loc_F2B8_0A65:
  F2B8:0A65  2bc0           sub ax, ax
  F2B8:0A67  50             push ax
  F2B8:0A68  9ad7026ef2     lcall scsi_set_status
  F2B8:0A6D  83c40e         add sp, 0xe
  F2B8:0A70  1f             pop ds
  F2B8:0A71  8be5           mov sp, bp
  F2B8:0A73  5d             pop bp
  F2B8:0A74  c3             ret 

; ---------------- cdb_00_test_ready   linear F35F5
; 00: always good, also when the bus stands still
; called from F2B8:01FC
cdb_00_test_ready:
  F2B8:0A75  55             push bp
  F2B8:0A76  8bec           mov bp, sp
  F2B8:0A78  1e             push ds
  F2B8:0A79  b84000         mov ax, 0x40
  F2B8:0A7C  8ed8           mov ds, ax
  F2B8:0A7E  2bc0           sub ax, ax
  F2B8:0A80  50             push ax
  F2B8:0A81  9ad7026ef2     lcall scsi_set_status
  F2B8:0A86  44             inc sp
  F2B8:0A87  44             inc sp
  F2B8:0A88  1f             pop ds
  F2B8:0A89  5d             pop bp
  F2B8:0A8A  c3             ret 

; ---------------- set_first_poll   linear F360B
; set at start-up
; called from F000:21AA, F2B8:0AD9
set_first_poll:
  F2B8:0A8B  55             push bp
  F2B8:0A8C  8bec           mov bp, sp
  F2B8:0A8E  1e             push ds
  F2B8:0A8F  b84000         mov ax, 0x40
  F2B8:0A92  8ed8           mov ds, ax
  F2B8:0A94  8b4606         mov ax, word ptr [bp + 6]
  F2B8:0A97  a38c00         mov word ptr [0x8c], ax                ; first_poll
  F2B8:0A9A  1f             pop ds
  F2B8:0A9B  5d             pop bp
  F2B8:0A9C  cb             retf 

; ---------------- is_first_poll   linear F361D
; the same, read
; called from F2B8:0AB6
is_first_poll:
  F2B8:0A9D  55             push bp
  F2B8:0A9E  8bec           mov bp, sp
  F2B8:0AA0  1e             push ds
  F2B8:0AA1  b84000         mov ax, 0x40
  F2B8:0AA4  8ed8           mov ds, ax
  F2B8:0AA6  a18c00         mov ax, word ptr [0x8c]                ; first_poll
  F2B8:0AA9  1f             pop ds
  F2B8:0AAA  5d             pop bp
  F2B8:0AAB  cb             retf 

; ---------------- cdb_02_anything_new   linear F362C
; 02: check condition with sense 6/29 the first time, later 9/80 if a register is new, else good
; called from F2B8:0202
cdb_02_anything_new:
  F2B8:0AAC  55             push bp
  F2B8:0AAD  8bec           mov bp, sp
  F2B8:0AAF  1e             push ds
  F2B8:0AB0  b84000         mov ax, 0x40
  F2B8:0AB3  8ed8           mov ds, ax
  F2B8:0AB5  0e             push cs
  F2B8:0AB6  e8e4ff         call is_first_poll
  F2B8:0AB9  3d0100         cmp ax, 1
  F2B8:0ABC  7520           jne loc_F2B8_0ADE
  F2B8:0ABE  c70688000600   mov word ptr [0x88], 6                 ; sense_key
  F2B8:0AC4  c7068a002900   mov word ptr [0x8a], 0x29              ; sense_code
  F2B8:0ACA  b80200         mov ax, 2
  F2B8:0ACD  50             push ax
  F2B8:0ACE  9ad7026ef2     lcall scsi_set_status
  F2B8:0AD3  44             inc sp
  F2B8:0AD4  44             inc sp
  F2B8:0AD5  2bc0           sub ax, ax
  F2B8:0AD7  50             push ax
  F2B8:0AD8  0e             push cs
  F2B8:0AD9  e8afff         call set_first_poll
  F2B8:0ADC  eb20           jmp loc_F2B8_0AFE
loc_F2B8_0ADE:
  F2B8:0ADE  0e             push cs
  F2B8:0ADF  e8e526         call is_something_new
  F2B8:0AE2  0bc0           or ax, ax
  F2B8:0AE4  7410           je loc_F2B8_0AF6
  F2B8:0AE6  c70688000900   mov word ptr [0x88], 9                 ; sense_key
  F2B8:0AEC  c7068a008000   mov word ptr [0x8a], 0x80              ; sense_code
  F2B8:0AF2  b80200         mov ax, 2
  F2B8:0AF5  a92bc0         test ax, 0xc02b                        ; loc_F2B8_0AF6 is inside: sub ax, ax
  F2B8:0AF8  50             push ax
  F2B8:0AF9  9ad7026ef2     lcall scsi_set_status
loc_F2B8_0AFE:
  F2B8:0AFE  44             inc sp
  F2B8:0AFF  44             inc sp
  F2B8:0B00  1f             pop ds
  F2B8:0B01  5d             pop bp
  F2B8:0B02  c3             ret 

; ---------------- cdb_03_request_sense   linear F3683
; 03: sense data of 18 bytes, then clears the code
; called from F2B8:0211
cdb_03_request_sense:
  F2B8:0B03  55             push bp
  F2B8:0B04  8bec           mov bp, sp
  F2B8:0B06  1e             push ds
  F2B8:0B07  b84000         mov ax, 0x40
  F2B8:0B0A  8ed8           mov ds, ax
  F2B8:0B0C  a08800         mov al, byte ptr [0x88]                ; sense_key
  F2B8:0B0F  a29000         mov byte ptr [0x90], al                ; sense_key_copy
  F2B8:0B12  a08a00         mov al, byte ptr [0x8a]                ; sense_code
  F2B8:0B15  a29a00         mov byte ptr [0x9a], al                ; sense_code_copy
  F2B8:0B18  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0B1B  2ae4           sub ah, ah
  F2B8:0B1D  50             push ax
  F2B8:0B1E  b88e00         mov ax, 0x8e                           ; sense_data
  F2B8:0B21  1e             push ds
  F2B8:0B22  50             push ax
  F2B8:0B23  2bc0           sub ax, ax
  F2B8:0B25  50             push ax
  F2B8:0B26  9a28036ef2     lcall dma_setup
  F2B8:0B2B  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0B2E  2ae4           sub ah, ah
  F2B8:0B30  50             push ax
  F2B8:0B31  2bc0           sub ax, ax
  F2B8:0B33  50             push ax
  F2B8:0B34  9a22046ef2     lcall scsi_data_phase
  F2B8:0B39  9a87046ef2     lcall scsi_run_transfer
  F2B8:0B3E  2bc0           sub ax, ax
  F2B8:0B40  50             push ax
  F2B8:0B41  9ad7026ef2     lcall scsi_set_status
  F2B8:0B46  83c40e         add sp, 0xe
  F2B8:0B49  c70688000000   mov word ptr [0x88], 0                 ; sense_key
  F2B8:0B4F  c7068a000000   mov word ptr [0x8a], 0                 ; sense_code
  F2B8:0B55  1f             pop ds
  F2B8:0B56  5d             pop bp
  F2B8:0B57  c3             ret 

; ---------------- cdb_12_inquiry   linear F36D8
; 12: inquiry. With a LUN it gives another name
; called from F2B8:0228
cdb_12_inquiry:
  F2B8:0B58  55             push bp
  F2B8:0B59  8bec           mov bp, sp
  F2B8:0B5B  1e             push ds
  F2B8:0B5C  b84000         mov ax, 0x40
  F2B8:0B5F  8ed8           mov ds, ax
  F2B8:0B61  f64605e0       test byte ptr [bp + 5], 0xe0
  F2B8:0B65  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0B68  7508           jne loc_F2B8_0B72
  F2B8:0B6A  2ae4           sub ah, ah
  F2B8:0B6C  50             push ax
  F2B8:0B6D  b8a000         mov ax, 0xa0
  F2B8:0B70  eb06           jmp loc_F2B8_0B78
loc_F2B8_0B72:
  F2B8:0B72  2ae4           sub ah, ah
  F2B8:0B74  50             push ax
  F2B8:0B75  b8c400         mov ax, 0xc4                           ; inquiry_data_2
loc_F2B8_0B78:
  F2B8:0B78  1e             push ds
  F2B8:0B79  50             push ax
  F2B8:0B7A  2bc0           sub ax, ax
  F2B8:0B7C  50             push ax
  F2B8:0B7D  9a28036ef2     lcall dma_setup
  F2B8:0B82  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0B85  2ae4           sub ah, ah
  F2B8:0B87  50             push ax
  F2B8:0B88  2bc0           sub ax, ax
  F2B8:0B8A  50             push ax
  F2B8:0B8B  9a22046ef2     lcall scsi_data_phase
  F2B8:0B90  9a87046ef2     lcall scsi_run_transfer
  F2B8:0B95  2bc0           sub ax, ax
  F2B8:0B97  50             push ax
  F2B8:0B98  9ad7026ef2     lcall scsi_set_status
  F2B8:0B9D  83c40e         add sp, 0xe
  F2B8:0BA0  1f             pop ds
  F2B8:0BA1  5d             pop bp
  F2B8:0BA2  c3             ret 

; ---------------- cdb_C0_bus_send_2   linear F3723
; C0 with 2 bytes: takes them from the PC and sends them on the bus. 77E0 and 77E1 also start and stop the watchdog
; called from F2B8:023A
cdb_C0_bus_send_2:
  F2B8:0BA3  55             push bp
  F2B8:0BA4  8bec           mov bp, sp
  F2B8:0BA6  4c             dec sp
  F2B8:0BA7  4c             dec sp
  F2B8:0BA8  1e             push ds
  F2B8:0BA9  b84000         mov ax, 0x40
  F2B8:0BAC  8ed8           mov ds, ax
  F2B8:0BAE  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0BB1  2ae4           sub ah, ah
  F2B8:0BB3  50             push ax
  F2B8:0BB4  b87419         mov ax, 0x1974                         ; c0_buffer_2
  F2B8:0BB7  1e             push ds
  F2B8:0BB8  50             push ax
  F2B8:0BB9  b80100         mov ax, 1
  F2B8:0BBC  50             push ax
  F2B8:0BBD  9a28036ef2     lcall dma_setup
  F2B8:0BC2  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0BC5  2ae4           sub ah, ah
  F2B8:0BC7  50             push ax
  F2B8:0BC8  b80100         mov ax, 1
  F2B8:0BCB  50             push ax
  F2B8:0BCC  9a22046ef2     lcall scsi_data_phase
  F2B8:0BD1  9a87046ef2     lcall scsi_run_transfer
  F2B8:0BD6  b87419         mov ax, 0x1974                         ; c0_buffer_2
  F2B8:0BD9  1e             push ds
  F2B8:0BDA  50             push ax
  F2B8:0BDB  9a2800b5f6     lcall read_word_argument
  F2B8:0BE0  8946fe         mov word ptr [bp - 2], ax
  F2B8:0BE3  817efee077     cmp word ptr [bp - 2], 0x77e0
  F2B8:0BE8  7507           jne loc_F2B8_0BF1
  F2B8:0BEA  9aa31f00f0     lcall pc_watchdog_start
  F2B8:0BEF  eb0c           jmp loc_F2B8_0BFD
loc_F2B8_0BF1:
  F2B8:0BF1  817efee177     cmp word ptr [bp - 2], 0x77e1
  F2B8:0BF6  7505           jne loc_F2B8_0BFD
  F2B8:0BF8  9ac11f00f0     lcall pc_watchdog_stop
loc_F2B8_0BFD:
  F2B8:0BFD  ff76fe         push word ptr [bp - 2]
  F2B8:0C00  0e             push cs
  F2B8:0C01  e81b00         call bus_send_2_checked
  F2B8:0C04  0bc0           or ax, ax
  F2B8:0C06  7504           jne loc_F2B8_0C0C
  F2B8:0C08  b80800         mov ax, 8
  F2B8:0C0B  a92bc0         test ax, 0xc02b                        ; loc_F2B8_0C0C is inside: sub ax, ax
  F2B8:0C0E  50             push ax
  F2B8:0C0F  9ad7026ef2     lcall scsi_set_status
  F2B8:0C14  83c414         add sp, 0x14
  F2B8:0C17  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:0C1A  1f             pop ds
  F2B8:0C1B  8be5           mov sp, bp
  F2B8:0C1D  5d             pop bp
  F2B8:0C1E  c3             ret 

; ---------------- bus_send_2_checked   linear F379F
; Puts 2 bytes in the bus queue. 1 = done, 0 = full
; called from F000:0C2B, F000:0C55, F2B8:0C01
bus_send_2_checked:
  F2B8:0C1F  55             push bp
  F2B8:0C20  8bec           mov bp, sp
  F2B8:0C22  1e             push ds
  F2B8:0C23  b84000         mov ax, 0x40
  F2B8:0C26  8ed8           mov ds, ax
  F2B8:0C28  ff7606         push word ptr [bp + 6]
  F2B8:0C2B  9a0a0097f8     lcall bus_send_2
  F2B8:0C30  44             inc sp
  F2B8:0C31  44             inc sp
  F2B8:0C32  0ac0           or al, al
  F2B8:0C34  7404           je loc_F2B8_0C3A
  F2B8:0C36  2bc0           sub ax, ax
  F2B8:0C38  eb03           jmp loc_F2B8_0C3D
loc_F2B8_0C3A:
  F2B8:0C3A  b80100         mov ax, 1
loc_F2B8_0C3D:
  F2B8:0C3D  1f             pop ds
  F2B8:0C3E  5d             pop bp
  F2B8:0C3F  cb             retf 

; ---------------- bus_send_4_checked   linear F37C0
; The same for 4 bytes
; called from F2B8:0CE4
bus_send_4_checked:
  F2B8:0C40  55             push bp
  F2B8:0C41  8bec           mov bp, sp
  F2B8:0C43  1e             push ds
  F2B8:0C44  b84000         mov ax, 0x40
  F2B8:0C47  8ed8           mov ds, ax
  F2B8:0C49  ff7608         push word ptr [bp + 8]
  F2B8:0C4C  ff7606         push word ptr [bp + 6]
  F2B8:0C4F  9a0d0093f8     lcall bus_send_4
  F2B8:0C54  83c404         add sp, 4
  F2B8:0C57  0ac0           or al, al
  F2B8:0C59  7404           je loc_F2B8_0C5F
  F2B8:0C5B  2bc0           sub ax, ax
  F2B8:0C5D  eb03           jmp loc_F2B8_0C62
loc_F2B8_0C5F:
  F2B8:0C5F  b80100         mov ax, 1
loc_F2B8_0C62:
  F2B8:0C62  1f             pop ds
  F2B8:0C63  5d             pop bp
  F2B8:0C64  cb             retf 

; ---------------- bus_send_8_checked   linear F37E5
; The same for 8 bytes
; called from F2B8:0D8C
bus_send_8_checked:
  F2B8:0C65  55             push bp
  F2B8:0C66  8bec           mov bp, sp
  F2B8:0C68  1e             push ds
  F2B8:0C69  b84000         mov ax, 0x40
  F2B8:0C6C  8ed8           mov ds, ax
  F2B8:0C6E  ff760c         push word ptr [bp + 0xc]
  F2B8:0C71  ff760a         push word ptr [bp + 0xa]
  F2B8:0C74  ff7608         push word ptr [bp + 8]
  F2B8:0C77  ff7606         push word ptr [bp + 6]
  F2B8:0C7A  9a08008ef8     lcall bus_send_8
  F2B8:0C7F  83c408         add sp, 8
  F2B8:0C82  0ac0           or al, al
  F2B8:0C84  7404           je loc_F2B8_0C8A
  F2B8:0C86  2bc0           sub ax, ax
  F2B8:0C88  eb03           jmp loc_F2B8_0C8D
loc_F2B8_0C8A:
  F2B8:0C8A  b80100         mov ax, 1
loc_F2B8_0C8D:
  F2B8:0C8D  1f             pop ds
  F2B8:0C8E  5d             pop bp
  F2B8:0C8F  cb             retf 

; ---------------- cdb_C0_bus_send_4   linear F3810
; C0 with 4 bytes
; called from F2B8:0249
cdb_C0_bus_send_4:
  F2B8:0C90  55             push bp
  F2B8:0C91  8bec           mov bp, sp
  F2B8:0C93  83ec08         sub sp, 8
  F2B8:0C96  1e             push ds
  F2B8:0C97  b84000         mov ax, 0x40
  F2B8:0C9A  8ed8           mov ds, ax
  F2B8:0C9C  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0C9F  2ae4           sub ah, ah
  F2B8:0CA1  50             push ax
  F2B8:0CA2  b87a19         mov ax, 0x197a                         ; c0_buffer_4
  F2B8:0CA5  1e             push ds
  F2B8:0CA6  50             push ax
  F2B8:0CA7  b80100         mov ax, 1
  F2B8:0CAA  50             push ax
  F2B8:0CAB  9a28036ef2     lcall dma_setup
  F2B8:0CB0  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0CB3  2ae4           sub ah, ah
  F2B8:0CB5  50             push ax
  F2B8:0CB6  b80100         mov ax, 1
  F2B8:0CB9  50             push ax
  F2B8:0CBA  9a22046ef2     lcall scsi_data_phase
  F2B8:0CBF  9a87046ef2     lcall scsi_run_transfer
  F2B8:0CC4  b87a19         mov ax, 0x197a                         ; c0_buffer_4
  F2B8:0CC7  1e             push ds
  F2B8:0CC8  50             push ax
  F2B8:0CC9  9a6300b5f6     lcall read_long_argument
  F2B8:0CCE  8946fc         mov word ptr [bp - 4], ax
  F2B8:0CD1  8956fe         mov word ptr [bp - 2], dx
  F2B8:0CD4  52             push dx
  F2B8:0CD5  50             push ax
  F2B8:0CD6  9a0500b5f6     lcall wait_queue_room
  F2B8:0CDB  8946f8         mov word ptr [bp - 8], ax
  F2B8:0CDE  8956fa         mov word ptr [bp - 6], dx
  F2B8:0CE1  52             push dx
  F2B8:0CE2  50             push ax
  F2B8:0CE3  0e             push cs
  F2B8:0CE4  e859ff         call bus_send_4_checked
  F2B8:0CE7  0bc0           or ax, ax
  F2B8:0CE9  7504           jne loc_F2B8_0CEF
  F2B8:0CEB  b80800         mov ax, 8
  F2B8:0CEE  a92bc0         test ax, 0xc02b                        ; loc_F2B8_0CEF is inside: sub ax, ax
  F2B8:0CF1  50             push ax
  F2B8:0CF2  9ad7026ef2     lcall scsi_set_status
  F2B8:0CF7  83c41a         add sp, 0x1a
  F2B8:0CFA  8b46fc         mov ax, word ptr [bp - 4]
  F2B8:0CFD  8b56fe         mov dx, word ptr [bp - 2]
  F2B8:0D00  1f             pop ds
  F2B8:0D01  8be5           mov sp, bp
  F2B8:0D03  5d             pop bp
  F2B8:0D04  c3             ret 

; ---------------- cdb_C0_bus_send_8   linear F3885
; C0 with 8 bytes
; called from F2B8:0258
cdb_C0_bus_send_8:
  F2B8:0D05  55             push bp
  F2B8:0D06  8bec           mov bp, sp
  F2B8:0D08  83ec08         sub sp, 8
  F2B8:0D0B  1e             push ds
  F2B8:0D0C  b84000         mov ax, 0x40
  F2B8:0D0F  8ed8           mov ds, ax
  F2B8:0D11  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0D14  2ae4           sub ah, ah
  F2B8:0D16  50             push ax
  F2B8:0D17  b88419         mov ax, 0x1984                         ; c0_buffer_8
  F2B8:0D1A  1e             push ds
  F2B8:0D1B  50             push ax
  F2B8:0D1C  b80100         mov ax, 1
  F2B8:0D1F  50             push ax
  F2B8:0D20  9a28036ef2     lcall dma_setup
  F2B8:0D25  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0D28  2ae4           sub ah, ah
  F2B8:0D2A  50             push ax
  F2B8:0D2B  b80100         mov ax, 1
  F2B8:0D2E  50             push ax
  F2B8:0D2F  9a22046ef2     lcall scsi_data_phase
  F2B8:0D34  9a87046ef2     lcall scsi_run_transfer
  F2B8:0D39  a08419         mov al, byte ptr [0x1984]              ; c0_buffer_8
  F2B8:0D3C  8ae0           mov ah, al
  F2B8:0D3E  2ac0           sub al, al
  F2B8:0D40  8a0e8519       mov cl, byte ptr [0x1985]
  F2B8:0D44  2aed           sub ch, ch
  F2B8:0D46  0bc1           or ax, cx
  F2B8:0D48  8946fe         mov word ptr [bp - 2], ax
  F2B8:0D4B  a08619         mov al, byte ptr [0x1986]
  F2B8:0D4E  8ae0           mov ah, al
  F2B8:0D50  2ac0           sub al, al
  F2B8:0D52  8a0e8719       mov cl, byte ptr [0x1987]
  F2B8:0D56  2aed           sub ch, ch
  F2B8:0D58  0bc1           or ax, cx
  F2B8:0D5A  8946fc         mov word ptr [bp - 4], ax
  F2B8:0D5D  a08819         mov al, byte ptr [0x1988]
  F2B8:0D60  8ae0           mov ah, al
  F2B8:0D62  2ac0           sub al, al
  F2B8:0D64  8a0e8919       mov cl, byte ptr [0x1989]
  F2B8:0D68  2aed           sub ch, ch
  F2B8:0D6A  0bc1           or ax, cx
  F2B8:0D6C  8946fa         mov word ptr [bp - 6], ax
  F2B8:0D6F  a08a19         mov al, byte ptr [0x198a]
  F2B8:0D72  8ae0           mov ah, al
  F2B8:0D74  2ac0           sub al, al
  F2B8:0D76  8a0e8b19       mov cl, byte ptr [0x198b]
  F2B8:0D7A  2aed           sub ch, ch
  F2B8:0D7C  0bc1           or ax, cx
  F2B8:0D7E  8946f8         mov word ptr [bp - 8], ax
  F2B8:0D81  50             push ax
  F2B8:0D82  ff76fa         push word ptr [bp - 6]
  F2B8:0D85  ff76fc         push word ptr [bp - 4]
  F2B8:0D88  ff76fe         push word ptr [bp - 2]
  F2B8:0D8B  0e             push cs
  F2B8:0D8C  e8d6fe         call bus_send_8_checked
  F2B8:0D8F  0bc0           or ax, ax
  F2B8:0D91  7504           jne loc_F2B8_0D97
  F2B8:0D93  b80800         mov ax, 8
  F2B8:0D96  a92bc0         test ax, 0xc02b                        ; loc_F2B8_0D97 is inside: sub ax, ax
  F2B8:0D99  50             push ax
  F2B8:0D9A  9ad7026ef2     lcall scsi_set_status
  F2B8:0D9F  83c416         add sp, 0x16
  F2B8:0DA2  1f             pop ds
  F2B8:0DA3  8be5           mov sp, bp
  F2B8:0DA5  5d             pop bp
  F2B8:0DA6  c3             ret 

; ---------------- cdb_C0_bus_send_n   linear F3927
; C0 with another length
; called from F2B8:025E
cdb_C0_bus_send_n:
  F2B8:0DA7  55             push bp
  F2B8:0DA8  8bec           mov bp, sp
  F2B8:0DAA  1e             push ds
  F2B8:0DAB  b84000         mov ax, 0x40
  F2B8:0DAE  8ed8           mov ds, ax
  F2B8:0DB0  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0DB3  2ae4           sub ah, ah
  F2B8:0DB5  50             push ax
  F2B8:0DB6  b88e19         mov ax, 0x198e                         ; c0_buffer_n
  F2B8:0DB9  1e             push ds
  F2B8:0DBA  50             push ax
  F2B8:0DBB  b80100         mov ax, 1
  F2B8:0DBE  50             push ax
  F2B8:0DBF  9a28036ef2     lcall dma_setup
  F2B8:0DC4  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0DC7  2ae4           sub ah, ah
  F2B8:0DC9  50             push ax
  F2B8:0DCA  b80100         mov ax, 1
  F2B8:0DCD  50             push ax
  F2B8:0DCE  9a22046ef2     lcall scsi_data_phase
  F2B8:0DD3  9a87046ef2     lcall scsi_run_transfer
  F2B8:0DD8  b88e19         mov ax, 0x198e                         ; c0_buffer_n
  F2B8:0DDB  1e             push ds
  F2B8:0DDC  50             push ax
  F2B8:0DDD  8a4604         mov al, byte ptr [bp + 4]
  F2B8:0DE0  04ff           add al, 0xff
  F2B8:0DE2  50             push ax
  F2B8:0DE3  9a0a00f4f7     lcall bus_queue
  F2B8:0DE8  0ac0           or al, al
  F2B8:0DEA  7404           je loc_F2B8_0DF0
  F2B8:0DEC  b80800         mov ax, 8
  F2B8:0DEF  a92bc0         test ax, 0xc02b                        ; loc_F2B8_0DF0 is inside: sub ax, ax
  F2B8:0DF2  50             push ax
  F2B8:0DF3  9ad7026ef2     lcall scsi_set_status
  F2B8:0DF8  83c414         add sp, 0x14
  F2B8:0DFB  1f             pop ds
  F2B8:0DFC  5d             pop bp
  F2B8:0DFD  c3             ret 

; ---------------- cdb_C2_scan_mode   linear F397E
; C2: scan mode, memory mode, exposure meter. C2 00 and unknown C2 do not set a status, so the PC gets the one of the command before
; called from F2B8:0275
cdb_C2_scan_mode:
  F2B8:0DFE  55             push bp
  F2B8:0DFF  8bec           mov bp, sp
  F2B8:0E01  1e             push ds
  F2B8:0E02  b84000         mov ax, 0x40
  F2B8:0E05  8ed8           mov ds, ax
  F2B8:0E07  807e0500       cmp byte ptr [bp + 5], 0
  F2B8:0E0B  7403           je loc_F2B8_0E10
  F2B8:0E0D  e9a000         jmp loc_F2B8_0EB0
loc_F2B8_0E10:
  F2B8:0E10  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0E13  2ae4           sub ah, ah
  F2B8:0E15  50             push ax
  F2B8:0E16  9a4a0bd9f5     lcall set_scan_mode
  F2B8:0E1B  44             inc sp
  F2B8:0E1C  44             inc sp
  F2B8:0E1D  807e0800       cmp byte ptr [bp + 8], 0
  F2B8:0E21  7525           jne loc_F2B8_0E48
  F2B8:0E23  b80100         mov ax, 1
  F2B8:0E26  50             push ax
  F2B8:0E27  9ab500d0f7     lcall set_meter_wanted
  F2B8:0E2C  44             inc sp
  F2B8:0E2D  44             inc sp
  F2B8:0E2E  9a6000d0f7     lcall is_meter_on
  F2B8:0E33  0bc0           or ax, ax
  F2B8:0E35  752a           jne loc_F2B8_0E61
  F2B8:0E37  9aa600d0f7     lcall get_meter_choice
  F2B8:0E3C  3d0100         cmp ax, 1
  F2B8:0E3F  7520           jne loc_F2B8_0E61
  F2B8:0E41  9a0000d0f7     lcall meter_show
  F2B8:0E46  eb19           jmp loc_F2B8_0E61
loc_F2B8_0E48:
  F2B8:0E48  2bc0           sub ax, ax
  F2B8:0E4A  50             push ax
  F2B8:0E4B  9ab500d0f7     lcall set_meter_wanted
  F2B8:0E50  44             inc sp
  F2B8:0E51  44             inc sp
  F2B8:0E52  9a6000d0f7     lcall is_meter_on
  F2B8:0E57  3d0100         cmp ax, 1
  F2B8:0E5A  7505           jne loc_F2B8_0E61
  F2B8:0E5C  9a4a00d0f7     lcall meter_hide
loc_F2B8_0E61:
  F2B8:0E61  807e0801       cmp byte ptr [bp + 8], 1
  F2B8:0E65  7406           je loc_F2B8_0E6D
  F2B8:0E67  807e0802       cmp byte ptr [bp + 8], 2
  F2B8:0E6B  7511           jne loc_F2B8_0E7E
loc_F2B8_0E6D:
  F2B8:0E6D  2bc0           sub ax, ax
  F2B8:0E6F  50             push ax
  F2B8:0E70  b002           mov al, 2
loc_F2B8_0E72:
  F2B8:0E72  50             push ax
  F2B8:0E73  9ae50cd9f5     lcall clear_banks
  F2B8:0E78  83c404         add sp, 4
  F2B8:0E7B  e9a000         jmp loc_F2B8_0F1E
loc_F2B8_0E7E:
  F2B8:0E7E  807e0803       cmp byte ptr [bp + 8], 3
  F2B8:0E82  7406           je loc_F2B8_0E8A
  F2B8:0E84  807e0804       cmp byte ptr [bp + 8], 4
  F2B8:0E88  7507           jne loc_F2B8_0E91
loc_F2B8_0E8A:
  F2B8:0E8A  2bc0           sub ax, ax
  F2B8:0E8C  50             push ax
  F2B8:0E8D  b005           mov al, 5
  F2B8:0E8F  ebe1           jmp loc_F2B8_0E72
loc_F2B8_0E91:
  F2B8:0E91  807e0805       cmp byte ptr [bp + 8], 5
  F2B8:0E95  7507           jne loc_F2B8_0E9E
  F2B8:0E97  2bc0           sub ax, ax
  F2B8:0E99  50             push ax
  F2B8:0E9A  b013           mov al, 0x13
  F2B8:0E9C  ebd4           jmp loc_F2B8_0E72
loc_F2B8_0E9E:
  F2B8:0E9E  807e080c       cmp byte ptr [bp + 8], 0xc
  F2B8:0EA2  7406           je loc_F2B8_0EAA
  F2B8:0EA4  807e080d       cmp byte ptr [bp + 8], 0xd
  F2B8:0EA8  7574           jne loc_F2B8_0F1E
loc_F2B8_0EAA:
  F2B8:0EAA  0e             push cs
  F2B8:0EAB  e8aaf5         call line_profile_clear
  F2B8:0EAE  eb6e           jmp loc_F2B8_0F1E
loc_F2B8_0EB0:
  F2B8:0EB0  807e0501       cmp byte ptr [bp + 5], 1
  F2B8:0EB4  7545           jne loc_F2B8_0EFB
  F2B8:0EB6  807e0800       cmp byte ptr [bp + 8], 0
  F2B8:0EBA  7415           je loc_F2B8_0ED1
  F2B8:0EBC  9a3005d9f5     lcall get_memory_mode
  F2B8:0EC1  3d0100         cmp ax, 1
  F2B8:0EC4  7426           je loc_F2B8_0EEC
  F2B8:0EC6  2bc0           sub ax, ax
  F2B8:0EC8  50             push ax
  F2B8:0EC9  50             push ax
  F2B8:0ECA  2bc0           sub ax, ax
  F2B8:0ECC  50             push ax
  F2B8:0ECD  b013           mov al, 0x13
  F2B8:0ECF  eb12           jmp loc_F2B8_0EE3
loc_F2B8_0ED1:
  F2B8:0ED1  9a3005d9f5     lcall get_memory_mode
  F2B8:0ED6  0bc0           or ax, ax
  F2B8:0ED8  7412           je loc_F2B8_0EEC
  F2B8:0EDA  2bc0           sub ax, ax
  F2B8:0EDC  50             push ax
  F2B8:0EDD  50             push ax
  F2B8:0EDE  2bc0           sub ax, ax
  F2B8:0EE0  50             push ax
  F2B8:0EE1  b012           mov al, 0x12
loc_F2B8_0EE3:
  F2B8:0EE3  50             push ax
  F2B8:0EE4  9a0300cbf6     lcall photo_text
  F2B8:0EE9  83c408         add sp, 8
loc_F2B8_0EEC:
  F2B8:0EEC  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0EEF  2ae4           sub ah, ah
  F2B8:0EF1  50             push ax
  F2B8:0EF2  9a0005d9f5     lcall set_memory_mode
loc_F2B8_0EF7:
  F2B8:0EF7  44             inc sp
  F2B8:0EF8  44             inc sp
  F2B8:0EF9  eb19           jmp loc_F2B8_0F14
loc_F2B8_0EFB:
  F2B8:0EFB  807e0502       cmp byte ptr [bp + 5], 2
  F2B8:0EFF  750d           jne loc_F2B8_0F0E
  F2B8:0F01  8a4608         mov al, byte ptr [bp + 8]
  F2B8:0F04  2ae4           sub ah, ah
  F2B8:0F06  50             push ax
  F2B8:0F07  9a6f00d0f7     lcall meter_select
  F2B8:0F0C  ebe9           jmp loc_F2B8_0EF7
loc_F2B8_0F0E:
  F2B8:0F0E  807e0503       cmp byte ptr [bp + 5], 3
  F2B8:0F12  750a           jne loc_F2B8_0F1E
loc_F2B8_0F14:
  F2B8:0F14  2bc0           sub ax, ax
  F2B8:0F16  50             push ax
  F2B8:0F17  9ad7026ef2     lcall scsi_set_status
  F2B8:0F1C  44             inc sp
  F2B8:0F1D  44             inc sp
loc_F2B8_0F1E:
  F2B8:0F1E  1f             pop ds
  F2B8:0F1F  5d             pop bp
  F2B8:0F20  c3             ret 

; ---------------- cdb_C3_image_setting   linear F3AA1
; C3: freeze, scan restart, cursor, text, printer, photo text
; called from F2B8:027E
cdb_C3_image_setting:
  F2B8:0F21  55             push bp
  F2B8:0F22  8bec           mov bp, sp
  F2B8:0F24  83ec42         sub sp, 0x42
  F2B8:0F27  1e             push ds
  F2B8:0F28  b84000         mov ax, 0x40
  F2B8:0F2B  8ed8           mov ds, ax
  F2B8:0F2D  8a4606         mov al, byte ptr [bp + 6]
  F2B8:0F30  2ae4           sub ah, ah
  F2B8:0F32  50             push ax
  F2B8:0F33  8d46be         lea ax, [bp - 0x42]
  F2B8:0F36  16             push ss
  F2B8:0F37  50             push ax
  F2B8:0F38  b80100         mov ax, 1
  F2B8:0F3B  50             push ax
  F2B8:0F3C  9a28036ef2     lcall dma_setup
  F2B8:0F41  8a4606         mov al, byte ptr [bp + 6]
  F2B8:0F44  2ae4           sub ah, ah
  F2B8:0F46  50             push ax
  F2B8:0F47  b80100         mov ax, 1
  F2B8:0F4A  50             push ax
  F2B8:0F4B  9a22046ef2     lcall scsi_data_phase
  F2B8:0F50  9a87046ef2     lcall scsi_run_transfer
  F2B8:0F55  8d46be         lea ax, [bp - 0x42]
  F2B8:0F58  16             push ss
  F2B8:0F59  50             push ax
  F2B8:0F5A  9a2800b5f6     lcall read_word_argument
  F2B8:0F5F  83c410         add sp, 0x10
  F2B8:0F62  8946fe         mov word ptr [bp - 2], ax
  F2B8:0F65  807ebe08       cmp byte ptr [bp - 0x42], 8
  F2B8:0F69  751d           jne loc_F2B8_0F88
  F2B8:0F6B  807ebf00       cmp byte ptr [bp - 0x41], 0
  F2B8:0F6F  7512           jne loc_F2B8_0F83
  F2B8:0F71  9afb09d9f5     lcall frame_interrupt_off
  F2B8:0F76  2bc0           sub ax, ax
loc_F2B8_0F78:
  F2B8:0F78  50             push ax
  F2B8:0F79  9a360ad9f5     lcall set_freeze_pending
loc_F2B8_0F7E:
  F2B8:0F7E  44             inc sp
  F2B8:0F7F  44             inc sp
  F2B8:0F80  e93e02         jmp loc_F2B8_11C1
loc_F2B8_0F83:
  F2B8:0F83  b80100         mov ax, 1
  F2B8:0F86  ebf0           jmp loc_F2B8_0F78
loc_F2B8_0F88:
  F2B8:0F88  807ebe07       cmp byte ptr [bp - 0x42], 7
  F2B8:0F8C  7516           jne loc_F2B8_0FA4
  F2B8:0F8E  807ebf00       cmp byte ptr [bp - 0x41], 0
  F2B8:0F92  7508           jne loc_F2B8_0F9C
  F2B8:0F94  9ad20ad9f5     lcall port218_bit0_off
  F2B8:0F99  e92502         jmp loc_F2B8_11C1
loc_F2B8_0F9C:
  F2B8:0F9C  9aba0ad9f5     lcall port218_bit0_on
  F2B8:0FA1  e91d02         jmp loc_F2B8_11C1
loc_F2B8_0FA4:
  F2B8:0FA4  807ebe06       cmp byte ptr [bp - 0x42], 6
  F2B8:0FA8  7516           jne loc_F2B8_0FC0
  F2B8:0FAA  807ebf00       cmp byte ptr [bp - 0x41], 0
  F2B8:0FAE  7508           jne loc_F2B8_0FB8
  F2B8:0FB0  9a020bd9f5     lcall port218_bit1_on
  F2B8:0FB5  e90902         jmp loc_F2B8_11C1
loc_F2B8_0FB8:
  F2B8:0FB8  9aea0ad9f5     lcall port218_bit1_off
  F2B8:0FBD  e90102         jmp loc_F2B8_11C1
loc_F2B8_0FC0:
  F2B8:0FC0  807ebe05       cmp byte ptr [bp - 0x42], 5
  F2B8:0FC4  756f           jne loc_F2B8_1035
  F2B8:0FC6  8a5ebf         mov bl, byte ptr [bp - 0x41]
  F2B8:0FC9  2aff           sub bh, bh
  F2B8:0FCB  83fb04         cmp bx, 4
  F2B8:0FCE  7603           jbe loc_F2B8_0FD3
  F2B8:0FD0  e9ee01         jmp loc_F2B8_11C1
loc_F2B8_0FD3:
  F2B8:0FD3  d1e3           shl bx, 1
  F2B8:0FD5  2effa7da0f     jmp word ptr cs:[bx + 0xfda]
  ; jump table, 5 entries
  F2B8:0FDA  .dw loc_F2B8_0FE4   ; 0
  F2B8:0FDC  .dw loc_F2B8_0FEE   ; 1
  F2B8:0FDE  .dw loc_F2B8_1005   ; 2
  F2B8:0FE0  .dw loc_F2B8_101C   ; 3
  F2B8:0FE2  .dw loc_F2B8_1027   ; 4
loc_F2B8_0FE4:
  F2B8:0FE4  ff76c0         push word ptr [bp - 0x40]
  F2B8:0FE7  9a5b0ad9f5     lcall out_21A
  F2B8:0FEC  eb90           jmp loc_F2B8_0F7E
loc_F2B8_0FEE:
  F2B8:0FEE  8a46c0         mov al, byte ptr [bp - 0x40]
  F2B8:0FF1  8ae0           mov ah, al
  F2B8:0FF3  2ac0           sub al, al
  F2B8:0FF5  8a4ec1         mov cl, byte ptr [bp - 0x3f]
  F2B8:0FF8  2aed           sub ch, ch
  F2B8:0FFA  0bc1           or ax, cx
  F2B8:0FFC  50             push ax
  F2B8:0FFD  9a6e0ad9f5     lcall out_21E
  F2B8:1002  e979ff         jmp loc_F2B8_0F7E
loc_F2B8_1005:
  F2B8:1005  8a46c0         mov al, byte ptr [bp - 0x40]
  F2B8:1008  8ae0           mov ah, al
  F2B8:100A  2ac0           sub al, al
  F2B8:100C  8a4ec1         mov cl, byte ptr [bp - 0x3f]
  F2B8:100F  2aed           sub ch, ch
  F2B8:1011  0bc1           or ax, cx
  F2B8:1013  50             push ax
  F2B8:1014  9a810ad9f5     lcall out_21C
  F2B8:1019  e962ff         jmp loc_F2B8_0F7E
loc_F2B8_101C:
  F2B8:101C  ff76c1         push word ptr [bp - 0x3f]
  F2B8:101F  9a940ad9f5     lcall out_214
  F2B8:1024  e957ff         jmp loc_F2B8_0F7E
loc_F2B8_1027:
  F2B8:1027  8a46c1         mov al, byte ptr [bp - 0x3f]
  F2B8:102A  2ae4           sub ah, ah
  F2B8:102C  50             push ax
  F2B8:102D  9aa70ad9f5     lcall out_212
  F2B8:1032  e949ff         jmp loc_F2B8_0F7E
loc_F2B8_1035:
  F2B8:1035  807ebe04       cmp byte ptr [bp - 0x42], 4
  F2B8:1039  7508           jne loc_F2B8_1043
  F2B8:103B  9a7b09d9f5     lcall clear_text_area
  F2B8:1040  e97e01         jmp loc_F2B8_11C1
loc_F2B8_1043:
  F2B8:1043  807ebe03       cmp byte ptr [bp - 0x42], 3
  F2B8:1047  7514           jne loc_F2B8_105D
  F2B8:1049  ff76c2         push word ptr [bp - 0x3e]
  F2B8:104C  ff76c1         push word ptr [bp - 0x3f]
  F2B8:104F  ff76c0         push word ptr [bp - 0x40]
  F2B8:1052  9aac07d9f5     lcall put_char
  F2B8:1057  83c406         add sp, 6
  F2B8:105A  e96401         jmp loc_F2B8_11C1
loc_F2B8_105D:
  F2B8:105D  807ebe02       cmp byte ptr [bp - 0x42], 2
  F2B8:1061  7507           jne loc_F2B8_106A
  F2B8:1063  0e             push cs
  F2B8:1064  e86c01         call photo_start
  F2B8:1067  e95701         jmp loc_F2B8_11C1
loc_F2B8_106A:
  F2B8:106A  807ebe01       cmp byte ptr [bp - 0x42], 1
  F2B8:106E  7403           je loc_F2B8_1073
  F2B8:1070  e94e01         jmp loc_F2B8_11C1
loc_F2B8_1073:
  F2B8:1073  807ebf00       cmp byte ptr [bp - 0x41], 0
  F2B8:1077  7403           je loc_F2B8_107C
  F2B8:1079  e9c700         jmp loc_F2B8_1143
loc_F2B8_107C:
  F2B8:107C  f646c010       test byte ptr [bp - 0x40], 0x10
  F2B8:1080  7409           je loc_F2B8_108B
  F2B8:1082  2bc0           sub ax, ax
  F2B8:1084  50             push ax
  F2B8:1085  50             push ax
  F2B8:1086  b80100         mov ax, 1
  F2B8:1089  eb06           jmp loc_F2B8_1091
loc_F2B8_108B:
  F2B8:108B  2bc0           sub ax, ax
  F2B8:108D  50             push ax
  F2B8:108E  50             push ax
  F2B8:108F  2bc0           sub ax, ax
loc_F2B8_1091:
  F2B8:1091  50             push ax
  F2B8:1092  b00c           mov al, 0xc
  F2B8:1094  50             push ax
  F2B8:1095  9a0300cbf6     lcall photo_text
  F2B8:109A  f646c008       test byte ptr [bp - 0x40], 8
  F2B8:109E  7409           je loc_F2B8_10A9
  F2B8:10A0  2bc0           sub ax, ax
  F2B8:10A2  50             push ax
  F2B8:10A3  50             push ax
  F2B8:10A4  b80100         mov ax, 1
  F2B8:10A7  eb06           jmp loc_F2B8_10AF
loc_F2B8_10A9:
  F2B8:10A9  2bc0           sub ax, ax
  F2B8:10AB  50             push ax
  F2B8:10AC  50             push ax
  F2B8:10AD  2bc0           sub ax, ax
loc_F2B8_10AF:
  F2B8:10AF  50             push ax
  F2B8:10B0  b00d           mov al, 0xd
  F2B8:10B2  50             push ax
  F2B8:10B3  9a0300cbf6     lcall photo_text
  F2B8:10B8  f646c004       test byte ptr [bp - 0x40], 4
  F2B8:10BC  7409           je loc_F2B8_10C7
  F2B8:10BE  2bc0           sub ax, ax
  F2B8:10C0  50             push ax
  F2B8:10C1  50             push ax
  F2B8:10C2  b80100         mov ax, 1
  F2B8:10C5  eb06           jmp loc_F2B8_10CD
loc_F2B8_10C7:
  F2B8:10C7  2bc0           sub ax, ax
  F2B8:10C9  50             push ax
  F2B8:10CA  50             push ax
  F2B8:10CB  2bc0           sub ax, ax
loc_F2B8_10CD:
  F2B8:10CD  50             push ax
  F2B8:10CE  b00e           mov al, 0xe
  F2B8:10D0  50             push ax
  F2B8:10D1  9a0300cbf6     lcall photo_text
  F2B8:10D6  f646c002       test byte ptr [bp - 0x40], 2
  F2B8:10DA  7409           je loc_F2B8_10E5
  F2B8:10DC  2bc0           sub ax, ax
  F2B8:10DE  50             push ax
  F2B8:10DF  50             push ax
  F2B8:10E0  b80100         mov ax, 1
  F2B8:10E3  eb06           jmp loc_F2B8_10EB
loc_F2B8_10E5:
  F2B8:10E5  2bc0           sub ax, ax
  F2B8:10E7  50             push ax
  F2B8:10E8  50             push ax
  F2B8:10E9  2bc0           sub ax, ax
loc_F2B8_10EB:
  F2B8:10EB  50             push ax
  F2B8:10EC  b00f           mov al, 0xf
  F2B8:10EE  50             push ax
  F2B8:10EF  9a0300cbf6     lcall photo_text
  F2B8:10F4  2bc0           sub ax, ax
  F2B8:10F6  50             push ax
  F2B8:10F7  50             push ax
  F2B8:10F8  8a46c1         mov al, byte ptr [bp - 0x3f]
  F2B8:10FB  250300         and ax, 3
  F2B8:10FE  50             push ax
  F2B8:10FF  b81100         mov ax, 0x11
  F2B8:1102  50             push ax
  F2B8:1103  9a0300cbf6     lcall photo_text
  F2B8:1108  f646c001       test byte ptr [bp - 0x40], 1
  F2B8:110C  7409           je loc_F2B8_1117
  F2B8:110E  2bc0           sub ax, ax
  F2B8:1110  50             push ax
  F2B8:1111  50             push ax
  F2B8:1112  b80100         mov ax, 1
  F2B8:1115  eb06           jmp loc_F2B8_111D
loc_F2B8_1117:
  F2B8:1117  2bc0           sub ax, ax
  F2B8:1119  50             push ax
  F2B8:111A  50             push ax
  F2B8:111B  2bc0           sub ax, ax
loc_F2B8_111D:
  F2B8:111D  50             push ax
  F2B8:111E  b010           mov al, 0x10
  F2B8:1120  50             push ax
  F2B8:1121  9a0300cbf6     lcall photo_text
  F2B8:1126  83c430         add sp, 0x30
  F2B8:1129  f646c180       test byte ptr [bp - 0x3f], 0x80
  F2B8:112D  740c           je loc_F2B8_113B
  F2B8:112F  2bc0           sub ax, ax
  F2B8:1131  50             push ax
  F2B8:1132  50             push ax
  F2B8:1133  b80100         mov ax, 1
loc_F2B8_1136:
  F2B8:1136  50             push ax
  F2B8:1137  b00b           mov al, 0xb
  F2B8:1139  eb7d           jmp loc_F2B8_11B8
loc_F2B8_113B:
  F2B8:113B  2bc0           sub ax, ax
  F2B8:113D  50             push ax
  F2B8:113E  50             push ax
  F2B8:113F  2bc0           sub ax, ax
  F2B8:1141  ebf3           jmp loc_F2B8_1136
loc_F2B8_1143:
  F2B8:1143  807ebf01       cmp byte ptr [bp - 0x41], 1
  F2B8:1147  750c           jne loc_F2B8_1155
  F2B8:1149  8d46c0         lea ax, [bp - 0x40]
  F2B8:114C  16             push ss
  F2B8:114D  50             push ax
  F2B8:114E  2bc0           sub ax, ax
  F2B8:1150  50             push ax
  F2B8:1151  b007           mov al, 7
  F2B8:1153  eb63           jmp loc_F2B8_11B8
loc_F2B8_1155:
  F2B8:1155  807ebf02       cmp byte ptr [bp - 0x41], 2
  F2B8:1159  750c           jne loc_F2B8_1167
  F2B8:115B  8d46c0         lea ax, [bp - 0x40]
  F2B8:115E  16             push ss
  F2B8:115F  50             push ax
  F2B8:1160  2bc0           sub ax, ax
  F2B8:1162  50             push ax
  F2B8:1163  b006           mov al, 6
  F2B8:1165  eb51           jmp loc_F2B8_11B8
loc_F2B8_1167:
  F2B8:1167  807ebf03       cmp byte ptr [bp - 0x41], 3
  F2B8:116B  750c           jne loc_F2B8_1179
  F2B8:116D  8d46c0         lea ax, [bp - 0x40]
  F2B8:1170  16             push ss
  F2B8:1171  50             push ax
  F2B8:1172  2bc0           sub ax, ax
  F2B8:1174  50             push ax
  F2B8:1175  b008           mov al, 8
  F2B8:1177  eb3f           jmp loc_F2B8_11B8
loc_F2B8_1179:
  F2B8:1179  807ebf04       cmp byte ptr [bp - 0x41], 4
  F2B8:117D  750b           jne loc_F2B8_118A
  F2B8:117F  2bc0           sub ax, ax
  F2B8:1181  50             push ax
  F2B8:1182  50             push ax
  F2B8:1183  2bc0           sub ax, ax
  F2B8:1185  50             push ax
  F2B8:1186  b016           mov al, 0x16
  F2B8:1188  eb2e           jmp loc_F2B8_11B8
loc_F2B8_118A:
  F2B8:118A  807ebf05       cmp byte ptr [bp - 0x41], 5
  F2B8:118E  750c           jne loc_F2B8_119C
  F2B8:1190  8d46c0         lea ax, [bp - 0x40]
  F2B8:1193  16             push ss
  F2B8:1194  50             push ax
  F2B8:1195  2bc0           sub ax, ax
  F2B8:1197  50             push ax
  F2B8:1198  b017           mov al, 0x17
  F2B8:119A  eb1c           jmp loc_F2B8_11B8
loc_F2B8_119C:
  F2B8:119C  807ebf06       cmp byte ptr [bp - 0x41], 6
  F2B8:11A0  751f           jne loc_F2B8_11C1
  F2B8:11A2  2bc0           sub ax, ax
  F2B8:11A4  50             push ax
  F2B8:11A5  50             push ax
  F2B8:11A6  8a46c0         mov al, byte ptr [bp - 0x40]
  F2B8:11A9  8ae0           mov ah, al
  F2B8:11AB  2ac0           sub al, al
  F2B8:11AD  8a4ec1         mov cl, byte ptr [bp - 0x3f]
  F2B8:11B0  2aed           sub ch, ch
  F2B8:11B2  0bc1           or ax, cx
  F2B8:11B4  50             push ax
  F2B8:11B5  b81800         mov ax, 0x18
loc_F2B8_11B8:
  F2B8:11B8  50             push ax
  F2B8:11B9  9a0300cbf6     lcall photo_text
  F2B8:11BE  83c408         add sp, 8
loc_F2B8_11C1:
  F2B8:11C1  2bc0           sub ax, ax
  F2B8:11C3  50             push ax
  F2B8:11C4  9ad7026ef2     lcall scsi_set_status
  F2B8:11C9  44             inc sp
  F2B8:11CA  44             inc sp
  F2B8:11CB  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:11CE  1f             pop ds
  F2B8:11CF  8be5           mov sp, bp
  F2B8:11D1  5d             pop bp
  F2B8:11D2  cb             retf 

; ---------------- photo_start   linear F3D53
; printer start pulse
; called from F2B8:1064
photo_start:
  F2B8:11D3  55             push bp
  F2B8:11D4  8bec           mov bp, sp
  F2B8:11D6  1e             push ds
  F2B8:11D7  b84000         mov ax, 0x40
  F2B8:11DA  8ed8           mov ds, ax
  F2B8:11DC  b80100         mov ax, 1
  F2B8:11DF  ba6001         mov dx, 0x160
  F2B8:11E2  ee             out dx, al                             ; port 0160 printer_start = 01
  F2B8:11E3  1f             pop ds
  F2B8:11E4  5d             pop bp
  F2B8:11E5  cb             retf 

; ---------------- photo_status_check   linear F3D66
; main loop: register C1 from the busy signal of the printer
; called from F000:21D3
photo_status_check:
  F2B8:11E6  55             push bp
  F2B8:11E7  8bec           mov bp, sp
  F2B8:11E9  4c             dec sp
  F2B8:11EA  4c             dec sp
  F2B8:11EB  1e             push ds
  F2B8:11EC  b84000         mov ax, 0x40
  F2B8:11EF  8ed8           mov ds, ax
  F2B8:11F1  ba5001         mov dx, 0x150
  F2B8:11F4  ec             in al, dx                              ; port 0150 status_in
  F2B8:11F5  2401           and al, 1
  F2B8:11F7  8846ff         mov byte ptr [bp - 1], al
  F2B8:11FA  2ae4           sub ah, ah
  F2B8:11FC  50             push ax
  F2B8:11FD  0e             push cs
  F2B8:11FE  e8b91a         call set_reg_C1_VideoPrinter
  F2B8:1201  44             inc sp
  F2B8:1202  44             inc sp
  F2B8:1203  0bc0           or ax, ax
  F2B8:1205  7410           je loc_F2B8_1217
  F2B8:1207  0e             push cs
  F2B8:1208  e8ab1f         call mark_something_new
  F2B8:120B  807eff00       cmp byte ptr [bp - 1], 0
  F2B8:120F  7506           jne loc_F2B8_1217
  F2B8:1211  2bc0           sub ax, ax
  F2B8:1213  ba6001         mov dx, 0x160
  F2B8:1216  ee             out dx, al                             ; port 0160 printer_start = 00
loc_F2B8_1217:
  F2B8:1217  1f             pop ds
  F2B8:1218  8be5           mov sp, bp
  F2B8:121A  5d             pop bp
  F2B8:121B  cb             retf 

; ---------------- cdb_D0_read_all_registers   linear F3D9C
; D0: all registers, 4 bytes each
; called from F2B8:0346
cdb_D0_read_all_registers:
  F2B8:121C  55             push bp
  F2B8:121D  8bec           mov bp, sp
  F2B8:121F  1e             push ds
  F2B8:1220  b84000         mov ax, 0x40
  F2B8:1223  8ed8           mov ds, ax
  F2B8:1225  8a4604         mov al, byte ptr [bp + 4]
  F2B8:1228  2ae4           sub ah, ah
  F2B8:122A  d1e0           shl ax, 1
  F2B8:122C  d1e0           shl ax, 1
  F2B8:122E  50             push ax
  F2B8:122F  b8b414         mov ax, 0x14b4                         ; reg_00_new
  F2B8:1232  1e             push ds
  F2B8:1233  50             push ax
  F2B8:1234  2bc0           sub ax, ax
  F2B8:1236  50             push ax
  F2B8:1237  9aa5036ef2     lcall dma_setup_2
  F2B8:123C  8a4604         mov al, byte ptr [bp + 4]
  F2B8:123F  2ae4           sub ah, ah
  F2B8:1241  d1e0           shl ax, 1
  F2B8:1243  d1e0           shl ax, 1
  F2B8:1245  50             push ax
  F2B8:1246  2bc0           sub ax, ax
  F2B8:1248  50             push ax
  F2B8:1249  9a22046ef2     lcall scsi_data_phase
  F2B8:124E  9a87046ef2     lcall scsi_run_transfer
  F2B8:1253  0e             push cs
  F2B8:1254  e8811f         call clear_new_marks
  F2B8:1257  2bc0           sub ax, ax
  F2B8:1259  50             push ax
  F2B8:125A  9ad7026ef2     lcall scsi_set_status
  F2B8:125F  83c40e         add sp, 0xe
  F2B8:1262  1f             pop ds
  F2B8:1263  5d             pop bp
  F2B8:1264  c3             ret 

; ---------------- cdb_C8_read_optics   linear F3DE5
; C8: one register of the column
; called from F2B8:02F5
cdb_C8_read_optics:
  F2B8:1265  55             push bp
  F2B8:1266  8bec           mov bp, sp
  F2B8:1268  1e             push ds
  F2B8:1269  b84000         mov ax, 0x40
  F2B8:126C  8ed8           mov ds, ax
  F2B8:126E  57             push di
  F2B8:126F  8a4607         mov al, byte ptr [bp + 7]
  F2B8:1272  2ae4           sub ah, ah
  F2B8:1274  0e             push cs
  F2B8:1275  07             pop es
  F2B8:1276  bf8912         mov di, 0x1289
  F2B8:1279  b92400         mov cx, 0x24
  F2B8:127C  f2ae           repne scasb al, byte ptr es:[di]
  F2B8:127E  7403           je loc_F2B8_1283
  F2B8:1280  e9cd03         jmp loc_F2B8_1650
loc_F2B8_1283:
  F2B8:1283  2bf9           sub di, cx
  F2B8:1285  2eff6546       jmp word ptr cs:[di + 0x46]
  F2B8:1289  .db 20 21 22 23 24 25 30 32 33 34 35 36 37 38 40 41 50 51 52 53 60 61 62 63 64 65 70 71 80 81 82 83 84 85 86 87   ; searched values
  ; jump table, 36 entries
  F2B8:12AD  .dw loc_F2B8_12F5   ; 0, value 20
  F2B8:12AF  .dw loc_F2B8_130D   ; 1, value 21
  F2B8:12B1  .dw loc_F2B8_1325   ; 2, value 22
  F2B8:12B3  .dw loc_F2B8_133D   ; 3, value 23
  F2B8:12B5  .dw loc_F2B8_1355   ; 4, value 24
  F2B8:12B7  .dw loc_F2B8_136D   ; 5, value 25
  F2B8:12B9  .dw loc_F2B8_1385   ; 6, value 30
  F2B8:12BB  .dw loc_F2B8_139D   ; 7, value 32
  F2B8:12BD  .dw loc_F2B8_13B5   ; 8, value 33
  F2B8:12BF  .dw loc_F2B8_13CD   ; 9, value 34
  F2B8:12C1  .dw loc_F2B8_13E5   ; 10, value 35
  F2B8:12C3  .dw loc_F2B8_13FD   ; 11, value 36
  F2B8:12C5  .dw loc_F2B8_1415   ; 12, value 37
  F2B8:12C7  .dw loc_F2B8_142D   ; 13, value 38
  F2B8:12C9  .dw loc_F2B8_1445   ; 14, value 40
  F2B8:12CB  .dw loc_F2B8_145D   ; 15, value 41
  F2B8:12CD  .dw loc_F2B8_1475   ; 16, value 50
  F2B8:12CF  .dw loc_F2B8_148D   ; 17, value 51
  F2B8:12D1  .dw loc_F2B8_14A5   ; 18, value 52
  F2B8:12D3  .dw loc_F2B8_14BD   ; 19, value 53
  F2B8:12D5  .dw loc_F2B8_14D5   ; 20, value 60
  F2B8:12D7  .dw loc_F2B8_14ED   ; 21, value 61
  F2B8:12D9  .dw loc_F2B8_1505   ; 22, value 62
  F2B8:12DB  .dw loc_F2B8_151D   ; 23, value 63
  F2B8:12DD  .dw loc_F2B8_1535   ; 24, value 64
  F2B8:12DF  .dw loc_F2B8_154D   ; 25, value 65
  F2B8:12E1  .dw loc_F2B8_1565   ; 26, value 70
  F2B8:12E3  .dw loc_F2B8_157D   ; 27, value 71
  F2B8:12E5  .dw loc_F2B8_1595   ; 28, value 80
  F2B8:12E7  .dw loc_F2B8_15AD   ; 29, value 81
  F2B8:12E9  .dw loc_F2B8_15C5   ; 30, value 82
  F2B8:12EB  .dw loc_F2B8_15DC   ; 31, value 83
  F2B8:12ED  .dw loc_F2B8_15F3   ; 32, value 84
  F2B8:12EF  .dw loc_F2B8_160A   ; 33, value 85
  F2B8:12F1  .dw loc_F2B8_1621   ; 34, value 86
  F2B8:12F3  .dw loc_F2B8_1638   ; 35, value 87
loc_F2B8_12F5:
  F2B8:12F5  a00415         mov al, byte ptr [0x1504]              ; reg_20_new
  F2B8:12F8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:12FB  a00515         mov al, byte ptr [0x1505]
  F2B8:12FE  a2111a         mov byte ptr [0x1a11], al
  F2B8:1301  a00715         mov al, byte ptr [0x1507]
  F2B8:1304  a2121a         mov byte ptr [0x1a12], al
  F2B8:1307  a00615         mov al, byte ptr [0x1506]              ; reg_20_value
  F2B8:130A  e94003         jmp loc_F2B8_164D
loc_F2B8_130D:
  F2B8:130D  a00815         mov al, byte ptr [0x1508]              ; reg_21_new
  F2B8:1310  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1313  a00915         mov al, byte ptr [0x1509]
  F2B8:1316  a2111a         mov byte ptr [0x1a11], al
  F2B8:1319  a00b15         mov al, byte ptr [0x150b]
  F2B8:131C  a2121a         mov byte ptr [0x1a12], al
  F2B8:131F  a00a15         mov al, byte ptr [0x150a]              ; reg_21_value
  F2B8:1322  e92803         jmp loc_F2B8_164D
loc_F2B8_1325:
  F2B8:1325  a00c15         mov al, byte ptr [0x150c]              ; reg_22_new
  F2B8:1328  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:132B  a00d15         mov al, byte ptr [0x150d]
  F2B8:132E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1331  a00f15         mov al, byte ptr [0x150f]
  F2B8:1334  a2121a         mov byte ptr [0x1a12], al
  F2B8:1337  a00e15         mov al, byte ptr [0x150e]              ; reg_22_value
  F2B8:133A  e91003         jmp loc_F2B8_164D
loc_F2B8_133D:
  F2B8:133D  a01015         mov al, byte ptr [0x1510]              ; reg_23_new
  F2B8:1340  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1343  a01115         mov al, byte ptr [0x1511]
  F2B8:1346  a2111a         mov byte ptr [0x1a11], al
  F2B8:1349  a01315         mov al, byte ptr [0x1513]
  F2B8:134C  a2121a         mov byte ptr [0x1a12], al
  F2B8:134F  a01215         mov al, byte ptr [0x1512]              ; reg_23_value
  F2B8:1352  e9f802         jmp loc_F2B8_164D
loc_F2B8_1355:
  F2B8:1355  a01415         mov al, byte ptr [0x1514]              ; reg_24_new
  F2B8:1358  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:135B  a01515         mov al, byte ptr [0x1515]
  F2B8:135E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1361  a01715         mov al, byte ptr [0x1517]
  F2B8:1364  a2121a         mov byte ptr [0x1a12], al
  F2B8:1367  a01615         mov al, byte ptr [0x1516]              ; reg_24_value
  F2B8:136A  e9e002         jmp loc_F2B8_164D
loc_F2B8_136D:
  F2B8:136D  a0e016         mov al, byte ptr [0x16e0]              ; reg_25_new
  F2B8:1370  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1373  a0e116         mov al, byte ptr [0x16e1]
  F2B8:1376  a2111a         mov byte ptr [0x1a11], al
  F2B8:1379  a0e316         mov al, byte ptr [0x16e3]
  F2B8:137C  a2121a         mov byte ptr [0x1a12], al
  F2B8:137F  a0e216         mov al, byte ptr [0x16e2]              ; reg_25_value
  F2B8:1382  e9c802         jmp loc_F2B8_164D
loc_F2B8_1385:
  F2B8:1385  a01815         mov al, byte ptr [0x1518]              ; reg_30_new
  F2B8:1388  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:138B  a01915         mov al, byte ptr [0x1519]
  F2B8:138E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1391  a01b15         mov al, byte ptr [0x151b]
  F2B8:1394  a2121a         mov byte ptr [0x1a12], al
  F2B8:1397  a01a15         mov al, byte ptr [0x151a]              ; reg_30_value
  F2B8:139A  e9b002         jmp loc_F2B8_164D
loc_F2B8_139D:
  F2B8:139D  a01c15         mov al, byte ptr [0x151c]              ; reg_32_new
  F2B8:13A0  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:13A3  a01d15         mov al, byte ptr [0x151d]
  F2B8:13A6  a2111a         mov byte ptr [0x1a11], al
  F2B8:13A9  a01f15         mov al, byte ptr [0x151f]
  F2B8:13AC  a2121a         mov byte ptr [0x1a12], al
  F2B8:13AF  a01e15         mov al, byte ptr [0x151e]              ; reg_32_value
  F2B8:13B2  e99802         jmp loc_F2B8_164D
loc_F2B8_13B5:
  F2B8:13B5  a02015         mov al, byte ptr [0x1520]              ; reg_33_new
  F2B8:13B8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:13BB  a02115         mov al, byte ptr [0x1521]
  F2B8:13BE  a2111a         mov byte ptr [0x1a11], al
  F2B8:13C1  a02315         mov al, byte ptr [0x1523]
  F2B8:13C4  a2121a         mov byte ptr [0x1a12], al
  F2B8:13C7  a02215         mov al, byte ptr [0x1522]              ; reg_33_value
  F2B8:13CA  e98002         jmp loc_F2B8_164D
loc_F2B8_13CD:
  F2B8:13CD  a02415         mov al, byte ptr [0x1524]              ; reg_34_new
  F2B8:13D0  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:13D3  a02515         mov al, byte ptr [0x1525]
  F2B8:13D6  a2111a         mov byte ptr [0x1a11], al
  F2B8:13D9  a02715         mov al, byte ptr [0x1527]
  F2B8:13DC  a2121a         mov byte ptr [0x1a12], al
  F2B8:13DF  a02615         mov al, byte ptr [0x1526]              ; reg_34_value
  F2B8:13E2  e96802         jmp loc_F2B8_164D
loc_F2B8_13E5:
  F2B8:13E5  a02815         mov al, byte ptr [0x1528]              ; reg_35_new
  F2B8:13E8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:13EB  a02915         mov al, byte ptr [0x1529]
  F2B8:13EE  a2111a         mov byte ptr [0x1a11], al
  F2B8:13F1  a02b15         mov al, byte ptr [0x152b]
  F2B8:13F4  a2121a         mov byte ptr [0x1a12], al
  F2B8:13F7  a02a15         mov al, byte ptr [0x152a]              ; reg_35_value
  F2B8:13FA  e95002         jmp loc_F2B8_164D
loc_F2B8_13FD:
  F2B8:13FD  a02c15         mov al, byte ptr [0x152c]              ; reg_36_new
  F2B8:1400  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1403  a02d15         mov al, byte ptr [0x152d]
  F2B8:1406  a2111a         mov byte ptr [0x1a11], al
  F2B8:1409  a02f15         mov al, byte ptr [0x152f]
  F2B8:140C  a2121a         mov byte ptr [0x1a12], al
  F2B8:140F  a02e15         mov al, byte ptr [0x152e]              ; reg_36_value
  F2B8:1412  e93802         jmp loc_F2B8_164D
loc_F2B8_1415:
  F2B8:1415  a03015         mov al, byte ptr [0x1530]              ; reg_37_new
  F2B8:1418  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:141B  a03115         mov al, byte ptr [0x1531]
  F2B8:141E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1421  a03315         mov al, byte ptr [0x1533]
  F2B8:1424  a2121a         mov byte ptr [0x1a12], al
  F2B8:1427  a03215         mov al, byte ptr [0x1532]              ; reg_37_value
  F2B8:142A  e92002         jmp loc_F2B8_164D
loc_F2B8_142D:
  F2B8:142D  a03415         mov al, byte ptr [0x1534]              ; reg_38_new
  F2B8:1430  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1433  a03515         mov al, byte ptr [0x1535]
  F2B8:1436  a2111a         mov byte ptr [0x1a11], al
  F2B8:1439  a03715         mov al, byte ptr [0x1537]
  F2B8:143C  a2121a         mov byte ptr [0x1a12], al
  F2B8:143F  a03615         mov al, byte ptr [0x1536]              ; reg_38_value
  F2B8:1442  e90802         jmp loc_F2B8_164D
loc_F2B8_1445:
  F2B8:1445  a03815         mov al, byte ptr [0x1538]              ; reg_40_new
  F2B8:1448  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:144B  a03915         mov al, byte ptr [0x1539]
  F2B8:144E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1451  a03b15         mov al, byte ptr [0x153b]
  F2B8:1454  a2121a         mov byte ptr [0x1a12], al
  F2B8:1457  a03a15         mov al, byte ptr [0x153a]              ; reg_40_value
  F2B8:145A  e9f001         jmp loc_F2B8_164D
loc_F2B8_145D:
  F2B8:145D  a03c15         mov al, byte ptr [0x153c]              ; reg_41_new
  F2B8:1460  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1463  a03d15         mov al, byte ptr [0x153d]
  F2B8:1466  a2111a         mov byte ptr [0x1a11], al
  F2B8:1469  a03f15         mov al, byte ptr [0x153f]
  F2B8:146C  a2121a         mov byte ptr [0x1a12], al
  F2B8:146F  a03e15         mov al, byte ptr [0x153e]              ; reg_41_value
  F2B8:1472  e9d801         jmp loc_F2B8_164D
loc_F2B8_1475:
  F2B8:1475  a04015         mov al, byte ptr [0x1540]              ; reg_50_new
  F2B8:1478  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:147B  a04115         mov al, byte ptr [0x1541]
  F2B8:147E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1481  a04315         mov al, byte ptr [0x1543]
  F2B8:1484  a2121a         mov byte ptr [0x1a12], al
  F2B8:1487  a04215         mov al, byte ptr [0x1542]              ; reg_50_value
  F2B8:148A  e9c001         jmp loc_F2B8_164D
loc_F2B8_148D:
  F2B8:148D  a04415         mov al, byte ptr [0x1544]              ; reg_51_new
  F2B8:1490  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1493  a04515         mov al, byte ptr [0x1545]
  F2B8:1496  a2111a         mov byte ptr [0x1a11], al
  F2B8:1499  a04715         mov al, byte ptr [0x1547]
  F2B8:149C  a2121a         mov byte ptr [0x1a12], al
  F2B8:149F  a04615         mov al, byte ptr [0x1546]              ; reg_51_value
  F2B8:14A2  e9a801         jmp loc_F2B8_164D
loc_F2B8_14A5:
  F2B8:14A5  a04815         mov al, byte ptr [0x1548]              ; reg_52_new
  F2B8:14A8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:14AB  a04915         mov al, byte ptr [0x1549]
  F2B8:14AE  a2111a         mov byte ptr [0x1a11], al
  F2B8:14B1  a04b15         mov al, byte ptr [0x154b]
  F2B8:14B4  a2121a         mov byte ptr [0x1a12], al
  F2B8:14B7  a04a15         mov al, byte ptr [0x154a]              ; reg_52_value
  F2B8:14BA  e99001         jmp loc_F2B8_164D
loc_F2B8_14BD:
  F2B8:14BD  a04c15         mov al, byte ptr [0x154c]              ; reg_53_new
  F2B8:14C0  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:14C3  a04d15         mov al, byte ptr [0x154d]
  F2B8:14C6  a2111a         mov byte ptr [0x1a11], al
  F2B8:14C9  a04f15         mov al, byte ptr [0x154f]
  F2B8:14CC  a2121a         mov byte ptr [0x1a12], al
  F2B8:14CF  a04e15         mov al, byte ptr [0x154e]              ; reg_53_value
  F2B8:14D2  e97801         jmp loc_F2B8_164D
loc_F2B8_14D5:
  F2B8:14D5  a05015         mov al, byte ptr [0x1550]              ; reg_60_new
  F2B8:14D8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:14DB  a05115         mov al, byte ptr [0x1551]
  F2B8:14DE  a2111a         mov byte ptr [0x1a11], al
  F2B8:14E1  a05315         mov al, byte ptr [0x1553]
  F2B8:14E4  a2121a         mov byte ptr [0x1a12], al
  F2B8:14E7  a05215         mov al, byte ptr [0x1552]              ; reg_60_value
  F2B8:14EA  e96001         jmp loc_F2B8_164D
loc_F2B8_14ED:
  F2B8:14ED  a05415         mov al, byte ptr [0x1554]              ; reg_61_new
  F2B8:14F0  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:14F3  a05515         mov al, byte ptr [0x1555]
  F2B8:14F6  a2111a         mov byte ptr [0x1a11], al
  F2B8:14F9  a05715         mov al, byte ptr [0x1557]
  F2B8:14FC  a2121a         mov byte ptr [0x1a12], al
  F2B8:14FF  a05615         mov al, byte ptr [0x1556]              ; reg_61_value
  F2B8:1502  e94801         jmp loc_F2B8_164D
loc_F2B8_1505:
  F2B8:1505  a05815         mov al, byte ptr [0x1558]              ; reg_62_new
  F2B8:1508  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:150B  a05915         mov al, byte ptr [0x1559]
  F2B8:150E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1511  a05b15         mov al, byte ptr [0x155b]
  F2B8:1514  a2121a         mov byte ptr [0x1a12], al
  F2B8:1517  a05a15         mov al, byte ptr [0x155a]              ; reg_62_value
  F2B8:151A  e93001         jmp loc_F2B8_164D
loc_F2B8_151D:
  F2B8:151D  a05c15         mov al, byte ptr [0x155c]              ; reg_63_new
  F2B8:1520  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1523  a05d15         mov al, byte ptr [0x155d]
  F2B8:1526  a2111a         mov byte ptr [0x1a11], al
  F2B8:1529  a05f15         mov al, byte ptr [0x155f]
  F2B8:152C  a2121a         mov byte ptr [0x1a12], al
  F2B8:152F  a05e15         mov al, byte ptr [0x155e]              ; reg_63_value
  F2B8:1532  e91801         jmp loc_F2B8_164D
loc_F2B8_1535:
  F2B8:1535  a06015         mov al, byte ptr [0x1560]              ; reg_64_new
  F2B8:1538  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:153B  a06115         mov al, byte ptr [0x1561]
  F2B8:153E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1541  a06315         mov al, byte ptr [0x1563]
  F2B8:1544  a2121a         mov byte ptr [0x1a12], al
  F2B8:1547  a06215         mov al, byte ptr [0x1562]              ; reg_64_value
  F2B8:154A  e90001         jmp loc_F2B8_164D
loc_F2B8_154D:
  F2B8:154D  a06415         mov al, byte ptr [0x1564]              ; reg_65_new
  F2B8:1550  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1553  a06515         mov al, byte ptr [0x1565]
  F2B8:1556  a2111a         mov byte ptr [0x1a11], al
  F2B8:1559  a06715         mov al, byte ptr [0x1567]
  F2B8:155C  a2121a         mov byte ptr [0x1a12], al
  F2B8:155F  a06615         mov al, byte ptr [0x1566]              ; reg_65_value
  F2B8:1562  e9e800         jmp loc_F2B8_164D
loc_F2B8_1565:
  F2B8:1565  a06815         mov al, byte ptr [0x1568]              ; reg_70_new
  F2B8:1568  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:156B  a06915         mov al, byte ptr [0x1569]
  F2B8:156E  a2111a         mov byte ptr [0x1a11], al
  F2B8:1571  a06b15         mov al, byte ptr [0x156b]
  F2B8:1574  a2121a         mov byte ptr [0x1a12], al
  F2B8:1577  a06a15         mov al, byte ptr [0x156a]              ; reg_70_value
  F2B8:157A  e9d000         jmp loc_F2B8_164D
loc_F2B8_157D:
  F2B8:157D  a06c15         mov al, byte ptr [0x156c]              ; reg_71_new
  F2B8:1580  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1583  a06d15         mov al, byte ptr [0x156d]
  F2B8:1586  a2111a         mov byte ptr [0x1a11], al
  F2B8:1589  a06f15         mov al, byte ptr [0x156f]
  F2B8:158C  a2121a         mov byte ptr [0x1a12], al
  F2B8:158F  a06e15         mov al, byte ptr [0x156e]              ; reg_71_value
  F2B8:1592  e9b800         jmp loc_F2B8_164D
loc_F2B8_1595:
  F2B8:1595  a07015         mov al, byte ptr [0x1570]              ; reg_80_new
  F2B8:1598  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:159B  a07115         mov al, byte ptr [0x1571]
  F2B8:159E  a2111a         mov byte ptr [0x1a11], al
  F2B8:15A1  a07315         mov al, byte ptr [0x1573]
  F2B8:15A4  a2121a         mov byte ptr [0x1a12], al
  F2B8:15A7  a07215         mov al, byte ptr [0x1572]              ; reg_80_value
  F2B8:15AA  e9a000         jmp loc_F2B8_164D
loc_F2B8_15AD:
  F2B8:15AD  a07415         mov al, byte ptr [0x1574]              ; reg_81_new
  F2B8:15B0  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:15B3  a07515         mov al, byte ptr [0x1575]
  F2B8:15B6  a2111a         mov byte ptr [0x1a11], al
  F2B8:15B9  a07715         mov al, byte ptr [0x1577]
  F2B8:15BC  a2121a         mov byte ptr [0x1a12], al
  F2B8:15BF  a07615         mov al, byte ptr [0x1576]              ; reg_81_value
  F2B8:15C2  e98800         jmp loc_F2B8_164D
loc_F2B8_15C5:
  F2B8:15C5  a07815         mov al, byte ptr [0x1578]              ; reg_82_new
  F2B8:15C8  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:15CB  a07915         mov al, byte ptr [0x1579]
  F2B8:15CE  a2111a         mov byte ptr [0x1a11], al
  F2B8:15D1  a07b15         mov al, byte ptr [0x157b]
  F2B8:15D4  a2121a         mov byte ptr [0x1a12], al
  F2B8:15D7  a07a15         mov al, byte ptr [0x157a]              ; reg_82_value
  F2B8:15DA  eb71           jmp loc_F2B8_164D
loc_F2B8_15DC:
  F2B8:15DC  a07c15         mov al, byte ptr [0x157c]              ; reg_83_new
  F2B8:15DF  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:15E2  a07d15         mov al, byte ptr [0x157d]
  F2B8:15E5  a2111a         mov byte ptr [0x1a11], al
  F2B8:15E8  a07f15         mov al, byte ptr [0x157f]
  F2B8:15EB  a2121a         mov byte ptr [0x1a12], al
  F2B8:15EE  a07e15         mov al, byte ptr [0x157e]              ; reg_83_value
  F2B8:15F1  eb5a           jmp loc_F2B8_164D
loc_F2B8_15F3:
  F2B8:15F3  a08015         mov al, byte ptr [0x1580]              ; reg_84_new
  F2B8:15F6  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:15F9  a08115         mov al, byte ptr [0x1581]
  F2B8:15FC  a2111a         mov byte ptr [0x1a11], al
  F2B8:15FF  a08315         mov al, byte ptr [0x1583]
  F2B8:1602  a2121a         mov byte ptr [0x1a12], al
  F2B8:1605  a08215         mov al, byte ptr [0x1582]              ; reg_84_value
  F2B8:1608  eb43           jmp loc_F2B8_164D
loc_F2B8_160A:
  F2B8:160A  a08415         mov al, byte ptr [0x1584]              ; reg_85_new
  F2B8:160D  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1610  a08515         mov al, byte ptr [0x1585]
  F2B8:1613  a2111a         mov byte ptr [0x1a11], al
  F2B8:1616  a08715         mov al, byte ptr [0x1587]
  F2B8:1619  a2121a         mov byte ptr [0x1a12], al
  F2B8:161C  a08615         mov al, byte ptr [0x1586]              ; reg_85_value
  F2B8:161F  eb2c           jmp loc_F2B8_164D
loc_F2B8_1621:
  F2B8:1621  a08815         mov al, byte ptr [0x1588]              ; reg_86_new
  F2B8:1624  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:1627  a08915         mov al, byte ptr [0x1589]
  F2B8:162A  a2111a         mov byte ptr [0x1a11], al
  F2B8:162D  a08b15         mov al, byte ptr [0x158b]
  F2B8:1630  a2121a         mov byte ptr [0x1a12], al
  F2B8:1633  a08a15         mov al, byte ptr [0x158a]              ; reg_86_value
  F2B8:1636  eb15           jmp loc_F2B8_164D
loc_F2B8_1638:
  F2B8:1638  a08c15         mov al, byte ptr [0x158c]              ; reg_87_new
  F2B8:163B  a2101a         mov byte ptr [0x1a10], al              ; c8_answer
  F2B8:163E  a08d15         mov al, byte ptr [0x158d]
  F2B8:1641  a2111a         mov byte ptr [0x1a11], al
  F2B8:1644  a08f15         mov al, byte ptr [0x158f]
  F2B8:1647  a2121a         mov byte ptr [0x1a12], al
  F2B8:164A  a08e15         mov al, byte ptr [0x158e]              ; reg_87_value
loc_F2B8_164D:
  F2B8:164D  a2131a         mov byte ptr [0x1a13], al
loc_F2B8_1650:
  F2B8:1650  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1653  2ae4           sub ah, ah
  F2B8:1655  50             push ax
  F2B8:1656  b8101a         mov ax, 0x1a10                         ; c8_answer
  F2B8:1659  1e             push ds
  F2B8:165A  50             push ax
  F2B8:165B  2bc0           sub ax, ax
  F2B8:165D  50             push ax
  F2B8:165E  9a28036ef2     lcall dma_setup
  F2B8:1663  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1666  2ae4           sub ah, ah
  F2B8:1668  50             push ax
  F2B8:1669  2bc0           sub ax, ax
  F2B8:166B  50             push ax
  F2B8:166C  9a22046ef2     lcall scsi_data_phase
  F2B8:1671  9a87046ef2     lcall scsi_run_transfer
  F2B8:1676  2bc0           sub ax, ax
  F2B8:1678  50             push ax
  F2B8:1679  9ad7026ef2     lcall scsi_set_status
  F2B8:167E  83c40e         add sp, 0xe
  F2B8:1681  5f             pop di
  F2B8:1682  1f             pop ds
  F2B8:1683  5d             pop bp
  F2B8:1684  cb             retf 

; ---------------- cdb_C6_read_gun   linear F4205
; C6: one register of the gun
; called from F2B8:02C5
cdb_C6_read_gun:
  F2B8:1685  55             push bp
  F2B8:1686  8bec           mov bp, sp
  F2B8:1688  1e             push ds
  F2B8:1689  b84000         mov ax, 0x40
  F2B8:168C  8ed8           mov ds, ax
  F2B8:168E  8a5e07         mov bl, byte ptr [bp + 7]
  F2B8:1691  2aff           sub bh, bh
  F2B8:1693  83eb10         sub bx, 0x10
  F2B8:1696  83fb07         cmp bx, 7
  F2B8:1699  7603           jbe loc_F2B8_169E
  F2B8:169B  e9d200         jmp loc_F2B8_1770
loc_F2B8_169E:
  F2B8:169E  d1e3           shl bx, 1
  F2B8:16A0  2effa7a516     jmp word ptr cs:[bx + 0x16a5]
  ; jump table, 8 entries
  F2B8:16A5  .dw loc_F2B8_16B5   ; 0
  F2B8:16A7  .dw loc_F2B8_16CD   ; 1
  F2B8:16A9  .dw loc_F2B8_16E5   ; 2
  F2B8:16AB  .dw loc_F2B8_16FC   ; 3
  F2B8:16AD  .dw loc_F2B8_1713   ; 4
  F2B8:16AF  .dw loc_F2B8_172A   ; 5
  F2B8:16B1  .dw loc_F2B8_1741   ; 6
  F2B8:16B3  .dw loc_F2B8_1758   ; 7
loc_F2B8_16B5:
  F2B8:16B5  a0ec14         mov al, byte ptr [0x14ec]              ; reg_10_new
  F2B8:16B8  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:16BB  a0ed14         mov al, byte ptr [0x14ed]
  F2B8:16BE  a2151a         mov byte ptr [0x1a15], al
  F2B8:16C1  a0ef14         mov al, byte ptr [0x14ef]
  F2B8:16C4  a2161a         mov byte ptr [0x1a16], al
  F2B8:16C7  a0ee14         mov al, byte ptr [0x14ee]              ; reg_10_value
  F2B8:16CA  e9a000         jmp loc_F2B8_176D
loc_F2B8_16CD:
  F2B8:16CD  a0f014         mov al, byte ptr [0x14f0]              ; reg_11_new
  F2B8:16D0  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:16D3  a0f114         mov al, byte ptr [0x14f1]
  F2B8:16D6  a2151a         mov byte ptr [0x1a15], al
  F2B8:16D9  a0f314         mov al, byte ptr [0x14f3]
  F2B8:16DC  a2161a         mov byte ptr [0x1a16], al
  F2B8:16DF  a0f214         mov al, byte ptr [0x14f2]              ; reg_11_value
  F2B8:16E2  e98800         jmp loc_F2B8_176D
loc_F2B8_16E5:
  F2B8:16E5  a0f414         mov al, byte ptr [0x14f4]              ; reg_12_new
  F2B8:16E8  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:16EB  a0f514         mov al, byte ptr [0x14f5]
  F2B8:16EE  a2151a         mov byte ptr [0x1a15], al
  F2B8:16F1  a0f714         mov al, byte ptr [0x14f7]
  F2B8:16F4  a2161a         mov byte ptr [0x1a16], al
  F2B8:16F7  a0f614         mov al, byte ptr [0x14f6]              ; reg_12_value
  F2B8:16FA  eb71           jmp loc_F2B8_176D
loc_F2B8_16FC:
  F2B8:16FC  a0f814         mov al, byte ptr [0x14f8]              ; reg_13_new
  F2B8:16FF  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:1702  a0f914         mov al, byte ptr [0x14f9]
  F2B8:1705  a2151a         mov byte ptr [0x1a15], al
  F2B8:1708  a0fb14         mov al, byte ptr [0x14fb]
  F2B8:170B  a2161a         mov byte ptr [0x1a16], al
  F2B8:170E  a0fa14         mov al, byte ptr [0x14fa]              ; reg_13_value
  F2B8:1711  eb5a           jmp loc_F2B8_176D
loc_F2B8_1713:
  F2B8:1713  a0fc14         mov al, byte ptr [0x14fc]              ; reg_14_new
  F2B8:1716  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:1719  a0fd14         mov al, byte ptr [0x14fd]
  F2B8:171C  a2151a         mov byte ptr [0x1a15], al
  F2B8:171F  a0ff14         mov al, byte ptr [0x14ff]
  F2B8:1722  a2161a         mov byte ptr [0x1a16], al
  F2B8:1725  a0fe14         mov al, byte ptr [0x14fe]              ; reg_14_value
  F2B8:1728  eb43           jmp loc_F2B8_176D
loc_F2B8_172A:
  F2B8:172A  a00015         mov al, byte ptr [0x1500]              ; reg_15_new
  F2B8:172D  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:1730  a00115         mov al, byte ptr [0x1501]
  F2B8:1733  a2151a         mov byte ptr [0x1a15], al
  F2B8:1736  a00315         mov al, byte ptr [0x1503]
  F2B8:1739  a2161a         mov byte ptr [0x1a16], al
  F2B8:173C  a00215         mov al, byte ptr [0x1502]              ; reg_15_value
  F2B8:173F  eb2c           jmp loc_F2B8_176D
loc_F2B8_1741:
  F2B8:1741  a06c16         mov al, byte ptr [0x166c]              ; reg_16_new
  F2B8:1744  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:1747  a06d16         mov al, byte ptr [0x166d]
  F2B8:174A  a2151a         mov byte ptr [0x1a15], al
  F2B8:174D  a06f16         mov al, byte ptr [0x166f]
  F2B8:1750  a2161a         mov byte ptr [0x1a16], al
  F2B8:1753  a06e16         mov al, byte ptr [0x166e]              ; reg_16_value
  F2B8:1756  eb15           jmp loc_F2B8_176D
loc_F2B8_1758:
  F2B8:1758  a0e416         mov al, byte ptr [0x16e4]              ; reg_1A_new
  F2B8:175B  a2141a         mov byte ptr [0x1a14], al              ; c6_answer
  F2B8:175E  a0e516         mov al, byte ptr [0x16e5]
  F2B8:1761  a2151a         mov byte ptr [0x1a15], al
  F2B8:1764  a0e716         mov al, byte ptr [0x16e7]
  F2B8:1767  a2161a         mov byte ptr [0x1a16], al
  F2B8:176A  a0e616         mov al, byte ptr [0x16e6]              ; reg_1A_value
loc_F2B8_176D:
  F2B8:176D  a2171a         mov byte ptr [0x1a17], al
loc_F2B8_1770:
  F2B8:1770  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1773  2ae4           sub ah, ah
  F2B8:1775  50             push ax
  F2B8:1776  b8141a         mov ax, 0x1a14                         ; c6_answer
  F2B8:1779  1e             push ds
  F2B8:177A  50             push ax
  F2B8:177B  2bc0           sub ax, ax
  F2B8:177D  50             push ax
  F2B8:177E  9a28036ef2     lcall dma_setup
  F2B8:1783  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1786  2ae4           sub ah, ah
  F2B8:1788  50             push ax
  F2B8:1789  2bc0           sub ax, ax
  F2B8:178B  50             push ax
  F2B8:178C  9a22046ef2     lcall scsi_data_phase
  F2B8:1791  9a87046ef2     lcall scsi_run_transfer
  F2B8:1796  2bc0           sub ax, ax
  F2B8:1798  50             push ax
  F2B8:1799  9ad7026ef2     lcall scsi_set_status
  F2B8:179E  83c40e         add sp, 0xe
  F2B8:17A1  1f             pop ds
  F2B8:17A2  5d             pop bp
  F2B8:17A3  cb             retf 

; ---------------- cdb_C7_read_lab6   linear F4324
; C7: gun values of the LaB6 machines, 18 bytes
; called from F2B8:02DD
cdb_C7_read_lab6:
  F2B8:17A4  55             push bp
  F2B8:17A5  8bec           mov bp, sp
  F2B8:17A7  1e             push ds
  F2B8:17A8  b84000         mov ax, 0x40
  F2B8:17AB  8ed8           mov ds, ax
  F2B8:17AD  8a4607         mov al, byte ptr [bp + 7]
  F2B8:17B0  2ae4           sub ah, ah
  F2B8:17B2  0ac0           or al, al
  F2B8:17B4  7578           jne loc_F2B8_182E
  F2B8:17B6  c606181a00     mov byte ptr [0x1a18], 0               ; c7_answer
  F2B8:17BB  f606c21404     test byte ptr [0x14c2], 4              ; reg_03_value
  F2B8:17C0  7407           je loc_F2B8_17C9
  F2B8:17C2  c606191a01     mov byte ptr [0x1a19], 1
  F2B8:17C7  eb05           jmp loc_F2B8_17CE
loc_F2B8_17C9:
  F2B8:17C9  c606191a00     mov byte ptr [0x1a19], 0
loc_F2B8_17CE:
  F2B8:17CE  a07316         mov al, byte ptr [0x1673]
  F2B8:17D1  a21a1a         mov byte ptr [0x1a1a], al
  F2B8:17D4  a07216         mov al, byte ptr [0x1672]              ; reg_19_value
  F2B8:17D7  a21b1a         mov byte ptr [0x1a1b], al
  F2B8:17DA  a07716         mov al, byte ptr [0x1677]
  F2B8:17DD  a21c1a         mov byte ptr [0x1a1c], al
  F2B8:17E0  a07616         mov al, byte ptr [0x1676]              ; reg_E9_value
  F2B8:17E3  a21d1a         mov byte ptr [0x1a1d], al
  F2B8:17E6  a07b16         mov al, byte ptr [0x167b]
  F2B8:17E9  a21e1a         mov byte ptr [0x1a1e], al
  F2B8:17EC  a07a16         mov al, byte ptr [0x167a]              ; reg_EA_value
  F2B8:17EF  a21f1a         mov byte ptr [0x1a1f], al
  F2B8:17F2  a07f16         mov al, byte ptr [0x167f]
  F2B8:17F5  a2201a         mov byte ptr [0x1a20], al
  F2B8:17F8  a07e16         mov al, byte ptr [0x167e]              ; reg_EB_value
  F2B8:17FB  a2211a         mov byte ptr [0x1a21], al
  F2B8:17FE  a08316         mov al, byte ptr [0x1683]
  F2B8:1801  a2221a         mov byte ptr [0x1a22], al
  F2B8:1804  a08216         mov al, byte ptr [0x1682]              ; reg_EC_value
  F2B8:1807  a2231a         mov byte ptr [0x1a23], al
  F2B8:180A  a08716         mov al, byte ptr [0x1687]
  F2B8:180D  a2241a         mov byte ptr [0x1a24], al
  F2B8:1810  a08616         mov al, byte ptr [0x1686]              ; reg_ED_value
  F2B8:1813  a2251a         mov byte ptr [0x1a25], al
  F2B8:1816  a08b16         mov al, byte ptr [0x168b]
  F2B8:1819  a2261a         mov byte ptr [0x1a26], al
  F2B8:181C  a08a16         mov al, byte ptr [0x168a]              ; reg_EE_value
  F2B8:181F  a2271a         mov byte ptr [0x1a27], al
  F2B8:1822  a08f16         mov al, byte ptr [0x168f]
  F2B8:1825  a2281a         mov byte ptr [0x1a28], al
  F2B8:1828  a08e16         mov al, byte ptr [0x168e]              ; reg_EF_value
  F2B8:182B  a2291a         mov byte ptr [0x1a29], al
loc_F2B8_182E:
  F2B8:182E  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1831  2ae4           sub ah, ah
  F2B8:1833  50             push ax
  F2B8:1834  b8181a         mov ax, 0x1a18                         ; c7_answer
  F2B8:1837  1e             push ds
  F2B8:1838  50             push ax
  F2B8:1839  2bc0           sub ax, ax
  F2B8:183B  50             push ax
  F2B8:183C  9a28036ef2     lcall dma_setup
  F2B8:1841  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1844  2ae4           sub ah, ah
  F2B8:1846  50             push ax
  F2B8:1847  2bc0           sub ax, ax
  F2B8:1849  50             push ax
  F2B8:184A  9a22046ef2     lcall scsi_data_phase
  F2B8:184F  9a87046ef2     lcall scsi_run_transfer
  F2B8:1854  2bc0           sub ax, ax
  F2B8:1856  50             push ax
  F2B8:1857  9ad7026ef2     lcall scsi_set_status
  F2B8:185C  83c40e         add sp, 0xe
  F2B8:185F  1f             pop ds
  F2B8:1860  5d             pop bp
  F2B8:1861  cb             retf 

; ---------------- cdb_C4_read_vacuum   linear F43E2
; C4: one register of the vacuum
; called from F2B8:0296
cdb_C4_read_vacuum:
  F2B8:1862  55             push bp
  F2B8:1863  8bec           mov bp, sp
  F2B8:1865  1e             push ds
  F2B8:1866  b84000         mov ax, 0x40
  F2B8:1869  8ed8           mov ds, ax
  F2B8:186B  8a5e07         mov bl, byte ptr [bp + 7]
  F2B8:186E  2aff           sub bh, bh
  F2B8:1870  83fb04         cmp bx, 4
  F2B8:1873  7603           jbe loc_F2B8_1878
  F2B8:1875  e98500         jmp loc_F2B8_18FD
loc_F2B8_1878:
  F2B8:1878  d1e3           shl bx, 1
  F2B8:187A  2effa77f18     jmp word ptr cs:[bx + 0x187f]
  ; jump table, 5 entries
  F2B8:187F  .dw loc_F2B8_1889   ; 0
  F2B8:1881  .dw loc_F2B8_18A0   ; 1
  F2B8:1883  .dw loc_F2B8_18B7   ; 2
  F2B8:1885  .dw loc_F2B8_18CE   ; 3
  F2B8:1887  .dw loc_F2B8_18E5   ; 4
loc_F2B8_1889:
  F2B8:1889  a0b414         mov al, byte ptr [0x14b4]              ; reg_00_new
  F2B8:188C  a22a1a         mov byte ptr [0x1a2a], al              ; c4_answer
  F2B8:188F  a0b514         mov al, byte ptr [0x14b5]
  F2B8:1892  a22b1a         mov byte ptr [0x1a2b], al
  F2B8:1895  a0b714         mov al, byte ptr [0x14b7]
  F2B8:1898  a22c1a         mov byte ptr [0x1a2c], al
  F2B8:189B  a0b614         mov al, byte ptr [0x14b6]              ; reg_00_value
  F2B8:189E  eb5a           jmp loc_F2B8_18FA
loc_F2B8_18A0:
  F2B8:18A0  a0b814         mov al, byte ptr [0x14b8]              ; reg_01_new
  F2B8:18A3  a22a1a         mov byte ptr [0x1a2a], al              ; c4_answer
  F2B8:18A6  a0b914         mov al, byte ptr [0x14b9]
  F2B8:18A9  a22b1a         mov byte ptr [0x1a2b], al
  F2B8:18AC  a0bb14         mov al, byte ptr [0x14bb]
  F2B8:18AF  a22c1a         mov byte ptr [0x1a2c], al
  F2B8:18B2  a0ba14         mov al, byte ptr [0x14ba]              ; reg_01_value
  F2B8:18B5  eb43           jmp loc_F2B8_18FA
loc_F2B8_18B7:
  F2B8:18B7  a0bc14         mov al, byte ptr [0x14bc]              ; reg_02_new
  F2B8:18BA  a22a1a         mov byte ptr [0x1a2a], al              ; c4_answer
  F2B8:18BD  a0bd14         mov al, byte ptr [0x14bd]
  F2B8:18C0  a22b1a         mov byte ptr [0x1a2b], al
  F2B8:18C3  a0bf14         mov al, byte ptr [0x14bf]
  F2B8:18C6  a22c1a         mov byte ptr [0x1a2c], al
  F2B8:18C9  a0be14         mov al, byte ptr [0x14be]              ; reg_02_value
  F2B8:18CC  eb2c           jmp loc_F2B8_18FA
loc_F2B8_18CE:
  F2B8:18CE  a0c014         mov al, byte ptr [0x14c0]              ; reg_03_new
  F2B8:18D1  a22a1a         mov byte ptr [0x1a2a], al              ; c4_answer
  F2B8:18D4  a0c114         mov al, byte ptr [0x14c1]
  F2B8:18D7  a22b1a         mov byte ptr [0x1a2b], al
  F2B8:18DA  a0c314         mov al, byte ptr [0x14c3]
  F2B8:18DD  a22c1a         mov byte ptr [0x1a2c], al
  F2B8:18E0  a0c214         mov al, byte ptr [0x14c2]              ; reg_03_value
  F2B8:18E3  eb15           jmp loc_F2B8_18FA
loc_F2B8_18E5:
  F2B8:18E5  a0e814         mov al, byte ptr [0x14e8]              ; reg_0F_new
  F2B8:18E8  a22a1a         mov byte ptr [0x1a2a], al              ; c4_answer
  F2B8:18EB  a0e914         mov al, byte ptr [0x14e9]
  F2B8:18EE  a22b1a         mov byte ptr [0x1a2b], al
  F2B8:18F1  a0eb14         mov al, byte ptr [0x14eb]
  F2B8:18F4  a22c1a         mov byte ptr [0x1a2c], al
  F2B8:18F7  a0ea14         mov al, byte ptr [0x14ea]              ; reg_0F_value
loc_F2B8_18FA:
  F2B8:18FA  a22d1a         mov byte ptr [0x1a2d], al
loc_F2B8_18FD:
  F2B8:18FD  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1900  2ae4           sub ah, ah
  F2B8:1902  50             push ax
  F2B8:1903  b82a1a         mov ax, 0x1a2a                         ; c4_answer
  F2B8:1906  1e             push ds
  F2B8:1907  50             push ax
  F2B8:1908  2bc0           sub ax, ax
  F2B8:190A  50             push ax
  F2B8:190B  9a28036ef2     lcall dma_setup
  F2B8:1910  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1913  2ae4           sub ah, ah
  F2B8:1915  50             push ax
  F2B8:1916  2bc0           sub ax, ax
  F2B8:1918  50             push ax
  F2B8:1919  9a22046ef2     lcall scsi_data_phase
  F2B8:191E  9a87046ef2     lcall scsi_run_transfer
  F2B8:1923  2bc0           sub ax, ax
  F2B8:1925  50             push ax
  F2B8:1926  9ad7026ef2     lcall scsi_set_status
  F2B8:192B  83c40e         add sp, 0xe
  F2B8:192E  1f             pop ds
  F2B8:192F  5d             pop bp
  F2B8:1930  cb             retf 

; ---------------- cdb_C5_read_lv   linear F44B1
; C5: one register of the low vacuum, or its table
; called from F2B8:02AD
cdb_C5_read_lv:
  F2B8:1931  55             push bp
  F2B8:1932  8bec           mov bp, sp
  F2B8:1934  1e             push ds
  F2B8:1935  b84000         mov ax, 0x40
  F2B8:1938  8ed8           mov ds, ax
  F2B8:193A  8a5e07         mov bl, byte ptr [bp + 7]
  F2B8:193D  2aff           sub bh, bh
  F2B8:193F  83eb04         sub bx, 4
  F2B8:1942  83fb0d         cmp bx, 0xd
  F2B8:1945  7603           jbe loc_F2B8_194A
  F2B8:1947  e92b01         jmp loc_F2B8_1A75
loc_F2B8_194A:
  F2B8:194A  d1e3           shl bx, 1
  F2B8:194C  2effa75119     jmp word ptr cs:[bx + 0x1951]
  ; jump table, 14 entries
  F2B8:1951  .dw loc_F2B8_196D   ; 0
  F2B8:1953  .dw loc_F2B8_1985   ; 1
  F2B8:1955  .dw loc_F2B8_199D   ; 2
  F2B8:1957  .dw loc_F2B8_19B5   ; 3
  F2B8:1959  .dw loc_F2B8_19CD   ; 4
  F2B8:195B  .dw loc_F2B8_19E5   ; 5
  F2B8:195D  .dw loc_F2B8_19FC   ; 6
  F2B8:195F  .dw loc_F2B8_1A13   ; 7
  F2B8:1961  .dw loc_F2B8_1A75   ; 8
  F2B8:1963  .dw loc_F2B8_1A75   ; 9
  F2B8:1965  .dw loc_F2B8_1A75   ; 10
  F2B8:1967  .dw loc_F2B8_1A75   ; 11
  F2B8:1969  .dw loc_F2B8_1A2A   ; 12
  F2B8:196B  .dw loc_F2B8_1A5D   ; 13
loc_F2B8_196D:
  F2B8:196D  a0c414         mov al, byte ptr [0x14c4]              ; reg_04_new
  F2B8:1970  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:1973  a0c514         mov al, byte ptr [0x14c5]
  F2B8:1976  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:1979  a0c714         mov al, byte ptr [0x14c7]
  F2B8:197C  a2301a         mov byte ptr [0x1a30], al
  F2B8:197F  a0c614         mov al, byte ptr [0x14c6]              ; reg_04_value
  F2B8:1982  e9ed00         jmp loc_F2B8_1A72
loc_F2B8_1985:
  F2B8:1985  a0c814         mov al, byte ptr [0x14c8]              ; reg_05_new
  F2B8:1988  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:198B  a0c914         mov al, byte ptr [0x14c9]
  F2B8:198E  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:1991  a0cb14         mov al, byte ptr [0x14cb]
  F2B8:1994  a2301a         mov byte ptr [0x1a30], al
  F2B8:1997  a0ca14         mov al, byte ptr [0x14ca]              ; reg_05_value
  F2B8:199A  e9d500         jmp loc_F2B8_1A72
loc_F2B8_199D:
  F2B8:199D  a0cc14         mov al, byte ptr [0x14cc]              ; reg_06_new
  F2B8:19A0  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:19A3  a0cd14         mov al, byte ptr [0x14cd]
  F2B8:19A6  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:19A9  a0cf14         mov al, byte ptr [0x14cf]
  F2B8:19AC  a2301a         mov byte ptr [0x1a30], al
  F2B8:19AF  a0ce14         mov al, byte ptr [0x14ce]              ; reg_06_value
  F2B8:19B2  e9bd00         jmp loc_F2B8_1A72
loc_F2B8_19B5:
  F2B8:19B5  a0d014         mov al, byte ptr [0x14d0]              ; reg_07_new
  F2B8:19B8  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:19BB  a0d114         mov al, byte ptr [0x14d1]
  F2B8:19BE  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:19C1  a0d314         mov al, byte ptr [0x14d3]
  F2B8:19C4  a2301a         mov byte ptr [0x1a30], al
  F2B8:19C7  a0d214         mov al, byte ptr [0x14d2]              ; reg_07_value
  F2B8:19CA  e9a500         jmp loc_F2B8_1A72
loc_F2B8_19CD:
  F2B8:19CD  a0d414         mov al, byte ptr [0x14d4]              ; reg_08_new
  F2B8:19D0  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:19D3  a0d514         mov al, byte ptr [0x14d5]
  F2B8:19D6  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:19D9  a0d714         mov al, byte ptr [0x14d7]
  F2B8:19DC  a2301a         mov byte ptr [0x1a30], al
  F2B8:19DF  a0d614         mov al, byte ptr [0x14d6]              ; reg_08_value
  F2B8:19E2  e98d00         jmp loc_F2B8_1A72
loc_F2B8_19E5:
  F2B8:19E5  a0d814         mov al, byte ptr [0x14d8]              ; reg_09_new
  F2B8:19E8  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:19EB  a0d914         mov al, byte ptr [0x14d9]
  F2B8:19EE  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:19F1  a0db14         mov al, byte ptr [0x14db]
  F2B8:19F4  a2301a         mov byte ptr [0x1a30], al
  F2B8:19F7  a0da14         mov al, byte ptr [0x14da]              ; reg_09_value
  F2B8:19FA  eb76           jmp loc_F2B8_1A72
loc_F2B8_19FC:
  F2B8:19FC  a0dc14         mov al, byte ptr [0x14dc]              ; reg_0A_new
  F2B8:19FF  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:1A02  a0dd14         mov al, byte ptr [0x14dd]
  F2B8:1A05  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:1A08  a0df14         mov al, byte ptr [0x14df]
  F2B8:1A0B  a2301a         mov byte ptr [0x1a30], al
  F2B8:1A0E  a0de14         mov al, byte ptr [0x14de]              ; reg_0A_value
  F2B8:1A11  eb5f           jmp loc_F2B8_1A72
loc_F2B8_1A13:
  F2B8:1A13  a0e014         mov al, byte ptr [0x14e0]              ; reg_0B_new
  F2B8:1A16  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:1A19  a0e114         mov al, byte ptr [0x14e1]
  F2B8:1A1C  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:1A1F  a0e314         mov al, byte ptr [0x14e3]
  F2B8:1A22  a2301a         mov byte ptr [0x1a30], al
  F2B8:1A25  a0e214         mov al, byte ptr [0x14e2]              ; reg_0B_value
  F2B8:1A28  eb48           jmp loc_F2B8_1A72
loc_F2B8_1A2A:
  F2B8:1A2A  b86400         mov ax, 0x64
  F2B8:1A2D  50             push ax
  F2B8:1A2E  b86622         mov ax, 0x2266                         ; lv_table
  F2B8:1A31  1e             push ds
  F2B8:1A32  50             push ax
  F2B8:1A33  2bc0           sub ax, ax
  F2B8:1A35  50             push ax
  F2B8:1A36  9a28036ef2     lcall dma_setup
  F2B8:1A3B  b86400         mov ax, 0x64
  F2B8:1A3E  50             push ax
  F2B8:1A3F  2bc0           sub ax, ax
  F2B8:1A41  50             push ax
  F2B8:1A42  9a22046ef2     lcall scsi_data_phase
  F2B8:1A47  9a87046ef2     lcall scsi_run_transfer
  F2B8:1A4C  2bc0           sub ax, ax
  F2B8:1A4E  50             push ax
  F2B8:1A4F  9ad7026ef2     lcall scsi_set_status
  F2B8:1A54  83c40e         add sp, 0xe
  F2B8:1A57  0e             push cs
  F2B8:1A58  e80707         call clear_reg_4B
  F2B8:1A5B  eb49           jmp loc_F2B8_1AA6
loc_F2B8_1A5D:
  F2B8:1A5D  a0dc16         mov al, byte ptr [0x16dc]              ; reg_4B_new
  F2B8:1A60  a22e1a         mov byte ptr [0x1a2e], al              ; c5_answer
  F2B8:1A63  a0dd16         mov al, byte ptr [0x16dd]
  F2B8:1A66  a22f1a         mov byte ptr [0x1a2f], al
  F2B8:1A69  a0df16         mov al, byte ptr [0x16df]
  F2B8:1A6C  a2301a         mov byte ptr [0x1a30], al
  F2B8:1A6F  a0de16         mov al, byte ptr [0x16de]              ; reg_4B_value
loc_F2B8_1A72:
  F2B8:1A72  a2311a         mov byte ptr [0x1a31], al
loc_F2B8_1A75:
  F2B8:1A75  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1A78  2ae4           sub ah, ah
  F2B8:1A7A  50             push ax
  F2B8:1A7B  b82e1a         mov ax, 0x1a2e                         ; c5_answer
  F2B8:1A7E  1e             push ds
  F2B8:1A7F  50             push ax
  F2B8:1A80  2bc0           sub ax, ax
  F2B8:1A82  50             push ax
  F2B8:1A83  9a28036ef2     lcall dma_setup
  F2B8:1A88  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1A8B  2ae4           sub ah, ah
  F2B8:1A8D  50             push ax
  F2B8:1A8E  2bc0           sub ax, ax
  F2B8:1A90  50             push ax
  F2B8:1A91  9a22046ef2     lcall scsi_data_phase
  F2B8:1A96  9a87046ef2     lcall scsi_run_transfer
  F2B8:1A9B  2bc0           sub ax, ax
  F2B8:1A9D  50             push ax
  F2B8:1A9E  9ad7026ef2     lcall scsi_set_status
  F2B8:1AA3  83c40e         add sp, 0xe
loc_F2B8_1AA6:
  F2B8:1AA6  1f             pop ds
  F2B8:1AA7  5d             pop bp
  F2B8:1AA8  cb             retf 

; ---------------- cdb_CA_read_auto   linear F4629
; CA: one register of the automatic functions
; called from F2B8:030D
cdb_CA_read_auto:
  F2B8:1AA9  55             push bp
  F2B8:1AAA  8bec           mov bp, sp
  F2B8:1AAC  1e             push ds
  F2B8:1AAD  b84000         mov ax, 0x40
  F2B8:1AB0  8ed8           mov ds, ax
  F2B8:1AB2  8a5e07         mov bl, byte ptr [bp + 7]
  F2B8:1AB5  2aff           sub bh, bh
  F2B8:1AB7  81eb9000       sub bx, 0x90
  F2B8:1ABB  83fb0b         cmp bx, 0xb
  F2B8:1ABE  7603           jbe loc_F2B8_1AC3
  F2B8:1AC0  e93a01         jmp loc_F2B8_1BFD
loc_F2B8_1AC3:
  F2B8:1AC3  d1e3           shl bx, 1
  F2B8:1AC5  2effa7ca1a     jmp word ptr cs:[bx + 0x1aca]
  ; jump table, 12 entries
  F2B8:1ACA  .dw loc_F2B8_1AE2   ; 0
  F2B8:1ACC  .dw loc_F2B8_1AFA   ; 1
  F2B8:1ACE  .dw loc_F2B8_1B12   ; 2
  F2B8:1AD0  .dw loc_F2B8_1B2A   ; 3
  F2B8:1AD2  .dw loc_F2B8_1B42   ; 4
  F2B8:1AD4  .dw loc_F2B8_1B5A   ; 5
  F2B8:1AD6  .dw loc_F2B8_1B72   ; 6
  F2B8:1AD8  .dw loc_F2B8_1B89   ; 7
  F2B8:1ADA  .dw loc_F2B8_1BA0   ; 8
  F2B8:1ADC  .dw loc_F2B8_1BB7   ; 9
  F2B8:1ADE  .dw loc_F2B8_1BCE   ; 10
  F2B8:1AE0  .dw loc_F2B8_1BE5   ; 11
loc_F2B8_1AE2:
  F2B8:1AE2  a09015         mov al, byte ptr [0x1590]              ; reg_90_new
  F2B8:1AE5  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1AE8  a09115         mov al, byte ptr [0x1591]
  F2B8:1AEB  a2331a         mov byte ptr [0x1a33], al
  F2B8:1AEE  a09315         mov al, byte ptr [0x1593]
  F2B8:1AF1  a2341a         mov byte ptr [0x1a34], al
  F2B8:1AF4  a09215         mov al, byte ptr [0x1592]              ; reg_90_value
  F2B8:1AF7  e90001         jmp loc_F2B8_1BFA
loc_F2B8_1AFA:
  F2B8:1AFA  a09415         mov al, byte ptr [0x1594]              ; reg_91_new
  F2B8:1AFD  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B00  a09515         mov al, byte ptr [0x1595]
  F2B8:1B03  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B06  a09715         mov al, byte ptr [0x1597]
  F2B8:1B09  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B0C  a09615         mov al, byte ptr [0x1596]              ; reg_91_value
  F2B8:1B0F  e9e800         jmp loc_F2B8_1BFA
loc_F2B8_1B12:
  F2B8:1B12  a09815         mov al, byte ptr [0x1598]              ; reg_92_new
  F2B8:1B15  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B18  a09915         mov al, byte ptr [0x1599]
  F2B8:1B1B  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B1E  a09b15         mov al, byte ptr [0x159b]
  F2B8:1B21  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B24  a09a15         mov al, byte ptr [0x159a]              ; reg_92_value
  F2B8:1B27  e9d000         jmp loc_F2B8_1BFA
loc_F2B8_1B2A:
  F2B8:1B2A  a0e415         mov al, byte ptr [0x15e4]              ; reg_93_new
  F2B8:1B2D  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B30  a0e515         mov al, byte ptr [0x15e5]
  F2B8:1B33  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B36  a0e715         mov al, byte ptr [0x15e7]
  F2B8:1B39  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B3C  a0e615         mov al, byte ptr [0x15e6]              ; reg_93_value
  F2B8:1B3F  e9b800         jmp loc_F2B8_1BFA
loc_F2B8_1B42:
  F2B8:1B42  a0fc15         mov al, byte ptr [0x15fc]              ; reg_94_new
  F2B8:1B45  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B48  a0fd15         mov al, byte ptr [0x15fd]
  F2B8:1B4B  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B4E  a0ff15         mov al, byte ptr [0x15ff]
  F2B8:1B51  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B54  a0fe15         mov al, byte ptr [0x15fe]              ; reg_94_value
  F2B8:1B57  e9a000         jmp loc_F2B8_1BFA
loc_F2B8_1B5A:
  F2B8:1B5A  a06416         mov al, byte ptr [0x1664]              ; reg_BD_new
  F2B8:1B5D  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B60  a06516         mov al, byte ptr [0x1665]
  F2B8:1B63  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B66  a06716         mov al, byte ptr [0x1667]
  F2B8:1B69  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B6C  a06616         mov al, byte ptr [0x1666]              ; reg_BD_value
  F2B8:1B6F  e98800         jmp loc_F2B8_1BFA
loc_F2B8_1B72:
  F2B8:1B72  a0b816         mov al, byte ptr [0x16b8]              ; reg_C7_new
  F2B8:1B75  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B78  a0b916         mov al, byte ptr [0x16b9]
  F2B8:1B7B  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B7E  a0bb16         mov al, byte ptr [0x16bb]
  F2B8:1B81  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B84  a0ba16         mov al, byte ptr [0x16ba]              ; reg_C7_value
  F2B8:1B87  eb71           jmp loc_F2B8_1BFA
loc_F2B8_1B89:
  F2B8:1B89  a0bc16         mov al, byte ptr [0x16bc]              ; reg_C8_new
  F2B8:1B8C  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1B8F  a0bd16         mov al, byte ptr [0x16bd]
  F2B8:1B92  a2331a         mov byte ptr [0x1a33], al
  F2B8:1B95  a0bf16         mov al, byte ptr [0x16bf]
  F2B8:1B98  a2341a         mov byte ptr [0x1a34], al
  F2B8:1B9B  a0be16         mov al, byte ptr [0x16be]              ; reg_C8_value
  F2B8:1B9E  eb5a           jmp loc_F2B8_1BFA
loc_F2B8_1BA0:
  F2B8:1BA0  a0c016         mov al, byte ptr [0x16c0]              ; reg_C9_new
  F2B8:1BA3  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1BA6  a0c116         mov al, byte ptr [0x16c1]
  F2B8:1BA9  a2331a         mov byte ptr [0x1a33], al
  F2B8:1BAC  a0c316         mov al, byte ptr [0x16c3]
  F2B8:1BAF  a2341a         mov byte ptr [0x1a34], al
  F2B8:1BB2  a0c216         mov al, byte ptr [0x16c2]              ; reg_C9_value
  F2B8:1BB5  eb43           jmp loc_F2B8_1BFA
loc_F2B8_1BB7:
  F2B8:1BB7  a0c416         mov al, byte ptr [0x16c4]              ; reg_CA_new
  F2B8:1BBA  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1BBD  a0c516         mov al, byte ptr [0x16c5]
  F2B8:1BC0  a2331a         mov byte ptr [0x1a33], al
  F2B8:1BC3  a0c716         mov al, byte ptr [0x16c7]
  F2B8:1BC6  a2341a         mov byte ptr [0x1a34], al
  F2B8:1BC9  a0c616         mov al, byte ptr [0x16c6]              ; reg_CA_value
  F2B8:1BCC  eb2c           jmp loc_F2B8_1BFA
loc_F2B8_1BCE:
  F2B8:1BCE  a0c816         mov al, byte ptr [0x16c8]              ; reg_CB_new
  F2B8:1BD1  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1BD4  a0c916         mov al, byte ptr [0x16c9]
  F2B8:1BD7  a2331a         mov byte ptr [0x1a33], al
  F2B8:1BDA  a0cb16         mov al, byte ptr [0x16cb]
  F2B8:1BDD  a2341a         mov byte ptr [0x1a34], al
  F2B8:1BE0  a0ca16         mov al, byte ptr [0x16ca]              ; reg_CB_value
  F2B8:1BE3  eb15           jmp loc_F2B8_1BFA
loc_F2B8_1BE5:
  F2B8:1BE5  a0cc16         mov al, byte ptr [0x16cc]              ; reg_CC_new
  F2B8:1BE8  a2321a         mov byte ptr [0x1a32], al              ; ca_answer
  F2B8:1BEB  a0cd16         mov al, byte ptr [0x16cd]
  F2B8:1BEE  a2331a         mov byte ptr [0x1a33], al
  F2B8:1BF1  a0cf16         mov al, byte ptr [0x16cf]
  F2B8:1BF4  a2341a         mov byte ptr [0x1a34], al
  F2B8:1BF7  a0ce16         mov al, byte ptr [0x16ce]              ; reg_CC_value
loc_F2B8_1BFA:
  F2B8:1BFA  a2351a         mov byte ptr [0x1a35], al
loc_F2B8_1BFD:
  F2B8:1BFD  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1C00  2ae4           sub ah, ah
  F2B8:1C02  50             push ax
  F2B8:1C03  b8321a         mov ax, 0x1a32                         ; ca_answer
  F2B8:1C06  1e             push ds
  F2B8:1C07  50             push ax
  F2B8:1C08  2bc0           sub ax, ax
  F2B8:1C0A  50             push ax
  F2B8:1C0B  9a28036ef2     lcall dma_setup
  F2B8:1C10  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1C13  2ae4           sub ah, ah
  F2B8:1C15  50             push ax
  F2B8:1C16  2bc0           sub ax, ax
  F2B8:1C18  50             push ax
  F2B8:1C19  9a22046ef2     lcall scsi_data_phase
  F2B8:1C1E  9a87046ef2     lcall scsi_run_transfer
  F2B8:1C23  2bc0           sub ax, ax
  F2B8:1C25  50             push ax
  F2B8:1C26  9ad7026ef2     lcall scsi_set_status
  F2B8:1C2B  83c40e         add sp, 0xe
  F2B8:1C2E  1f             pop ds
  F2B8:1C2F  5d             pop bp
  F2B8:1C30  cb             retf 

; ---------------- cdb_CC_read_system   linear F47B1
; CC: 02 = exposure meter on or off, 80 = size of the register table
; called from F2B8:0325
cdb_CC_read_system:
  F2B8:1C31  55             push bp
  F2B8:1C32  8bec           mov bp, sp
  F2B8:1C34  4c             dec sp
  F2B8:1C35  4c             dec sp
  F2B8:1C36  1e             push ds
  F2B8:1C37  b84000         mov ax, 0x40
  F2B8:1C3A  8ed8           mov ds, ax
  F2B8:1C3C  8a4607         mov al, byte ptr [bp + 7]
  F2B8:1C3F  2ae4           sub ah, ah
  F2B8:1C41  3c02           cmp al, 2
  F2B8:1C43  7406           je loc_F2B8_1C4B
  F2B8:1C45  3c80           cmp al, 0x80
  F2B8:1C47  741f           je loc_F2B8_1C68
  F2B8:1C49  eb38           jmp loc_F2B8_1C83
loc_F2B8_1C4B:
  F2B8:1C4B  c606361a00     mov byte ptr [0x1a36], 0               ; cc_answer
  F2B8:1C50  c606371a02     mov byte ptr [0x1a37], 2
  F2B8:1C55  9aa600d0f7     lcall get_meter_choice
  F2B8:1C5A  8ac4           mov al, ah
  F2B8:1C5C  2ae4           sub ah, ah
  F2B8:1C5E  a2381a         mov byte ptr [0x1a38], al
  F2B8:1C61  9aa600d0f7     lcall get_meter_choice
  F2B8:1C66  eb18           jmp loc_F2B8_1C80
loc_F2B8_1C68:
  F2B8:1C68  c746fe8e00     mov word ptr [bp - 2], 0x8e
  F2B8:1C6D  c606361a02     mov byte ptr [0x1a36], 2               ; cc_answer
  F2B8:1C72  c606371a38     mov byte ptr [0x1a37], 0x38
  F2B8:1C77  8a46ff         mov al, byte ptr [bp - 1]
  F2B8:1C7A  a2381a         mov byte ptr [0x1a38], al
  F2B8:1C7D  8a46fe         mov al, byte ptr [bp - 2]
loc_F2B8_1C80:
  F2B8:1C80  a2391a         mov byte ptr [0x1a39], al
loc_F2B8_1C83:
  F2B8:1C83  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1C86  2ae4           sub ah, ah
  F2B8:1C88  50             push ax
  F2B8:1C89  b8361a         mov ax, 0x1a36                         ; cc_answer
  F2B8:1C8C  1e             push ds
  F2B8:1C8D  50             push ax
  F2B8:1C8E  2bc0           sub ax, ax
  F2B8:1C90  50             push ax
  F2B8:1C91  9a28036ef2     lcall dma_setup
  F2B8:1C96  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1C99  2ae4           sub ah, ah
  F2B8:1C9B  50             push ax
  F2B8:1C9C  2bc0           sub ax, ax
  F2B8:1C9E  50             push ax
  F2B8:1C9F  9a22046ef2     lcall scsi_data_phase
  F2B8:1CA4  9a87046ef2     lcall scsi_run_transfer
  F2B8:1CA9  2bc0           sub ax, ax
  F2B8:1CAB  50             push ax
  F2B8:1CAC  9ad7026ef2     lcall scsi_set_status
  F2B8:1CB1  83c40e         add sp, 0xe
  F2B8:1CB4  1f             pop ds
  F2B8:1CB5  8be5           mov sp, bp
  F2B8:1CB7  5d             pop bp
  F2B8:1CB8  cb             retf 

; ---------------- cdb_CE_read_options   linear F4839
; CE: registers F0, F1, F2, F3, F4, C2 to C5 and D3
; called from F2B8:033D
cdb_CE_read_options:
  F2B8:1CB9  55             push bp
  F2B8:1CBA  8bec           mov bp, sp
  F2B8:1CBC  1e             push ds
  F2B8:1CBD  b84000         mov ax, 0x40
  F2B8:1CC0  8ed8           mov ds, ax
  F2B8:1CC2  8a5e07         mov bl, byte ptr [bp + 7]
  F2B8:1CC5  2aff           sub bh, bh
  F2B8:1CC7  83fb0b         cmp bx, 0xb
  F2B8:1CCA  7603           jbe loc_F2B8_1CCF
  F2B8:1CCC  e90a01         jmp loc_F2B8_1DD9
loc_F2B8_1CCF:
  F2B8:1CCF  d1e3           shl bx, 1
  F2B8:1CD1  2effa7d61c     jmp word ptr cs:[bx + 0x1cd6]
  ; jump table, 12 entries
  F2B8:1CD6  .dw loc_F2B8_1CEE   ; 0
  F2B8:1CD8  .dw loc_F2B8_1D06   ; 1
  F2B8:1CDA  .dw loc_F2B8_1D1E   ; 2
  F2B8:1CDC  .dw loc_F2B8_1D36   ; 3
  F2B8:1CDE  .dw loc_F2B8_1D4E   ; 4
  F2B8:1CE0  .dw loc_F2B8_1D65   ; 5
  F2B8:1CE2  .dw loc_F2B8_1DD9   ; 6
  F2B8:1CE4  .dw loc_F2B8_1DD9   ; 7
  F2B8:1CE6  .dw loc_F2B8_1D7C   ; 8
  F2B8:1CE8  .dw loc_F2B8_1D93   ; 9
  F2B8:1CEA  .dw loc_F2B8_1DAA   ; 10
  F2B8:1CEC  .dw loc_F2B8_1DC1   ; 11
loc_F2B8_1CEE:
  F2B8:1CEE  a00c16         mov al, byte ptr [0x160c]              ; reg_F0_new
  F2B8:1CF1  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1CF4  a00d16         mov al, byte ptr [0x160d]
  F2B8:1CF7  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1CFA  a00f16         mov al, byte ptr [0x160f]
  F2B8:1CFD  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D00  a00e16         mov al, byte ptr [0x160e]              ; reg_F0_value
  F2B8:1D03  e9d000         jmp loc_F2B8_1DD6
loc_F2B8_1D06:
  F2B8:1D06  a01016         mov al, byte ptr [0x1610]              ; reg_F1_new
  F2B8:1D09  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D0C  a01116         mov al, byte ptr [0x1611]
  F2B8:1D0F  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D12  a01316         mov al, byte ptr [0x1613]
  F2B8:1D15  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D18  a01216         mov al, byte ptr [0x1612]              ; reg_F1_value
  F2B8:1D1B  e9b800         jmp loc_F2B8_1DD6
loc_F2B8_1D1E:
  F2B8:1D1E  a01416         mov al, byte ptr [0x1614]              ; reg_C2_new
  F2B8:1D21  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D24  a01516         mov al, byte ptr [0x1615]
  F2B8:1D27  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D2A  a01716         mov al, byte ptr [0x1617]
  F2B8:1D2D  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D30  a01616         mov al, byte ptr [0x1616]              ; reg_C2_value
  F2B8:1D33  e9a000         jmp loc_F2B8_1DD6
loc_F2B8_1D36:
  F2B8:1D36  a01816         mov al, byte ptr [0x1618]              ; reg_C3_new
  F2B8:1D39  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D3C  a01916         mov al, byte ptr [0x1619]
  F2B8:1D3F  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D42  a01b16         mov al, byte ptr [0x161b]
  F2B8:1D45  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D48  a01a16         mov al, byte ptr [0x161a]              ; reg_C3_value
  F2B8:1D4B  e98800         jmp loc_F2B8_1DD6
loc_F2B8_1D4E:
  F2B8:1D4E  a01c16         mov al, byte ptr [0x161c]              ; reg_C4_new
  F2B8:1D51  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D54  a01d16         mov al, byte ptr [0x161d]
  F2B8:1D57  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D5A  a01f16         mov al, byte ptr [0x161f]
  F2B8:1D5D  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D60  a01e16         mov al, byte ptr [0x161e]              ; reg_C4_value
  F2B8:1D63  eb71           jmp loc_F2B8_1DD6
loc_F2B8_1D65:
  F2B8:1D65  a02016         mov al, byte ptr [0x1620]              ; reg_C5_new
  F2B8:1D68  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D6B  a02116         mov al, byte ptr [0x1621]
  F2B8:1D6E  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D71  a02316         mov al, byte ptr [0x1623]
  F2B8:1D74  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D77  a02216         mov al, byte ptr [0x1622]              ; reg_C5_value
  F2B8:1D7A  eb5a           jmp loc_F2B8_1DD6
loc_F2B8_1D7C:
  F2B8:1D7C  a02816         mov al, byte ptr [0x1628]              ; reg_F3_new
  F2B8:1D7F  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D82  a02916         mov al, byte ptr [0x1629]
  F2B8:1D85  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D88  a02b16         mov al, byte ptr [0x162b]
  F2B8:1D8B  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1D8E  a02a16         mov al, byte ptr [0x162a]              ; reg_F3_value
  F2B8:1D91  eb43           jmp loc_F2B8_1DD6
loc_F2B8_1D93:
  F2B8:1D93  a02c16         mov al, byte ptr [0x162c]              ; reg_F2_new
  F2B8:1D96  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1D99  a02d16         mov al, byte ptr [0x162d]
  F2B8:1D9C  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1D9F  a02f16         mov al, byte ptr [0x162f]
  F2B8:1DA2  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1DA5  a02e16         mov al, byte ptr [0x162e]              ; reg_F2_value
  F2B8:1DA8  eb2c           jmp loc_F2B8_1DD6
loc_F2B8_1DAA:
  F2B8:1DAA  a03016         mov al, byte ptr [0x1630]              ; reg_F4_new
  F2B8:1DAD  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1DB0  a03116         mov al, byte ptr [0x1631]
  F2B8:1DB3  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1DB6  a03316         mov al, byte ptr [0x1633]
  F2B8:1DB9  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1DBC  a03216         mov al, byte ptr [0x1632]              ; reg_F4_value
  F2B8:1DBF  eb15           jmp loc_F2B8_1DD6
loc_F2B8_1DC1:
  F2B8:1DC1  a03416         mov al, byte ptr [0x1634]              ; reg_D3_new
  F2B8:1DC4  a23a1a         mov byte ptr [0x1a3a], al              ; ce_answer
  F2B8:1DC7  a03516         mov al, byte ptr [0x1635]
  F2B8:1DCA  a23b1a         mov byte ptr [0x1a3b], al
  F2B8:1DCD  a03716         mov al, byte ptr [0x1637]
  F2B8:1DD0  a23c1a         mov byte ptr [0x1a3c], al
  F2B8:1DD3  a03616         mov al, byte ptr [0x1636]              ; reg_D3_value
loc_F2B8_1DD6:
  F2B8:1DD6  a23d1a         mov byte ptr [0x1a3d], al
loc_F2B8_1DD9:
  F2B8:1DD9  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1DDC  2ae4           sub ah, ah
  F2B8:1DDE  50             push ax
  F2B8:1DDF  b83a1a         mov ax, 0x1a3a                         ; ce_answer
  F2B8:1DE2  1e             push ds
  F2B8:1DE3  50             push ax
  F2B8:1DE4  2bc0           sub ax, ax
  F2B8:1DE6  50             push ax
  F2B8:1DE7  9a28036ef2     lcall dma_setup
  F2B8:1DEC  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1DEF  2ae4           sub ah, ah
  F2B8:1DF1  50             push ax
  F2B8:1DF2  2bc0           sub ax, ax
  F2B8:1DF4  50             push ax
  F2B8:1DF5  9a22046ef2     lcall scsi_data_phase
  F2B8:1DFA  9a87046ef2     lcall scsi_run_transfer
  F2B8:1DFF  2bc0           sub ax, ax
  F2B8:1E01  50             push ax
  F2B8:1E02  9ad7026ef2     lcall scsi_set_status
  F2B8:1E07  83c40e         add sp, 0xe
  F2B8:1E0A  1f             pop ds
  F2B8:1E0B  5d             pop bp
  F2B8:1E0C  cb             retf 

; ---------------- cdb_DE_read_version   linear F498D
; DE: 24 bytes of the version table
; called from F2B8:0413
cdb_DE_read_version:
  F2B8:1E0D  55             push bp
  F2B8:1E0E  8bec           mov bp, sp
  F2B8:1E10  1e             push ds
  F2B8:1E11  b84000         mov ax, 0x40
  F2B8:1E14  8ed8           mov ds, ax
  F2B8:1E16  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1E19  2ae4           sub ah, ah
  F2B8:1E1B  50             push ax
  F2B8:1E1C  8a4607         mov al, byte ptr [bp + 7]
  F2B8:1E1F  2ae4           sub ah, ah
  F2B8:1E21  b91800         mov cx, 0x18
  F2B8:1E24  f7e1           mul cx
  F2B8:1E26  053a13         add ax, 0x133a
  F2B8:1E29  1e             push ds
  F2B8:1E2A  50             push ax
  F2B8:1E2B  2bc0           sub ax, ax
  F2B8:1E2D  50             push ax
  F2B8:1E2E  9a28036ef2     lcall dma_setup
  F2B8:1E33  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1E36  2ae4           sub ah, ah
  F2B8:1E38  50             push ax
  F2B8:1E39  2bc0           sub ax, ax
  F2B8:1E3B  50             push ax
  F2B8:1E3C  9a22046ef2     lcall scsi_data_phase
  F2B8:1E41  9a87046ef2     lcall scsi_run_transfer
  F2B8:1E46  2bc0           sub ax, ax
  F2B8:1E48  50             push ax
  F2B8:1E49  9ad7026ef2     lcall scsi_set_status
  F2B8:1E4E  83c40e         add sp, 0xe
  F2B8:1E51  1f             pop ds
  F2B8:1E52  5d             pop bp
  F2B8:1E53  cb             retf 

; ---------------- cdb_D4_read_lv_table_head   linear F49D4
; D4: 10 bytes at the start of LV table (byte 1): full, size, step
; called from F2B8:042B
cdb_D4_read_lv_table_head:
  F2B8:1E54  55             push bp
  F2B8:1E55  8bec           mov bp, sp
  F2B8:1E57  1e             push ds
  F2B8:1E58  b84000         mov ax, 0x40
  F2B8:1E5B  8ed8           mov ds, ax
  F2B8:1E5D  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1E60  2ae4           sub ah, ah
  F2B8:1E62  50             push ax
  F2B8:1E63  8a4607         mov al, byte ptr [bp + 7]
  F2B8:1E66  2ae4           sub ah, ah
  F2B8:1E68  b90a02         mov cx, 0x20a
  F2B8:1E6B  f7e1           mul cx
  F2B8:1E6D  053e1a         add ax, 0x1a3e
  F2B8:1E70  1e             push ds
  F2B8:1E71  50             push ax
  F2B8:1E72  2bc0           sub ax, ax
  F2B8:1E74  50             push ax
  F2B8:1E75  9a28036ef2     lcall dma_setup
  F2B8:1E7A  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1E7D  2ae4           sub ah, ah
  F2B8:1E7F  50             push ax
  F2B8:1E80  2bc0           sub ax, ax
  F2B8:1E82  50             push ax
  F2B8:1E83  9a22046ef2     lcall scsi_data_phase
  F2B8:1E88  9a87046ef2     lcall scsi_run_transfer
  F2B8:1E8D  2bc0           sub ax, ax
  F2B8:1E8F  50             push ax
  F2B8:1E90  9ad7026ef2     lcall scsi_set_status
  F2B8:1E95  83c40e         add sp, 0xe
  F2B8:1E98  1f             pop ds
  F2B8:1E99  5d             pop bp
  F2B8:1E9A  cb             retf 

; ---------------- cdb_D5_read_lv_table   linear F4A1B
; D5: values of LV table (byte 1), 2 bytes each, count in byte 4. 0 = 256
; called from F2B8:0443
cdb_D5_read_lv_table:
  F2B8:1E9B  55             push bp
  F2B8:1E9C  8bec           mov bp, sp
  F2B8:1E9E  4c             dec sp
  F2B8:1E9F  4c             dec sp
  F2B8:1EA0  1e             push ds
  F2B8:1EA1  b84000         mov ax, 0x40
  F2B8:1EA4  8ed8           mov ds, ax
  F2B8:1EA6  807e0a00       cmp byte ptr [bp + 0xa], 0
  F2B8:1EAA  7507           jne loc_F2B8_1EB3
  F2B8:1EAC  c746fe0001     mov word ptr [bp - 2], 0x100
  F2B8:1EB1  eb08           jmp loc_F2B8_1EBB
loc_F2B8_1EB3:
  F2B8:1EB3  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:1EB6  2ae4           sub ah, ah
  F2B8:1EB8  8946fe         mov word ptr [bp - 2], ax
loc_F2B8_1EBB:
  F2B8:1EBB  d166fe         shl word ptr [bp - 2], 1
  F2B8:1EBE  ff76fe         push word ptr [bp - 2]
  F2B8:1EC1  8a4607         mov al, byte ptr [bp + 7]
  F2B8:1EC4  2ae4           sub ah, ah
  F2B8:1EC6  b90a02         mov cx, 0x20a
  F2B8:1EC9  f7e1           mul cx
  F2B8:1ECB  05481a         add ax, 0x1a48
  F2B8:1ECE  1e             push ds
  F2B8:1ECF  50             push ax
  F2B8:1ED0  2bc0           sub ax, ax
  F2B8:1ED2  50             push ax
  F2B8:1ED3  9a28036ef2     lcall dma_setup
  F2B8:1ED8  ff76fe         push word ptr [bp - 2]
  F2B8:1EDB  2bc0           sub ax, ax
  F2B8:1EDD  50             push ax
  F2B8:1EDE  9a22046ef2     lcall scsi_data_phase
  F2B8:1EE3  9a87046ef2     lcall scsi_run_transfer
  F2B8:1EE8  2bc0           sub ax, ax
  F2B8:1EEA  50             push ax
  F2B8:1EEB  9ad7026ef2     lcall scsi_set_status
  F2B8:1EF0  83c40e         add sp, 0xe
  F2B8:1EF3  1f             pop ds
  F2B8:1EF4  8be5           mov sp, bp
  F2B8:1EF6  5d             pop bp
  F2B8:1EF7  cb             retf 

; ---------------- set_reg_00_EvacMode   linear F4A78
; register 00
; called from F000:0CD4
set_reg_00_EvacMode:
  F2B8:1EF8  55             push bp
  F2B8:1EF9  8bec           mov bp, sp
  F2B8:1EFB  1e             push ds
  F2B8:1EFC  b84000         mov ax, 0x40
  F2B8:1EFF  8ed8           mov ds, ax
  F2B8:1F01  c606b41401     mov byte ptr [0x14b4], 1               ; reg_00_new
  F2B8:1F06  c606b51400     mov byte ptr [0x14b5], 0
  F2B8:1F0B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1F0E  a3b614         mov word ptr [0x14b6], ax              ; reg_00_value
  F2B8:1F11  b80100         mov ax, 1
  F2B8:1F14  1f             pop ds
  F2B8:1F15  5d             pop bp
  F2B8:1F16  cb             retf 

; ---------------- set_reg_01_EvacSeq   linear F4A97
; register 01, marked new only if the value changes
; called from F000:0ADE
set_reg_01_EvacSeq:
  F2B8:1F17  55             push bp
  F2B8:1F18  8bec           mov bp, sp
  F2B8:1F1A  1e             push ds
  F2B8:1F1B  b84000         mov ax, 0x40
  F2B8:1F1E  8ed8           mov ds, ax
  F2B8:1F20  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1F23  3b06ba14       cmp ax, word ptr [0x14ba]              ; reg_01_value
  F2B8:1F27  7414           je loc_F2B8_1F3D
  F2B8:1F29  c606b81401     mov byte ptr [0x14b8], 1               ; reg_01_new
  F2B8:1F2E  c606b91401     mov byte ptr [0x14b9], 1
  F2B8:1F33  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1F36  a3ba14         mov word ptr [0x14ba], ax              ; reg_01_value
  F2B8:1F39  b80100         mov ax, 1
  F2B8:1F3C  a92bc0         test ax, 0xc02b                        ; loc_F2B8_1F3D is inside: sub ax, ax
  F2B8:1F3F  1f             pop ds
  F2B8:1F40  5d             pop bp
  F2B8:1F41  cb             retf 

; ---------------- set_reg_02_EvacErr   linear F4AC2
; register 02
; called from F000:0B46
set_reg_02_EvacErr:
  F2B8:1F42  55             push bp
  F2B8:1F43  8bec           mov bp, sp
  F2B8:1F45  1e             push ds
  F2B8:1F46  b84000         mov ax, 0x40
  F2B8:1F49  8ed8           mov ds, ax
  F2B8:1F4B  c606bc1401     mov byte ptr [0x14bc], 1               ; reg_02_new
  F2B8:1F50  c606bd1402     mov byte ptr [0x14bd], 2
  F2B8:1F55  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1F58  a3be14         mov word ptr [0x14be], ax              ; reg_02_value
  F2B8:1F5B  b80100         mov ax, 1
  F2B8:1F5E  1f             pop ds
  F2B8:1F5F  5d             pop bp
  F2B8:1F60  cb             retf 

; ---------------- set_reg_03_EvacAtt   linear F4AE1
; register 03
; called from F000:0B68
set_reg_03_EvacAtt:
  F2B8:1F61  55             push bp
  F2B8:1F62  8bec           mov bp, sp
  F2B8:1F64  1e             push ds
  F2B8:1F65  b84000         mov ax, 0x40
  F2B8:1F68  8ed8           mov ds, ax
  F2B8:1F6A  c606c01401     mov byte ptr [0x14c0], 1               ; reg_03_new
  F2B8:1F6F  c606c11403     mov byte ptr [0x14c1], 3
  F2B8:1F74  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1F77  a3c214         mov word ptr [0x14c2], ax              ; reg_03_value
  F2B8:1F7A  b80100         mov ax, 1
  F2B8:1F7D  1f             pop ds
  F2B8:1F7E  5d             pop bp
  F2B8:1F7F  cb             retf 

; ---------------- set_reg_FB_EvacSwitch_ON   linear F4B00
; register FB
; called from F000:0C1B
set_reg_FB_EvacSwitch_ON:
  F2B8:1F80  55             push bp
  F2B8:1F81  8bec           mov bp, sp
  F2B8:1F83  1e             push ds
  F2B8:1F84  b84000         mov ax, 0x40
  F2B8:1F87  8ed8           mov ds, ax
  F2B8:1F89  c606b01601     mov byte ptr [0x16b0], 1               ; reg_FB_new
  F2B8:1F8E  c606b116fb     mov byte ptr [0x16b1], 0xfb
  F2B8:1F93  c706b2160000   mov word ptr [0x16b2], 0               ; reg_FB_value
  F2B8:1F99  b80100         mov ax, 1
  F2B8:1F9C  1f             pop ds
  F2B8:1F9D  5d             pop bp
  F2B8:1F9E  cb             retf 

; ---------------- set_reg_04_PressureAdjMode   linear F4B1F
; register 04
; called from F000:1625
set_reg_04_PressureAdjMode:
  F2B8:1F9F  55             push bp
  F2B8:1FA0  8bec           mov bp, sp
  F2B8:1FA2  1e             push ds
  F2B8:1FA3  b84000         mov ax, 0x40
  F2B8:1FA6  8ed8           mov ds, ax
  F2B8:1FA8  c606c41401     mov byte ptr [0x14c4], 1               ; reg_04_new
  F2B8:1FAD  c606c51404     mov byte ptr [0x14c5], 4
  F2B8:1FB2  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1FB5  a3c614         mov word ptr [0x14c6], ax              ; reg_04_value
  F2B8:1FB8  b80100         mov ax, 1
  F2B8:1FBB  1f             pop ds
  F2B8:1FBC  5d             pop bp
  F2B8:1FBD  cb             retf 

; ---------------- set_reg_05_Orifice   linear F4B3E
; register 05
; called from F000:165A
set_reg_05_Orifice:
  F2B8:1FBE  55             push bp
  F2B8:1FBF  8bec           mov bp, sp
  F2B8:1FC1  1e             push ds
  F2B8:1FC2  b84000         mov ax, 0x40
  F2B8:1FC5  8ed8           mov ds, ax
  F2B8:1FC7  c606c81401     mov byte ptr [0x14c8], 1               ; reg_05_new
  F2B8:1FCC  c606c91405     mov byte ptr [0x14c9], 5
  F2B8:1FD1  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1FD4  a3ca14         mov word ptr [0x14ca], ax              ; reg_05_value
  F2B8:1FD7  b80100         mov ax, 1
  F2B8:1FDA  1f             pop ds
  F2B8:1FDB  5d             pop bp
  F2B8:1FDC  cb             retf 

; ---------------- set_reg_06_ArrivalPressure   linear F4B5D
; register 06
; called from F000:16EE
set_reg_06_ArrivalPressure:
  F2B8:1FDD  55             push bp
  F2B8:1FDE  8bec           mov bp, sp
  F2B8:1FE0  1e             push ds
  F2B8:1FE1  b84000         mov ax, 0x40
  F2B8:1FE4  8ed8           mov ds, ax
  F2B8:1FE6  c606cc1401     mov byte ptr [0x14cc], 1               ; reg_06_new
  F2B8:1FEB  c606cd1406     mov byte ptr [0x14cd], 6
  F2B8:1FF0  8b4606         mov ax, word ptr [bp + 6]
  F2B8:1FF3  a3ce14         mov word ptr [0x14ce], ax              ; reg_06_value
  F2B8:1FF6  b80100         mov ax, 1
  F2B8:1FF9  1f             pop ds
  F2B8:1FFA  5d             pop bp
  F2B8:1FFB  cb             retf 

; ---------------- set_reg_07_ManualPressure   linear F4B7C
; register 07
; called from F000:169B
set_reg_07_ManualPressure:
  F2B8:1FFC  55             push bp
  F2B8:1FFD  8bec           mov bp, sp
  F2B8:1FFF  1e             push ds
  F2B8:2000  b84000         mov ax, 0x40
  F2B8:2003  8ed8           mov ds, ax
  F2B8:2005  c606d01401     mov byte ptr [0x14d0], 1               ; reg_07_new
  F2B8:200A  c606d11407     mov byte ptr [0x14d1], 7
  F2B8:200F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2012  a3d214         mov word ptr [0x14d2], ax              ; reg_07_value
  F2B8:2015  b80100         mov ax, 1
  F2B8:2018  1f             pop ds
  F2B8:2019  5d             pop bp
  F2B8:201A  cb             retf 

; ---------------- set_shown_pressure   linear F4B9B
; Keeps the last pressure for the photo text
; called from F000:0B06, F000:0CDC
set_shown_pressure:
  F2B8:201B  55             push bp
  F2B8:201C  8bec           mov bp, sp
  F2B8:201E  1e             push ds
  F2B8:201F  b84000         mov ax, 0x40
  F2B8:2022  8ed8           mov ds, ax
  F2B8:2024  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2027  a3d214         mov word ptr [0x14d2], ax              ; reg_07_value
  F2B8:202A  1f             pop ds
  F2B8:202B  5d             pop bp
  F2B8:202C  cb             retf 

; ---------------- get_shown_pressure   linear F4BAD
; The last pressure
; called from F000:1607
get_shown_pressure:
  F2B8:202D  55             push bp
  F2B8:202E  8bec           mov bp, sp
  F2B8:2030  1e             push ds
  F2B8:2031  b84000         mov ax, 0x40
  F2B8:2034  8ed8           mov ds, ax
  F2B8:2036  a1d214         mov ax, word ptr [0x14d2]              ; reg_07_value
  F2B8:2039  1f             pop ds
  F2B8:203A  5d             pop bp
  F2B8:203B  cb             retf 

; ---------------- set_reg_08_ValveLockStatus   linear F4BBC
; register 08
; called from F000:1711
set_reg_08_ValveLockStatus:
  F2B8:203C  55             push bp
  F2B8:203D  8bec           mov bp, sp
  F2B8:203F  1e             push ds
  F2B8:2040  b84000         mov ax, 0x40
  F2B8:2043  8ed8           mov ds, ax
  F2B8:2045  c606d41401     mov byte ptr [0x14d4], 1               ; reg_08_new
  F2B8:204A  c606d51408     mov byte ptr [0x14d5], 8
  F2B8:204F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2052  a3d614         mov word ptr [0x14d6], ax              ; reg_08_value
  F2B8:2055  b80100         mov ax, 1
  F2B8:2058  1f             pop ds
  F2B8:2059  5d             pop bp
  F2B8:205A  cb             retf 

; ---------------- set_reg_09_ValvePosition   linear F4BDB
; register 09
; called from F000:167C
set_reg_09_ValvePosition:
  F2B8:205B  55             push bp
  F2B8:205C  8bec           mov bp, sp
  F2B8:205E  1e             push ds
  F2B8:205F  b84000         mov ax, 0x40
  F2B8:2062  8ed8           mov ds, ax
  F2B8:2064  c606d81401     mov byte ptr [0x14d8], 1               ; reg_09_new
  F2B8:2069  c606d91409     mov byte ptr [0x14d9], 9
  F2B8:206E  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2071  a3da14         mov word ptr [0x14da], ax              ; reg_09_value
  F2B8:2074  b80100         mov ax, 1
  F2B8:2077  1f             pop ds
  F2B8:2078  5d             pop bp
  F2B8:2079  cb             retf 

; ---------------- set_reg_0A_SearchStatus   linear F4BFA
; register 0A
; called from F000:1831
set_reg_0A_SearchStatus:
  F2B8:207A  55             push bp
  F2B8:207B  8bec           mov bp, sp
  F2B8:207D  1e             push ds
  F2B8:207E  b84000         mov ax, 0x40
  F2B8:2081  8ed8           mov ds, ax
  F2B8:2083  c606dc1401     mov byte ptr [0x14dc], 1               ; reg_0A_new
  F2B8:2088  c606dd140a     mov byte ptr [0x14dd], 0xa
  F2B8:208D  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2090  a3de14         mov word ptr [0x14de], ax              ; reg_0A_value
  F2B8:2093  b80100         mov ax, 1
  F2B8:2096  1f             pop ds
  F2B8:2097  5d             pop bp
  F2B8:2098  cb             retf 

; ---------------- set_reg_0B_AutoPressure   linear F4C19
; register 0B
; called from F000:16CF
set_reg_0B_AutoPressure:
  F2B8:2099  55             push bp
  F2B8:209A  8bec           mov bp, sp
  F2B8:209C  1e             push ds
  F2B8:209D  b84000         mov ax, 0x40
  F2B8:20A0  8ed8           mov ds, ax
  F2B8:20A2  c606e01401     mov byte ptr [0x14e0], 1               ; reg_0B_new
  F2B8:20A7  c606e1140b     mov byte ptr [0x14e1], 0xb
  F2B8:20AC  8b4606         mov ax, word ptr [bp + 6]
  F2B8:20AF  a3e214         mov word ptr [0x14e2], ax              ; reg_0B_value
  F2B8:20B2  b80100         mov ax, 1
  F2B8:20B5  1f             pop ds
  F2B8:20B6  5d             pop bp
  F2B8:20B7  cb             retf 

; ---------------- get_reg_0B_unused   linear F4C38
; Never called
; called from nowhere directly
get_reg_0B_unused:
  F2B8:20B8  55             push bp
  F2B8:20B9  8bec           mov bp, sp
  F2B8:20BB  1e             push ds
  F2B8:20BC  b84000         mov ax, 0x40
  F2B8:20BF  8ed8           mov ds, ax
  F2B8:20C1  a1e214         mov ax, word ptr [0x14e2]              ; reg_0B_value
  F2B8:20C4  1f             pop ds
  F2B8:20C5  5d             pop bp
  F2B8:20C6  cb             retf 

; ---------------- set_reg_0C_SearchError   linear F4C47
; register 0C
; called from F000:1729
set_reg_0C_SearchError:
  F2B8:20C7  55             push bp
  F2B8:20C8  8bec           mov bp, sp
  F2B8:20CA  1e             push ds
  F2B8:20CB  b84000         mov ax, 0x40
  F2B8:20CE  8ed8           mov ds, ax
  F2B8:20D0  c606e41401     mov byte ptr [0x14e4], 1               ; reg_0C_new
  F2B8:20D5  c606e5140c     mov byte ptr [0x14e5], 0xc
  F2B8:20DA  c706e6140000   mov word ptr [0x14e6], 0               ; reg_0C_value
  F2B8:20E0  b80100         mov ax, 1
  F2B8:20E3  1f             pop ds
  F2B8:20E4  5d             pop bp
  F2B8:20E5  cb             retf 

; ---------------- set_reg_48_ValveErr   linear F4C66
; register 48
; called from F000:1746
set_reg_48_ValveErr:
  F2B8:20E6  55             push bp
  F2B8:20E7  8bec           mov bp, sp
  F2B8:20E9  1e             push ds
  F2B8:20EA  b84000         mov ax, 0x40
  F2B8:20ED  8ed8           mov ds, ax
  F2B8:20EF  c606d01601     mov byte ptr [0x16d0], 1               ; reg_48_new
  F2B8:20F4  c606d11648     mov byte ptr [0x16d1], 0x48
  F2B8:20F9  8b4606         mov ax, word ptr [bp + 6]
  F2B8:20FC  a3d216         mov word ptr [0x16d2], ax              ; reg_48_value
  F2B8:20FF  b80100         mov ax, 1
  F2B8:2102  1f             pop ds
  F2B8:2103  5d             pop bp
  F2B8:2104  cb             retf 

; ---------------- set_reg_49_LvValveAdjMode   linear F4C85
; register 49
; called from F000:177D
set_reg_49_LvValveAdjMode:
  F2B8:2105  55             push bp
  F2B8:2106  8bec           mov bp, sp
  F2B8:2108  1e             push ds
  F2B8:2109  b84000         mov ax, 0x40
  F2B8:210C  8ed8           mov ds, ax
  F2B8:210E  c606d41601     mov byte ptr [0x16d4], 1               ; reg_49_new
  F2B8:2113  c606d51649     mov byte ptr [0x16d5], 0x49
  F2B8:2118  8b4606         mov ax, word ptr [bp + 6]
  F2B8:211B  a3d616         mov word ptr [0x16d6], ax              ; reg_49_value
  F2B8:211E  b80100         mov ax, 1
  F2B8:2121  1f             pop ds
  F2B8:2122  5d             pop bp
  F2B8:2123  cb             retf 

; ---------------- set_reg_4A_LvMonMode   linear F4CA4
; register 4A
; called from F000:17B4
set_reg_4A_LvMonMode:
  F2B8:2124  55             push bp
  F2B8:2125  8bec           mov bp, sp
  F2B8:2127  1e             push ds
  F2B8:2128  b84000         mov ax, 0x40
  F2B8:212B  8ed8           mov ds, ax
  F2B8:212D  c606d81601     mov byte ptr [0x16d8], 1               ; reg_4A_new
  F2B8:2132  c606d9164a     mov byte ptr [0x16d9], 0x4a
  F2B8:2137  8b4606         mov ax, word ptr [bp + 6]
  F2B8:213A  a3da16         mov word ptr [0x16da], ax              ; reg_4A_value
  F2B8:213D  b80100         mov ax, 1
  F2B8:2140  1f             pop ds
  F2B8:2141  5d             pop bp
  F2B8:2142  cb             retf 

; ---------------- set_reg_4B_LvTableEnd   linear F4CC3
; register 4B, from message 71CF
; called from F000:17FE
set_reg_4B_LvTableEnd:
  F2B8:2143  55             push bp
  F2B8:2144  8bec           mov bp, sp
  F2B8:2146  1e             push ds
  F2B8:2147  b84000         mov ax, 0x40
  F2B8:214A  8ed8           mov ds, ax
  F2B8:214C  c606dc1601     mov byte ptr [0x16dc], 1               ; reg_4B_new
  F2B8:2151  c606dd164b     mov byte ptr [0x16dd], 0x4b
  F2B8:2156  c706de160100   mov word ptr [0x16de], 1               ; reg_4B_value
  F2B8:215C  b80100         mov ax, 1
  F2B8:215F  1f             pop ds
  F2B8:2160  5d             pop bp
  F2B8:2161  cb             retf 

; ---------------- clear_reg_4B   linear F4CE2
; sets register 4B after the PC has read the table with C5
; called from F2B8:1A58
clear_reg_4B:
  F2B8:2162  55             push bp
  F2B8:2163  8bec           mov bp, sp
  F2B8:2165  1e             push ds
  F2B8:2166  b84000         mov ax, 0x40
  F2B8:2169  8ed8           mov ds, ax
  F2B8:216B  c606dc1601     mov byte ptr [0x16dc], 1               ; reg_4B_new
  F2B8:2170  c606dd164b     mov byte ptr [0x16dd], 0x4b
  F2B8:2175  c706de160000   mov word ptr [0x16de], 0               ; reg_4B_value
  F2B8:217B  b80100         mov ax, 1
  F2B8:217E  1f             pop ds
  F2B8:217F  5d             pop bp
  F2B8:2180  cb             retf 

; ---------------- set_reg_0F_AlcSeq   linear F4D01
; register 0F, marked new only if the value changes
; called from F000:0B24
set_reg_0F_AlcSeq:
  F2B8:2181  55             push bp
  F2B8:2182  8bec           mov bp, sp
  F2B8:2184  1e             push ds
  F2B8:2185  b84000         mov ax, 0x40
  F2B8:2188  8ed8           mov ds, ax
  F2B8:218A  8b4606         mov ax, word ptr [bp + 6]
  F2B8:218D  3b06ea14       cmp ax, word ptr [0x14ea]              ; reg_0F_value
  F2B8:2191  7414           je loc_F2B8_21A7
  F2B8:2193  c606e81401     mov byte ptr [0x14e8], 1               ; reg_0F_new
  F2B8:2198  c606e9140f     mov byte ptr [0x14e9], 0xf
  F2B8:219D  8b4606         mov ax, word ptr [bp + 6]
  F2B8:21A0  a3ea14         mov word ptr [0x14ea], ax              ; reg_0F_value
  F2B8:21A3  b80100         mov ax, 1
  F2B8:21A6  a92bc0         test ax, 0xc02b                        ; loc_F2B8_21A7 is inside: sub ax, ax
  F2B8:21A9  1f             pop ds
  F2B8:21AA  5d             pop bp
  F2B8:21AB  cb             retf 

; ---------------- set_reg_F6_EvacPermission   linear F4D2C
; register F6
; called from F000:0BEE
set_reg_F6_EvacPermission:
  F2B8:21AC  55             push bp
  F2B8:21AD  8bec           mov bp, sp
  F2B8:21AF  1e             push ds
  F2B8:21B0  b84000         mov ax, 0x40
  F2B8:21B3  8ed8           mov ds, ax
  F2B8:21B5  c6069c1601     mov byte ptr [0x169c], 1               ; reg_F6_new
  F2B8:21BA  c6069d16f6     mov byte ptr [0x169d], 0xf6
  F2B8:21BF  8b4606         mov ax, word ptr [bp + 6]
  F2B8:21C2  a39e16         mov word ptr [0x169e], ax              ; reg_F6_value
  F2B8:21C5  b80100         mov ax, 1
  F2B8:21C8  1f             pop ds
  F2B8:21C9  5d             pop bp
  F2B8:21CA  cb             retf 

; ---------------- set_reg_F7_VentPermission   linear F4D4B
; register F7
; called from F000:0C88
set_reg_F7_VentPermission:
  F2B8:21CB  55             push bp
  F2B8:21CC  8bec           mov bp, sp
  F2B8:21CE  1e             push ds
  F2B8:21CF  b84000         mov ax, 0x40
  F2B8:21D2  8ed8           mov ds, ax
  F2B8:21D4  c606a01601     mov byte ptr [0x16a0], 1               ; reg_F7_new
  F2B8:21D9  c606a116f7     mov byte ptr [0x16a1], 0xf7
  F2B8:21DE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:21E1  a3a216         mov word ptr [0x16a2], ax              ; reg_F7_value
  F2B8:21E4  b80100         mov ax, 1
  F2B8:21E7  1f             pop ds
  F2B8:21E8  5d             pop bp
  F2B8:21E9  cb             retf 

; ---------------- set_reg_F8_LvPermission   linear F4D6A
; register F8
; called from F000:0D24
set_reg_F8_LvPermission:
  F2B8:21EA  55             push bp
  F2B8:21EB  8bec           mov bp, sp
  F2B8:21ED  1e             push ds
  F2B8:21EE  b84000         mov ax, 0x40
  F2B8:21F1  8ed8           mov ds, ax
  F2B8:21F3  c606a41601     mov byte ptr [0x16a4], 1               ; reg_F8_new
  F2B8:21F8  c606a516f8     mov byte ptr [0x16a5], 0xf8
  F2B8:21FD  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2200  a3a616         mov word ptr [0x16a6], ax              ; reg_F8_value
  F2B8:2203  b80100         mov ax, 1
  F2B8:2206  1f             pop ds
  F2B8:2207  5d             pop bp
  F2B8:2208  cb             retf 

; ---------------- set_reg_F9_AlcEvacPermission   linear F4D89
; register F9
; called from F000:0D5C
set_reg_F9_AlcEvacPermission:
  F2B8:2209  55             push bp
  F2B8:220A  8bec           mov bp, sp
  F2B8:220C  1e             push ds
  F2B8:220D  b84000         mov ax, 0x40
  F2B8:2210  8ed8           mov ds, ax
  F2B8:2212  c606a81601     mov byte ptr [0x16a8], 1               ; reg_F9_new
  F2B8:2217  c606a916f9     mov byte ptr [0x16a9], 0xf9
  F2B8:221C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:221F  a3aa16         mov word ptr [0x16aa], ax              ; reg_F9_value
  F2B8:2222  b80100         mov ax, 1
  F2B8:2225  1f             pop ds
  F2B8:2226  5d             pop bp
  F2B8:2227  cb             retf 

; ---------------- set_reg_FA_AlcVentPermission   linear F4DA8
; register FA
; called from F000:0D94
set_reg_FA_AlcVentPermission:
  F2B8:2228  55             push bp
  F2B8:2229  8bec           mov bp, sp
  F2B8:222B  1e             push ds
  F2B8:222C  b84000         mov ax, 0x40
  F2B8:222F  8ed8           mov ds, ax
  F2B8:2231  c606ac1601     mov byte ptr [0x16ac], 1               ; reg_FA_new
  F2B8:2236  c606ad16fa     mov byte ptr [0x16ad], 0xfa
  F2B8:223B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:223E  a3ae16         mov word ptr [0x16ae], ax              ; reg_FA_value
  F2B8:2241  b80100         mov ax, 1
  F2B8:2244  1f             pop ds
  F2B8:2245  5d             pop bp
  F2B8:2246  cb             retf 

; ---------------- set_reg_10_HT   linear F4DC7
; register 10
; called from F000:0BB0
set_reg_10_HT:
  F2B8:2247  55             push bp
  F2B8:2248  8bec           mov bp, sp
  F2B8:224A  1e             push ds
  F2B8:224B  b84000         mov ax, 0x40
  F2B8:224E  8ed8           mov ds, ax
  F2B8:2250  c606ec1401     mov byte ptr [0x14ec], 1               ; reg_10_new
  F2B8:2255  c606ed1410     mov byte ptr [0x14ed], 0x10
  F2B8:225A  8b4606         mov ax, word ptr [bp + 6]
  F2B8:225D  a3ee14         mov word ptr [0x14ee], ax              ; reg_10_value
  F2B8:2260  b80100         mov ax, 1
  F2B8:2263  1f             pop ds
  F2B8:2264  5d             pop bp
  F2B8:2265  cb             retf 

; ---------------- set_reg_11_Accv   linear F4DE6
; register 11
; called from F000:12D5
set_reg_11_Accv:
  F2B8:2266  55             push bp
  F2B8:2267  8bec           mov bp, sp
  F2B8:2269  1e             push ds
  F2B8:226A  b84000         mov ax, 0x40
  F2B8:226D  8ed8           mov ds, ax
  F2B8:226F  c606f01401     mov byte ptr [0x14f0], 1               ; reg_11_new
  F2B8:2274  c606f11411     mov byte ptr [0x14f1], 0x11
  F2B8:2279  8b4606         mov ax, word ptr [bp + 6]
  F2B8:227C  a3f214         mov word ptr [0x14f2], ax              ; reg_11_value
  F2B8:227F  b80100         mov ax, 1
  F2B8:2282  1f             pop ds
  F2B8:2283  5d             pop bp
  F2B8:2284  cb             retf 

; ---------------- set_reg_12_Fila   linear F4E05
; register 12, marked new only if the value changes
; called from F000:130F, F000:1E68
set_reg_12_Fila:
  F2B8:2285  55             push bp
  F2B8:2286  8bec           mov bp, sp
  F2B8:2288  1e             push ds
  F2B8:2289  b84000         mov ax, 0x40
  F2B8:228C  8ed8           mov ds, ax
  F2B8:228E  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2291  3b06f614       cmp ax, word ptr [0x14f6]              ; reg_12_value
  F2B8:2295  7414           je loc_F2B8_22AB
  F2B8:2297  c606f41401     mov byte ptr [0x14f4], 1               ; reg_12_new
  F2B8:229C  c606f51412     mov byte ptr [0x14f5], 0x12
  F2B8:22A1  8b4606         mov ax, word ptr [bp + 6]
  F2B8:22A4  a3f614         mov word ptr [0x14f6], ax              ; reg_12_value
  F2B8:22A7  b80100         mov ax, 1
  F2B8:22AA  a92bc0         test ax, 0xc02b                        ; loc_F2B8_22AB is inside: sub ax, ax
  F2B8:22AD  1f             pop ds
  F2B8:22AE  5d             pop bp
  F2B8:22AF  cb             retf 

; ---------------- set_reg_1A_Fila_D_A   linear F4E30
; register 1A
; called from F000:1E72
set_reg_1A_Fila_D_A:
  F2B8:22B0  55             push bp
  F2B8:22B1  8bec           mov bp, sp
  F2B8:22B3  1e             push ds
  F2B8:22B4  b84000         mov ax, 0x40
  F2B8:22B7  8ed8           mov ds, ax
  F2B8:22B9  c606e41601     mov byte ptr [0x16e4], 1               ; reg_1A_new
  F2B8:22BE  c606e5161a     mov byte ptr [0x16e5], 0x1a
  F2B8:22C3  8b4606         mov ax, word ptr [bp + 6]
  F2B8:22C6  a3e616         mov word ptr [0x16e6], ax              ; reg_1A_value
  F2B8:22C9  b80100         mov ax, 1
  F2B8:22CC  1f             pop ds
  F2B8:22CD  5d             pop bp
  F2B8:22CE  cb             retf 

; ---------------- set_reg_13_GunBiasC   linear F4E4F
; register 13, marked new only if the value changes
; called from F000:1331
set_reg_13_GunBiasC:
  F2B8:22CF  55             push bp
  F2B8:22D0  8bec           mov bp, sp
  F2B8:22D2  1e             push ds
  F2B8:22D3  b84000         mov ax, 0x40
  F2B8:22D6  8ed8           mov ds, ax
  F2B8:22D8  8b4606         mov ax, word ptr [bp + 6]
  F2B8:22DB  3b06fa14       cmp ax, word ptr [0x14fa]              ; reg_13_value
  F2B8:22DF  7414           je loc_F2B8_22F5
  F2B8:22E1  c606f81401     mov byte ptr [0x14f8], 1               ; reg_13_new
  F2B8:22E6  c606f91413     mov byte ptr [0x14f9], 0x13
  F2B8:22EB  8b4606         mov ax, word ptr [bp + 6]
  F2B8:22EE  a3fa14         mov word ptr [0x14fa], ax              ; reg_13_value
  F2B8:22F1  b80100         mov ax, 1
  F2B8:22F4  a92bc0         test ax, 0xc02b                        ; loc_F2B8_22F5 is inside: sub ax, ax
  F2B8:22F7  1f             pop ds
  F2B8:22F8  5d             pop bp
  F2B8:22F9  cb             retf 

; ---------------- set_reg_14_GunBiasF   linear F4E7A
; register 14, marked new only if the value changes
; called from F000:1353
set_reg_14_GunBiasF:
  F2B8:22FA  55             push bp
  F2B8:22FB  8bec           mov bp, sp
  F2B8:22FD  1e             push ds
  F2B8:22FE  b84000         mov ax, 0x40
  F2B8:2301  8ed8           mov ds, ax
  F2B8:2303  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2306  3b06fe14       cmp ax, word ptr [0x14fe]              ; reg_14_value
  F2B8:230A  7414           je loc_F2B8_2320
  F2B8:230C  c606fc1401     mov byte ptr [0x14fc], 1               ; reg_14_new
  F2B8:2311  c606fd1414     mov byte ptr [0x14fd], 0x14
  F2B8:2316  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2319  a3fe14         mov word ptr [0x14fe], ax              ; reg_14_value
  F2B8:231C  b80100         mov ax, 1
  F2B8:231F  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2320 is inside: sub ax, ax
  F2B8:2322  1f             pop ds
  F2B8:2323  5d             pop bp
  F2B8:2324  cb             retf 

; ---------------- set_reg_16_FilaLamp   linear F4EA5
; register 16
; called from F000:0DB6
set_reg_16_FilaLamp:
  F2B8:2325  55             push bp
  F2B8:2326  8bec           mov bp, sp
  F2B8:2328  1e             push ds
  F2B8:2329  b84000         mov ax, 0x40
  F2B8:232C  8ed8           mov ds, ax
  F2B8:232E  c6066c1601     mov byte ptr [0x166c], 1               ; reg_16_new
  F2B8:2333  c6066d1616     mov byte ptr [0x166d], 0x16
  F2B8:2338  8b4606         mov ax, word ptr [bp + 6]
  F2B8:233B  a36e16         mov word ptr [0x166e], ax              ; reg_16_value
  F2B8:233E  b80100         mov ax, 1
  F2B8:2341  1f             pop ds
  F2B8:2342  5d             pop bp
  F2B8:2343  cb             retf 

; ---------------- set_reg_15_LoadCurr   linear F4EC4
; register 15, marked new only if the value changes
; called from F000:0DD8
set_reg_15_LoadCurr:
  F2B8:2344  55             push bp
  F2B8:2345  8bec           mov bp, sp
  F2B8:2347  1e             push ds
  F2B8:2348  b84000         mov ax, 0x40
  F2B8:234B  8ed8           mov ds, ax
  F2B8:234D  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2350  3b060215       cmp ax, word ptr [0x1502]              ; reg_15_value
  F2B8:2354  7414           je loc_F2B8_236A
  F2B8:2356  c606001501     mov byte ptr [0x1500], 1               ; reg_15_new
  F2B8:235B  c606011515     mov byte ptr [0x1501], 0x15
  F2B8:2360  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2363  a30215         mov word ptr [0x1502], ax              ; reg_15_value
  F2B8:2366  b80100         mov ax, 1
  F2B8:2369  a92bc0         test ax, 0xc02b                        ; loc_F2B8_236A is inside: sub ax, ax
  F2B8:236C  1f             pop ds
  F2B8:236D  5d             pop bp
  F2B8:236E  cb             retf 

; ---------------- set_reg_20_GunAlinXT   linear F4EEF
; register 20, marked new only if the value changes
; called from F000:1375
set_reg_20_GunAlinXT:
  F2B8:236F  55             push bp
  F2B8:2370  8bec           mov bp, sp
  F2B8:2372  1e             push ds
  F2B8:2373  b84000         mov ax, 0x40
  F2B8:2376  8ed8           mov ds, ax
  F2B8:2378  8b4606         mov ax, word ptr [bp + 6]
  F2B8:237B  3b060615       cmp ax, word ptr [0x1506]              ; reg_20_value
  F2B8:237F  7414           je loc_F2B8_2395
  F2B8:2381  c606041501     mov byte ptr [0x1504], 1               ; reg_20_new
  F2B8:2386  c606051520     mov byte ptr [0x1505], 0x20
  F2B8:238B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:238E  a30615         mov word ptr [0x1506], ax              ; reg_20_value
  F2B8:2391  b80100         mov ax, 1
  F2B8:2394  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2395 is inside: sub ax, ax
  F2B8:2397  1f             pop ds
  F2B8:2398  5d             pop bp
  F2B8:2399  cb             retf 

; ---------------- set_reg_21_GunAlinYT   linear F4F1A
; register 21, marked new only if the value changes
; called from F000:1397
set_reg_21_GunAlinYT:
  F2B8:239A  55             push bp
  F2B8:239B  8bec           mov bp, sp
  F2B8:239D  1e             push ds
  F2B8:239E  b84000         mov ax, 0x40
  F2B8:23A1  8ed8           mov ds, ax
  F2B8:23A3  8b4606         mov ax, word ptr [bp + 6]
  F2B8:23A6  3b060a15       cmp ax, word ptr [0x150a]              ; reg_21_value
  F2B8:23AA  7414           je loc_F2B8_23C0
  F2B8:23AC  c606081501     mov byte ptr [0x1508], 1               ; reg_21_new
  F2B8:23B1  c606091521     mov byte ptr [0x1509], 0x21
  F2B8:23B6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:23B9  a30a15         mov word ptr [0x150a], ax              ; reg_21_value
  F2B8:23BC  b80100         mov ax, 1
  F2B8:23BF  a92bc0         test ax, 0xc02b                        ; loc_F2B8_23C0 is inside: sub ax, ax
  F2B8:23C2  1f             pop ds
  F2B8:23C3  5d             pop bp
  F2B8:23C4  cb             retf 

; ---------------- set_reg_22_GunAlinXS   linear F4F45
; register 22, marked new only if the value changes
; called from F000:13B9
set_reg_22_GunAlinXS:
  F2B8:23C5  55             push bp
  F2B8:23C6  8bec           mov bp, sp
  F2B8:23C8  1e             push ds
  F2B8:23C9  b84000         mov ax, 0x40
  F2B8:23CC  8ed8           mov ds, ax
  F2B8:23CE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:23D1  3b060e15       cmp ax, word ptr [0x150e]              ; reg_22_value
  F2B8:23D5  7414           je loc_F2B8_23EB
  F2B8:23D7  c6060c1501     mov byte ptr [0x150c], 1               ; reg_22_new
  F2B8:23DC  c6060d1522     mov byte ptr [0x150d], 0x22
  F2B8:23E1  8b4606         mov ax, word ptr [bp + 6]
  F2B8:23E4  a30e15         mov word ptr [0x150e], ax              ; reg_22_value
  F2B8:23E7  b80100         mov ax, 1
  F2B8:23EA  a92bc0         test ax, 0xc02b                        ; loc_F2B8_23EB is inside: sub ax, ax
  F2B8:23ED  1f             pop ds
  F2B8:23EE  5d             pop bp
  F2B8:23EF  cb             retf 

; ---------------- set_reg_23_GunAlinYS   linear F4F70
; register 23, marked new only if the value changes
; called from F000:13DB
set_reg_23_GunAlinYS:
  F2B8:23F0  55             push bp
  F2B8:23F1  8bec           mov bp, sp
  F2B8:23F3  1e             push ds
  F2B8:23F4  b84000         mov ax, 0x40
  F2B8:23F7  8ed8           mov ds, ax
  F2B8:23F9  8b4606         mov ax, word ptr [bp + 6]
  F2B8:23FC  3b061215       cmp ax, word ptr [0x1512]              ; reg_23_value
  F2B8:2400  7414           je loc_F2B8_2416
  F2B8:2402  c606101501     mov byte ptr [0x1510], 1               ; reg_23_new
  F2B8:2407  c606111523     mov byte ptr [0x1511], 0x23
  F2B8:240C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:240F  a31215         mov word ptr [0x1512], ax              ; reg_23_value
  F2B8:2412  b80100         mov ax, 1
  F2B8:2415  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2416 is inside: sub ax, ax
  F2B8:2418  1f             pop ds
  F2B8:2419  5d             pop bp
  F2B8:241A  cb             retf 

; ---------------- set_reg_24_BeamBlank   linear F4F9B
; register 24
; called from F000:0E20
set_reg_24_BeamBlank:
  F2B8:241B  55             push bp
  F2B8:241C  8bec           mov bp, sp
  F2B8:241E  1e             push ds
  F2B8:241F  b84000         mov ax, 0x40
  F2B8:2422  8ed8           mov ds, ax
  F2B8:2424  c606141501     mov byte ptr [0x1514], 1               ; reg_24_new
  F2B8:2429  c606151524     mov byte ptr [0x1515], 0x24
  F2B8:242E  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2431  a31615         mov word ptr [0x1516], ax              ; reg_24_value
  F2B8:2434  b80100         mov ax, 1
  F2B8:2437  1f             pop ds
  F2B8:2438  5d             pop bp
  F2B8:2439  cb             retf 

; ---------------- set_reg_30_CL   linear F4FBA
; register 30
; called from F000:1440
set_reg_30_CL:
  F2B8:243A  55             push bp
  F2B8:243B  8bec           mov bp, sp
  F2B8:243D  1e             push ds
  F2B8:243E  b84000         mov ax, 0x40
  F2B8:2441  8ed8           mov ds, ax
  F2B8:2443  c606181501     mov byte ptr [0x1518], 1               ; reg_30_new
  F2B8:2448  c606191530     mov byte ptr [0x1519], 0x30
  F2B8:244D  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2450  a31a15         mov word ptr [0x151a], ax              ; reg_30_value
  F2B8:2453  b80100         mov ax, 1
  F2B8:2456  1f             pop ds
  F2B8:2457  5d             pop bp
  F2B8:2458  cb             retf 

; ---------------- set_reg_32_OLC   linear F4FD9
; register 32
; called from F000:1487
set_reg_32_OLC:
  F2B8:2459  55             push bp
  F2B8:245A  8bec           mov bp, sp
  F2B8:245C  1e             push ds
  F2B8:245D  b84000         mov ax, 0x40
  F2B8:2460  8ed8           mov ds, ax
  F2B8:2462  c6061c1501     mov byte ptr [0x151c], 1               ; reg_32_new
  F2B8:2467  c6061d1532     mov byte ptr [0x151d], 0x32
  F2B8:246C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:246F  a31e15         mov word ptr [0x151e], ax              ; reg_32_value
  F2B8:2472  b80100         mov ax, 1
  F2B8:2475  1f             pop ds
  F2B8:2476  5d             pop bp
  F2B8:2477  cb             retf 

; ---------------- set_reg_33_OLF   linear F4FF8
; register 33
; called from F000:1495
set_reg_33_OLF:
  F2B8:2478  55             push bp
  F2B8:2479  8bec           mov bp, sp
  F2B8:247B  1e             push ds
  F2B8:247C  b84000         mov ax, 0x40
  F2B8:247F  8ed8           mov ds, ax
  F2B8:2481  c606201501     mov byte ptr [0x1520], 1               ; reg_33_new
  F2B8:2486  c606211533     mov byte ptr [0x1521], 0x33
  F2B8:248B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:248E  a32215         mov word ptr [0x1522], ax              ; reg_33_value
  F2B8:2491  b80100         mov ax, 1
  F2B8:2494  1f             pop ds
  F2B8:2495  5d             pop bp
  F2B8:2496  cb             retf 

; ---------------- set_reg_34_OLCL_RESET   linear F5017
; register 34
; called from F000:0E75
set_reg_34_OLCL_RESET:
  F2B8:2497  55             push bp
  F2B8:2498  8bec           mov bp, sp
  F2B8:249A  1e             push ds
  F2B8:249B  b84000         mov ax, 0x40
  F2B8:249E  8ed8           mov ds, ax
  F2B8:24A0  c606241501     mov byte ptr [0x1524], 1               ; reg_34_new
  F2B8:24A5  c606251534     mov byte ptr [0x1525], 0x34
  F2B8:24AA  8b4606         mov ax, word ptr [bp + 6]
  F2B8:24AD  a32615         mov word ptr [0x1526], ax              ; reg_34_value
  F2B8:24B0  b80100         mov ax, 1
  F2B8:24B3  1f             pop ds
  F2B8:24B4  5d             pop bp
  F2B8:24B5  cb             retf 

; ---------------- set_reg_35_DFCLevel   linear F5036
; register 35, marked new only if the value changes
; called from F000:14F5
set_reg_35_DFCLevel:
  F2B8:24B6  55             push bp
  F2B8:24B7  8bec           mov bp, sp
  F2B8:24B9  1e             push ds
  F2B8:24BA  b84000         mov ax, 0x40
  F2B8:24BD  8ed8           mov ds, ax
  F2B8:24BF  8b4606         mov ax, word ptr [bp + 6]
  F2B8:24C2  3b062a15       cmp ax, word ptr [0x152a]              ; reg_35_value
  F2B8:24C6  7414           je loc_F2B8_24DC
  F2B8:24C8  c606281501     mov byte ptr [0x1528], 1               ; reg_35_new
  F2B8:24CD  c606291535     mov byte ptr [0x1529], 0x35
  F2B8:24D2  8b4606         mov ax, word ptr [bp + 6]
  F2B8:24D5  a32a15         mov word ptr [0x152a], ax              ; reg_35_value
  F2B8:24D8  b80100         mov ax, 1
  F2B8:24DB  a92bc0         test ax, 0xc02b                        ; loc_F2B8_24DC is inside: sub ax, ax
  F2B8:24DE  1f             pop ds
  F2B8:24DF  5d             pop bp
  F2B8:24E0  cb             retf 

; ---------------- set_reg_36_DFC   linear F5061
; register 36, marked new only if the value changes
; called from F000:0F05
set_reg_36_DFC:
  F2B8:24E1  55             push bp
  F2B8:24E2  8bec           mov bp, sp
  F2B8:24E4  1e             push ds
  F2B8:24E5  b84000         mov ax, 0x40
  F2B8:24E8  8ed8           mov ds, ax
  F2B8:24EA  8b4606         mov ax, word ptr [bp + 6]
  F2B8:24ED  3b062e15       cmp ax, word ptr [0x152e]              ; reg_36_value
  F2B8:24F1  7414           je loc_F2B8_2507
  F2B8:24F3  c6062c1501     mov byte ptr [0x152c], 1               ; reg_36_new
  F2B8:24F8  c6062d1536     mov byte ptr [0x152d], 0x36
  F2B8:24FD  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2500  a32e15         mov word ptr [0x152e], ax              ; reg_36_value
  F2B8:2503  b80100         mov ax, 1
  F2B8:2506  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2507 is inside: sub ax, ax
  F2B8:2509  1f             pop ds
  F2B8:250A  5d             pop bp
  F2B8:250B  cb             retf 

; ---------------- set_reg_37_OLWobb   linear F508C
; register 37, marked new only if the value changes
; called from F000:0EBD
set_reg_37_OLWobb:
  F2B8:250C  55             push bp
  F2B8:250D  8bec           mov bp, sp
  F2B8:250F  1e             push ds
  F2B8:2510  b84000         mov ax, 0x40
  F2B8:2513  8ed8           mov ds, ax
  F2B8:2515  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2518  3b063215       cmp ax, word ptr [0x1532]              ; reg_37_value
  F2B8:251C  7414           je loc_F2B8_2532
  F2B8:251E  c606301501     mov byte ptr [0x1530], 1               ; reg_37_new
  F2B8:2523  c606311537     mov byte ptr [0x1531], 0x37
  F2B8:2528  8b4606         mov ax, word ptr [bp + 6]
  F2B8:252B  a33215         mov word ptr [0x1532], ax              ; reg_37_value
  F2B8:252E  b80100         mov ax, 1
  F2B8:2531  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2532 is inside: sub ax, ax
  F2B8:2534  1f             pop ds
  F2B8:2535  5d             pop bp
  F2B8:2536  cb             retf 

; ---------------- set_reg_38_WD   linear F50B7
; register 38
; called from F000:0AA7
set_reg_38_WD:
  F2B8:2537  55             push bp
  F2B8:2538  8bec           mov bp, sp
  F2B8:253A  1e             push ds
  F2B8:253B  b84000         mov ax, 0x40
  F2B8:253E  8ed8           mov ds, ax
  F2B8:2540  c606341501     mov byte ptr [0x1534], 1               ; reg_38_new
  F2B8:2545  c606351538     mov byte ptr [0x1535], 0x38
  F2B8:254A  8b4606         mov ax, word ptr [bp + 6]
  F2B8:254D  a33615         mov word ptr [0x1536], ax              ; reg_38_value
  F2B8:2550  b80100         mov ax, 1
  F2B8:2553  1f             pop ds
  F2B8:2554  5d             pop bp
  F2B8:2555  cb             retf 

; ---------------- set_reg_40_StigX   linear F50D6
; register 40
; called from F000:14B4
set_reg_40_StigX:
  F2B8:2556  55             push bp
  F2B8:2557  8bec           mov bp, sp
  F2B8:2559  1e             push ds
  F2B8:255A  b84000         mov ax, 0x40
  F2B8:255D  8ed8           mov ds, ax
  F2B8:255F  c606381501     mov byte ptr [0x1538], 1               ; reg_40_new
  F2B8:2564  c606391540     mov byte ptr [0x1539], 0x40
  F2B8:2569  8b4606         mov ax, word ptr [bp + 6]
  F2B8:256C  a33a15         mov word ptr [0x153a], ax              ; reg_40_value
  F2B8:256F  b80100         mov ax, 1
  F2B8:2572  1f             pop ds
  F2B8:2573  5d             pop bp
  F2B8:2574  cb             retf 

; ---------------- set_reg_41_StigY   linear F50F5
; register 41
; called from F000:14D3
set_reg_41_StigY:
  F2B8:2575  55             push bp
  F2B8:2576  8bec           mov bp, sp
  F2B8:2578  1e             push ds
  F2B8:2579  b84000         mov ax, 0x40
  F2B8:257C  8ed8           mov ds, ax
  F2B8:257E  c6063c1501     mov byte ptr [0x153c], 1               ; reg_41_new
  F2B8:2583  c6063d1541     mov byte ptr [0x153d], 0x41
  F2B8:2588  8b4606         mov ax, word ptr [bp + 6]
  F2B8:258B  a33e15         mov word ptr [0x153e], ax              ; reg_41_value
  F2B8:258E  b80100         mov ax, 1
  F2B8:2591  1f             pop ds
  F2B8:2592  5d             pop bp
  F2B8:2593  cb             retf 

; ---------------- set_reg_50_Mag   linear F5114
; register 50
; called from F000:13FD
set_reg_50_Mag:
  F2B8:2594  55             push bp
  F2B8:2595  8bec           mov bp, sp
  F2B8:2597  1e             push ds
  F2B8:2598  b84000         mov ax, 0x40
  F2B8:259B  8ed8           mov ds, ax
  F2B8:259D  c606401501     mov byte ptr [0x1540], 1               ; reg_50_new
  F2B8:25A2  c606411550     mov byte ptr [0x1541], 0x50
  F2B8:25A7  8b4606         mov ax, word ptr [bp + 6]
  F2B8:25AA  a34215         mov word ptr [0x1542], ax              ; reg_50_value
  F2B8:25AD  b80100         mov ax, 1
  F2B8:25B0  1f             pop ds
  F2B8:25B1  5d             pop bp
  F2B8:25B2  cb             retf 

; ---------------- set_reg_51_ScanSpeed   linear F5133
; register 51
; called from F000:0F37
set_reg_51_ScanSpeed:
  F2B8:25B3  55             push bp
  F2B8:25B4  8bec           mov bp, sp
  F2B8:25B6  1e             push ds
  F2B8:25B7  b84000         mov ax, 0x40
  F2B8:25BA  8ed8           mov ds, ax
  F2B8:25BC  c606441501     mov byte ptr [0x1544], 1               ; reg_51_new
  F2B8:25C1  c606451551     mov byte ptr [0x1545], 0x51
  F2B8:25C6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:25C9  a34615         mov word ptr [0x1546], ax              ; reg_51_value
  F2B8:25CC  b80100         mov ax, 1
  F2B8:25CF  1f             pop ds
  F2B8:25D0  5d             pop bp
  F2B8:25D1  cb             retf 

; ---------------- set_reg_52_Scan_rotation   linear F5152
; register 52, marked new only if the value changes
; called from F000:1590
set_reg_52_Scan_rotation:
  F2B8:25D2  55             push bp
  F2B8:25D3  8bec           mov bp, sp
  F2B8:25D5  1e             push ds
  F2B8:25D6  b84000         mov ax, 0x40
  F2B8:25D9  8ed8           mov ds, ax
  F2B8:25DB  8b4606         mov ax, word ptr [bp + 6]
  F2B8:25DE  3b064a15       cmp ax, word ptr [0x154a]              ; reg_52_value
  F2B8:25E2  7414           je loc_F2B8_25F8
  F2B8:25E4  c606481501     mov byte ptr [0x1548], 1               ; reg_52_new
  F2B8:25E9  c606491552     mov byte ptr [0x1549], 0x52
  F2B8:25EE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:25F1  a34a15         mov word ptr [0x154a], ax              ; reg_52_value
  F2B8:25F4  b80100         mov ax, 1
  F2B8:25F7  a92bc0         test ax, 0xc02b                        ; loc_F2B8_25F8 is inside: sub ax, ax
  F2B8:25FA  1f             pop ds
  F2B8:25FB  5d             pop bp
  F2B8:25FC  cb             retf 

; ---------------- set_reg_53_Rrd   linear F517D
; register 53, marked new only if the value changes
; called from F000:0FCE
set_reg_53_Rrd:
  F2B8:25FD  55             push bp
  F2B8:25FE  8bec           mov bp, sp
  F2B8:2600  1e             push ds
  F2B8:2601  b84000         mov ax, 0x40
  F2B8:2604  8ed8           mov ds, ax
  F2B8:2606  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2609  3b064e15       cmp ax, word ptr [0x154e]              ; reg_53_value
  F2B8:260D  7414           je loc_F2B8_2623
  F2B8:260F  c6064c1501     mov byte ptr [0x154c], 1               ; reg_53_new
  F2B8:2614  c6064d1553     mov byte ptr [0x154d], 0x53
  F2B8:2619  8b4606         mov ax, word ptr [bp + 6]
  F2B8:261C  a34e15         mov word ptr [0x154e], ax              ; reg_53_value
  F2B8:261F  b80100         mov ax, 1
  F2B8:2622  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2623 is inside: sub ax, ax
  F2B8:2625  1f             pop ds
  F2B8:2626  5d             pop bp
  F2B8:2627  cb             retf 

; ---------------- set_reg_5E_MagRatio   linear F51A8
; register 5E
; called from F000:1F94
set_reg_5E_MagRatio:
  F2B8:2628  55             push bp
  F2B8:2629  8bec           mov bp, sp
  F2B8:262B  1e             push ds
  F2B8:262C  b84000         mov ax, 0x40
  F2B8:262F  8ed8           mov ds, ax
  F2B8:2631  c606e81601     mov byte ptr [0x16e8], 1               ; reg_5E_new
  F2B8:2636  c606e9165e     mov byte ptr [0x16e9], 0x5e
  F2B8:263B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:263E  a3ea16         mov word ptr [0x16ea], ax              ; reg_5E_value
  F2B8:2641  b80100         mov ax, 1
  F2B8:2644  1f             pop ds
  F2B8:2645  5d             pop bp
  F2B8:2646  cb             retf 

; ---------------- set_reg_60_FineShiftX   linear F51C7
; register 60, marked new only if the value changes
; called from F000:0A69
set_reg_60_FineShiftX:
  F2B8:2647  55             push bp
  F2B8:2648  8bec           mov bp, sp
  F2B8:264A  1e             push ds
  F2B8:264B  b84000         mov ax, 0x40
  F2B8:264E  8ed8           mov ds, ax
  F2B8:2650  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2653  3b065215       cmp ax, word ptr [0x1552]              ; reg_60_value
  F2B8:2657  7414           je loc_F2B8_266D
  F2B8:2659  c606501501     mov byte ptr [0x1550], 1               ; reg_60_new
  F2B8:265E  c606511560     mov byte ptr [0x1551], 0x60
  F2B8:2663  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2666  a35215         mov word ptr [0x1552], ax              ; reg_60_value
  F2B8:2669  b80100         mov ax, 1
  F2B8:266C  a92bc0         test ax, 0xc02b                        ; loc_F2B8_266D is inside: sub ax, ax
  F2B8:266F  1f             pop ds
  F2B8:2670  5d             pop bp
  F2B8:2671  cb             retf 

; ---------------- set_reg_61_FineShiftY   linear F51F2
; register 61, marked new only if the value changes
; called from F000:0A88
set_reg_61_FineShiftY:
  F2B8:2672  55             push bp
  F2B8:2673  8bec           mov bp, sp
  F2B8:2675  1e             push ds
  F2B8:2676  b84000         mov ax, 0x40
  F2B8:2679  8ed8           mov ds, ax
  F2B8:267B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:267E  3b065615       cmp ax, word ptr [0x1556]              ; reg_61_value
  F2B8:2682  7414           je loc_F2B8_2698
  F2B8:2684  c606541501     mov byte ptr [0x1554], 1               ; reg_61_new
  F2B8:2689  c606551561     mov byte ptr [0x1555], 0x61
  F2B8:268E  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2691  a35615         mov word ptr [0x1556], ax              ; reg_61_value
  F2B8:2694  b80100         mov ax, 1
  F2B8:2697  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2698 is inside: sub ax, ax
  F2B8:269A  1f             pop ds
  F2B8:269B  5d             pop bp
  F2B8:269C  cb             retf 

; ---------------- set_reg_62_AfcAlinX   linear F521D
; register 62, marked new only if the value changes
; called from F000:0A28
set_reg_62_AfcAlinX:
  F2B8:269D  55             push bp
  F2B8:269E  8bec           mov bp, sp
  F2B8:26A0  1e             push ds
  F2B8:26A1  b84000         mov ax, 0x40
  F2B8:26A4  8ed8           mov ds, ax
  F2B8:26A6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:26A9  3b065a15       cmp ax, word ptr [0x155a]              ; reg_62_value
  F2B8:26AD  7414           je loc_F2B8_26C3
  F2B8:26AF  c606581501     mov byte ptr [0x1558], 1               ; reg_62_new
  F2B8:26B4  c606591562     mov byte ptr [0x1559], 0x62
  F2B8:26B9  8b4606         mov ax, word ptr [bp + 6]
  F2B8:26BC  a35a15         mov word ptr [0x155a], ax              ; reg_62_value
  F2B8:26BF  b80100         mov ax, 1
  F2B8:26C2  a92bc0         test ax, 0xc02b                        ; loc_F2B8_26C3 is inside: sub ax, ax
  F2B8:26C5  1f             pop ds
  F2B8:26C6  5d             pop bp
  F2B8:26C7  cb             retf 

; ---------------- set_reg_63_AfcAlinY   linear F5248
; register 63, marked new only if the value changes
; called from F000:0A4A
set_reg_63_AfcAlinY:
  F2B8:26C8  55             push bp
  F2B8:26C9  8bec           mov bp, sp
  F2B8:26CB  1e             push ds
  F2B8:26CC  b84000         mov ax, 0x40
  F2B8:26CF  8ed8           mov ds, ax
  F2B8:26D1  8b4606         mov ax, word ptr [bp + 6]
  F2B8:26D4  3b065e15       cmp ax, word ptr [0x155e]              ; reg_63_value
  F2B8:26D8  7414           je loc_F2B8_26EE
  F2B8:26DA  c6065c1501     mov byte ptr [0x155c], 1               ; reg_63_new
  F2B8:26DF  c6065d1563     mov byte ptr [0x155d], 0x63
  F2B8:26E4  8b4606         mov ax, word ptr [bp + 6]
  F2B8:26E7  a35e15         mov word ptr [0x155e], ax              ; reg_63_value
  F2B8:26EA  b80100         mov ax, 1
  F2B8:26ED  a92bc0         test ax, 0xc02b                        ; loc_F2B8_26EE is inside: sub ax, ax
  F2B8:26F0  1f             pop ds
  F2B8:26F1  5d             pop bp
  F2B8:26F2  cb             retf 

; ---------------- set_reg_64_FineShiftSpeed   linear F5273
; register 64, marked new only if the value changes
; called from nowhere directly
set_reg_64_FineShiftSpeed:
  F2B8:26F3  55             push bp
  F2B8:26F4  8bec           mov bp, sp
  F2B8:26F6  1e             push ds
  F2B8:26F7  b84000         mov ax, 0x40
  F2B8:26FA  8ed8           mov ds, ax
  F2B8:26FC  8b4606         mov ax, word ptr [bp + 6]
  F2B8:26FF  3b066215       cmp ax, word ptr [0x1562]              ; reg_64_value
  F2B8:2703  7414           je loc_F2B8_2719
  F2B8:2705  c606601501     mov byte ptr [0x1560], 1               ; reg_64_new
  F2B8:270A  c606611564     mov byte ptr [0x1561], 0x64
  F2B8:270F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2712  a36215         mov word ptr [0x1562], ax              ; reg_64_value
  F2B8:2715  b80100         mov ax, 1
  F2B8:2718  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2719 is inside: sub ax, ax
  F2B8:271B  1f             pop ds
  F2B8:271C  5d             pop bp
  F2B8:271D  cb             retf 

; ---------------- set_reg_65_FineShiftMode   linear F529E
; register 65
; called from F000:0258
set_reg_65_FineShiftMode:
  F2B8:271E  55             push bp
  F2B8:271F  8bec           mov bp, sp
  F2B8:2721  1e             push ds
  F2B8:2722  b84000         mov ax, 0x40
  F2B8:2725  8ed8           mov ds, ax
  F2B8:2727  c606641501     mov byte ptr [0x1564], 1               ; reg_65_new
  F2B8:272C  c606651565     mov byte ptr [0x1565], 0x65
  F2B8:2731  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2734  a36615         mov word ptr [0x1566], ax              ; reg_65_value
  F2B8:2737  b80100         mov ax, 1
  F2B8:273A  1f             pop ds
  F2B8:273B  5d             pop bp
  F2B8:273C  cb             retf 

; ---------------- set_reg_70_AfcCurr   linear F52BD
; register 70, marked new only if the value changes
; called from F000:0A06
set_reg_70_AfcCurr:
  F2B8:273D  55             push bp
  F2B8:273E  8bec           mov bp, sp
  F2B8:2740  1e             push ds
  F2B8:2741  b84000         mov ax, 0x40
  F2B8:2744  8ed8           mov ds, ax
  F2B8:2746  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2749  3b066a15       cmp ax, word ptr [0x156a]              ; reg_70_value
  F2B8:274D  7414           je loc_F2B8_2763
  F2B8:274F  c606681501     mov byte ptr [0x1568], 1               ; reg_70_new
  F2B8:2754  c606691570     mov byte ptr [0x1569], 0x70
  F2B8:2759  8b4606         mov ax, word ptr [bp + 6]
  F2B8:275C  a36a15         mov word ptr [0x156a], ax              ; reg_70_value
  F2B8:275F  b80100         mov ax, 1
  F2B8:2762  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2763 is inside: sub ax, ax
  F2B8:2765  1f             pop ds
  F2B8:2766  5d             pop bp
  F2B8:2767  cb             retf 

; ---------------- set_reg_71_AfcWobb   linear F52E8
; register 71, marked new only if the value changes
; called from F000:0F86
set_reg_71_AfcWobb:
  F2B8:2768  55             push bp
  F2B8:2769  8bec           mov bp, sp
  F2B8:276B  1e             push ds
  F2B8:276C  b84000         mov ax, 0x40
  F2B8:276F  8ed8           mov ds, ax
  F2B8:2771  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2774  3b066e15       cmp ax, word ptr [0x156e]              ; reg_71_value
  F2B8:2778  7414           je loc_F2B8_278E
  F2B8:277A  c6066c1501     mov byte ptr [0x156c], 1               ; reg_71_new
  F2B8:277F  c6066d1571     mov byte ptr [0x156d], 0x71
  F2B8:2784  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2787  a36e15         mov word ptr [0x156e], ax              ; reg_71_value
  F2B8:278A  b80100         mov ax, 1
  F2B8:278D  a92bc0         test ax, 0xc02b                        ; loc_F2B8_278E is inside: sub ax, ax
  F2B8:2790  1f             pop ds
  F2B8:2791  5d             pop bp
  F2B8:2792  cb             retf 

; ---------------- set_reg_80_Cont   linear F5313
; register 80
; called from F000:1514
set_reg_80_Cont:
  F2B8:2793  55             push bp
  F2B8:2794  8bec           mov bp, sp
  F2B8:2796  1e             push ds
  F2B8:2797  b84000         mov ax, 0x40
  F2B8:279A  8ed8           mov ds, ax
  F2B8:279C  c606701501     mov byte ptr [0x1570], 1               ; reg_80_new
  F2B8:27A1  c606711580     mov byte ptr [0x1571], 0x80
  F2B8:27A6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:27A9  a37215         mov word ptr [0x1572], ax              ; reg_80_value
  F2B8:27AC  b80100         mov ax, 1
  F2B8:27AF  1f             pop ds
  F2B8:27B0  5d             pop bp
  F2B8:27B1  cb             retf 

; ---------------- set_reg_81_Brt   linear F5332
; register 81
; called from F000:1533
set_reg_81_Brt:
  F2B8:27B2  55             push bp
  F2B8:27B3  8bec           mov bp, sp
  F2B8:27B5  1e             push ds
  F2B8:27B6  b84000         mov ax, 0x40
  F2B8:27B9  8ed8           mov ds, ax
  F2B8:27BB  c606741501     mov byte ptr [0x1574], 1               ; reg_81_new
  F2B8:27C0  c606751581     mov byte ptr [0x1575], 0x81
  F2B8:27C5  8b4606         mov ax, word ptr [bp + 6]
  F2B8:27C8  a37615         mov word ptr [0x1576], ax              ; reg_81_value
  F2B8:27CB  b80100         mov ax, 1
  F2B8:27CE  1f             pop ds
  F2B8:27CF  5d             pop bp
  F2B8:27D0  cb             retf 

; ---------------- set_reg_82_Ims   linear F5351
; register 82
; called from F000:0FF1
set_reg_82_Ims:
  F2B8:27D1  55             push bp
  F2B8:27D2  8bec           mov bp, sp
  F2B8:27D4  1e             push ds
  F2B8:27D5  b84000         mov ax, 0x40
  F2B8:27D8  8ed8           mov ds, ax
  F2B8:27DA  c606781501     mov byte ptr [0x1578], 1               ; reg_82_new
  F2B8:27DF  c606791582     mov byte ptr [0x1579], 0x82
  F2B8:27E4  8b4606         mov ax, word ptr [bp + 6]
  F2B8:27E7  a37a15         mov word ptr [0x157a], ax              ; reg_82_value
  F2B8:27EA  b80100         mov ax, 1
  F2B8:27ED  1f             pop ds
  F2B8:27EE  5d             pop bp
  F2B8:27EF  cb             retf 

; ---------------- set_reg_83_Polarity   linear F5370
; register 83, marked new only if the value changes
; called from F000:107C
set_reg_83_Polarity:
  F2B8:27F0  55             push bp
  F2B8:27F1  8bec           mov bp, sp
  F2B8:27F3  1e             push ds
  F2B8:27F4  b84000         mov ax, 0x40
  F2B8:27F7  8ed8           mov ds, ax
  F2B8:27F9  8b4606         mov ax, word ptr [bp + 6]
  F2B8:27FC  3b067e15       cmp ax, word ptr [0x157e]              ; reg_83_value
  F2B8:2800  7414           je loc_F2B8_2816
  F2B8:2802  c6067c1501     mov byte ptr [0x157c], 1               ; reg_83_new
  F2B8:2807  c6067d1583     mov byte ptr [0x157d], 0x83
  F2B8:280C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:280F  a37e15         mov word ptr [0x157e], ax              ; reg_83_value
  F2B8:2812  b80100         mov ax, 1
  F2B8:2815  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2816 is inside: sub ax, ax
  F2B8:2818  1f             pop ds
  F2B8:2819  5d             pop bp
  F2B8:281A  cb             retf 

; ---------------- set_reg_84_ShadowLevel   linear F539B
; register 84, marked new only if the value changes
; called from F000:1552
set_reg_84_ShadowLevel:
  F2B8:281B  55             push bp
  F2B8:281C  8bec           mov bp, sp
  F2B8:281E  1e             push ds
  F2B8:281F  b84000         mov ax, 0x40
  F2B8:2822  8ed8           mov ds, ax
  F2B8:2824  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2827  3b068215       cmp ax, word ptr [0x1582]              ; reg_84_value
  F2B8:282B  7414           je loc_F2B8_2841
  F2B8:282D  c606801501     mov byte ptr [0x1580], 1               ; reg_84_new
  F2B8:2832  c606811584     mov byte ptr [0x1581], 0x84
  F2B8:2837  8b4606         mov ax, word ptr [bp + 6]
  F2B8:283A  a38215         mov word ptr [0x1582], ax              ; reg_84_value
  F2B8:283D  b80100         mov ax, 1
  F2B8:2840  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2841 is inside: sub ax, ax
  F2B8:2843  1f             pop ds
  F2B8:2844  5d             pop bp
  F2B8:2845  cb             retf 

; ---------------- set_reg_85_Polarity   linear F53C6
; register 85, marked new only if the value changes
; called from F000:1103
set_reg_85_Polarity:
  F2B8:2846  55             push bp
  F2B8:2847  8bec           mov bp, sp
  F2B8:2849  1e             push ds
  F2B8:284A  b84000         mov ax, 0x40
  F2B8:284D  8ed8           mov ds, ax
  F2B8:284F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2852  3b068615       cmp ax, word ptr [0x1586]              ; reg_85_value
  F2B8:2856  7414           je loc_F2B8_286C
  F2B8:2858  c606841501     mov byte ptr [0x1584], 1               ; reg_85_new
  F2B8:285D  c606851585     mov byte ptr [0x1585], 0x85
  F2B8:2862  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2865  a38615         mov word ptr [0x1586], ax              ; reg_85_value
  F2B8:2868  b80100         mov ax, 1
  F2B8:286B  a92bc0         test ax, 0xc02b                        ; loc_F2B8_286C is inside: sub ax, ax
  F2B8:286E  1f             pop ds
  F2B8:286F  5d             pop bp
  F2B8:2870  cb             retf 

; ---------------- set_reg_86_Suppress   linear F53F1
; register 86
; called from F000:1571
set_reg_86_Suppress:
  F2B8:2871  55             push bp
  F2B8:2872  8bec           mov bp, sp
  F2B8:2874  1e             push ds
  F2B8:2875  b84000         mov ax, 0x40
  F2B8:2878  8ed8           mov ds, ax
  F2B8:287A  c606881501     mov byte ptr [0x1588], 1               ; reg_86_new
  F2B8:287F  c606891586     mov byte ptr [0x1589], 0x86
  F2B8:2884  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2887  a38a15         mov word ptr [0x158a], ax              ; reg_86_value
  F2B8:288A  b80100         mov ax, 1
  F2B8:288D  1f             pop ds
  F2B8:288E  5d             pop bp
  F2B8:288F  cb             retf 

; ---------------- set_reg_87_GainFilter   linear F5410
; register 87, marked new only if the value changes
; called from F000:10BB
set_reg_87_GainFilter:
  F2B8:2890  55             push bp
  F2B8:2891  8bec           mov bp, sp
  F2B8:2893  1e             push ds
  F2B8:2894  b84000         mov ax, 0x40
  F2B8:2897  8ed8           mov ds, ax
  F2B8:2899  8b4606         mov ax, word ptr [bp + 6]
  F2B8:289C  3b068e15       cmp ax, word ptr [0x158e]              ; reg_87_value
  F2B8:28A0  7414           je loc_F2B8_28B6
  F2B8:28A2  c6068c1501     mov byte ptr [0x158c], 1               ; reg_87_new
  F2B8:28A7  c6068d1587     mov byte ptr [0x158d], 0x87
  F2B8:28AC  8b4606         mov ax, word ptr [bp + 6]
  F2B8:28AF  a38e15         mov word ptr [0x158e], ax              ; reg_87_value
  F2B8:28B2  b80100         mov ax, 1
  F2B8:28B5  a92bc0         test ax, 0xc02b                        ; loc_F2B8_28B6 is inside: sub ax, ax
  F2B8:28B8  1f             pop ds
  F2B8:28B9  5d             pop bp
  F2B8:28BA  cb             retf 

; ---------------- set_reg_90_ACB   linear F543B
; register 90
; called from F000:114B
set_reg_90_ACB:
  F2B8:28BB  55             push bp
  F2B8:28BC  8bec           mov bp, sp
  F2B8:28BE  1e             push ds
  F2B8:28BF  b84000         mov ax, 0x40
  F2B8:28C2  8ed8           mov ds, ax
  F2B8:28C4  c606901501     mov byte ptr [0x1590], 1               ; reg_90_new
  F2B8:28C9  c606911590     mov byte ptr [0x1591], 0x90
  F2B8:28CE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:28D1  a39215         mov word ptr [0x1592], ax              ; reg_90_value
  F2B8:28D4  b80100         mov ax, 1
  F2B8:28D7  1f             pop ds
  F2B8:28D8  5d             pop bp
  F2B8:28D9  cb             retf 

; ---------------- set_reg_91_ASD   linear F545A
; register 91
; called from F000:1193
set_reg_91_ASD:
  F2B8:28DA  55             push bp
  F2B8:28DB  8bec           mov bp, sp
  F2B8:28DD  1e             push ds
  F2B8:28DE  b84000         mov ax, 0x40
  F2B8:28E1  8ed8           mov ds, ax
  F2B8:28E3  c606941501     mov byte ptr [0x1594], 1               ; reg_91_new
  F2B8:28E8  c606951591     mov byte ptr [0x1595], 0x91
  F2B8:28ED  8b4606         mov ax, word ptr [bp + 6]
  F2B8:28F0  a39615         mov word ptr [0x1596], ax              ; reg_91_value
  F2B8:28F3  b80100         mov ax, 1
  F2B8:28F6  1f             pop ds
  F2B8:28F7  5d             pop bp
  F2B8:28F8  cb             retf 

; ---------------- set_reg_92_AFD   linear F5479
; register 92
; called from F000:11DB
set_reg_92_AFD:
  F2B8:28F9  55             push bp
  F2B8:28FA  8bec           mov bp, sp
  F2B8:28FC  1e             push ds
  F2B8:28FD  b84000         mov ax, 0x40
  F2B8:2900  8ed8           mov ds, ax
  F2B8:2902  c606981501     mov byte ptr [0x1598], 1               ; reg_92_new
  F2B8:2907  c606991592     mov byte ptr [0x1599], 0x92
  F2B8:290C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:290F  a39a15         mov word ptr [0x159a], ax              ; reg_92_value
  F2B8:2912  b80100         mov ax, 1
  F2B8:2915  1f             pop ds
  F2B8:2916  5d             pop bp
  F2B8:2917  cb             retf 

; ---------------- set_reg_93_AGC   linear F5498
; register 93
; called from F000:1223
set_reg_93_AGC:
  F2B8:2918  55             push bp
  F2B8:2919  8bec           mov bp, sp
  F2B8:291B  1e             push ds
  F2B8:291C  b84000         mov ax, 0x40
  F2B8:291F  8ed8           mov ds, ax
  F2B8:2921  c606e41501     mov byte ptr [0x15e4], 1               ; reg_93_new
  F2B8:2926  c606e51593     mov byte ptr [0x15e5], 0x93
  F2B8:292B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:292E  a3e615         mov word ptr [0x15e6], ax              ; reg_93_value
  F2B8:2931  b80100         mov ax, 1
  F2B8:2934  1f             pop ds
  F2B8:2935  5d             pop bp
  F2B8:2936  cb             retf 

; ---------------- set_reg_94_PHOTO_AUTO   linear F54B7
; register 94
; called from F000:126B
set_reg_94_PHOTO_AUTO:
  F2B8:2937  55             push bp
  F2B8:2938  8bec           mov bp, sp
  F2B8:293A  1e             push ds
  F2B8:293B  b84000         mov ax, 0x40
  F2B8:293E  8ed8           mov ds, ax
  F2B8:2940  c606fc1501     mov byte ptr [0x15fc], 1               ; reg_94_new
  F2B8:2945  c606fd1594     mov byte ptr [0x15fd], 0x94
  F2B8:294A  8b4606         mov ax, word ptr [bp + 6]
  F2B8:294D  a3fe15         mov word ptr [0x15fe], ax              ; reg_94_value
  F2B8:2950  b80100         mov ax, 1
  F2B8:2953  1f             pop ds
  F2B8:2954  5d             pop bp
  F2B8:2955  cb             retf 

; ---------------- set_reg_95_ACCV_AUTO   linear F54D6
; register 95
; called from F000:12B3
set_reg_95_ACCV_AUTO:
  F2B8:2956  55             push bp
  F2B8:2957  8bec           mov bp, sp
  F2B8:2959  1e             push ds
  F2B8:295A  b84000         mov ax, 0x40
  F2B8:295D  8ed8           mov ds, ax
  F2B8:295F  c606681601     mov byte ptr [0x1668], 1               ; reg_95_new
  F2B8:2964  c606691695     mov byte ptr [0x1669], 0x95
  F2B8:2969  8b4606         mov ax, word ptr [bp + 6]
  F2B8:296C  a36a16         mov word ptr [0x166a], ax              ; reg_95_value
  F2B8:296F  b80100         mov ax, 1
  F2B8:2972  1f             pop ds
  F2B8:2973  5d             pop bp
  F2B8:2974  cb             retf 

; ---------------- set_reg_A0   linear F54F5
; register A0
; called from F000:08D1
set_reg_A0:
  F2B8:2975  55             push bp
  F2B8:2976  8bec           mov bp, sp
  F2B8:2978  1e             push ds
  F2B8:2979  b84000         mov ax, 0x40
  F2B8:297C  8ed8           mov ds, ax
  F2B8:297E  c6069c1501     mov byte ptr [0x159c], 1               ; reg_A0_new
  F2B8:2983  c6069d15a0     mov byte ptr [0x159d], 0xa0
  F2B8:2988  8b4606         mov ax, word ptr [bp + 6]
  F2B8:298B  a39e15         mov word ptr [0x159e], ax              ; reg_A0_value
  F2B8:298E  b80100         mov ax, 1
  F2B8:2991  1f             pop ds
  F2B8:2992  5d             pop bp
  F2B8:2993  cb             retf 

; ---------------- set_reg_A2   linear F5514
; register A2
; called from F000:08B3
set_reg_A2:
  F2B8:2994  55             push bp
  F2B8:2995  8bec           mov bp, sp
  F2B8:2997  1e             push ds
  F2B8:2998  b84000         mov ax, 0x40
  F2B8:299B  8ed8           mov ds, ax
  F2B8:299D  c606a01501     mov byte ptr [0x15a0], 1               ; reg_A2_new
  F2B8:29A2  c606a115a2     mov byte ptr [0x15a1], 0xa2
  F2B8:29A7  8b4606         mov ax, word ptr [bp + 6]
  F2B8:29AA  a3a215         mov word ptr [0x15a2], ax              ; reg_A2_value
  F2B8:29AD  b80100         mov ax, 1
  F2B8:29B0  1f             pop ds
  F2B8:29B1  5d             pop bp
  F2B8:29B2  cb             retf 

; ---------------- set_reg_A3   linear F5533
; register A3
; called from F000:08C2
set_reg_A3:
  F2B8:29B3  55             push bp
  F2B8:29B4  8bec           mov bp, sp
  F2B8:29B6  1e             push ds
  F2B8:29B7  b84000         mov ax, 0x40
  F2B8:29BA  8ed8           mov ds, ax
  F2B8:29BC  c606a41501     mov byte ptr [0x15a4], 1               ; reg_A3_new
  F2B8:29C1  c606a515a3     mov byte ptr [0x15a5], 0xa3
  F2B8:29C6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:29C9  a3a615         mov word ptr [0x15a6], ax              ; reg_A3_value
  F2B8:29CC  b80100         mov ax, 1
  F2B8:29CF  1f             pop ds
  F2B8:29D0  5d             pop bp
  F2B8:29D1  cb             retf 

; ---------------- set_reg_AC   linear F5552
; register AC
; called from F000:0912
set_reg_AC:
  F2B8:29D2  55             push bp
  F2B8:29D3  8bec           mov bp, sp
  F2B8:29D5  1e             push ds
  F2B8:29D6  b84000         mov ax, 0x40
  F2B8:29D9  8ed8           mov ds, ax
  F2B8:29DB  c606901601     mov byte ptr [0x1690], 1               ; reg_AC_new
  F2B8:29E0  c6069116ac     mov byte ptr [0x1691], 0xac
  F2B8:29E5  8b4606         mov ax, word ptr [bp + 6]
  F2B8:29E8  a39216         mov word ptr [0x1692], ax              ; reg_AC_value
  F2B8:29EB  b80100         mov ax, 1
  F2B8:29EE  1f             pop ds
  F2B8:29EF  5d             pop bp
  F2B8:29F0  cb             retf 

; ---------------- set_reg_AE   linear F5571
; register AE
; called from F000:08F4
set_reg_AE:
  F2B8:29F1  55             push bp
  F2B8:29F2  8bec           mov bp, sp
  F2B8:29F4  1e             push ds
  F2B8:29F5  b84000         mov ax, 0x40
  F2B8:29F8  8ed8           mov ds, ax
  F2B8:29FA  c606941601     mov byte ptr [0x1694], 1               ; reg_AE_new
  F2B8:29FF  c6069516ae     mov byte ptr [0x1695], 0xae
  F2B8:2A04  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2A07  a39616         mov word ptr [0x1696], ax              ; reg_AE_value
  F2B8:2A0A  b80100         mov ax, 1
  F2B8:2A0D  1f             pop ds
  F2B8:2A0E  5d             pop bp
  F2B8:2A0F  cb             retf 

; ---------------- set_reg_AF   linear F5590
; register AF
; called from F000:0903
set_reg_AF:
  F2B8:2A10  55             push bp
  F2B8:2A11  8bec           mov bp, sp
  F2B8:2A13  1e             push ds
  F2B8:2A14  b84000         mov ax, 0x40
  F2B8:2A17  8ed8           mov ds, ax
  F2B8:2A19  c606981601     mov byte ptr [0x1698], 1               ; reg_AF_new
  F2B8:2A1E  c6069916af     mov byte ptr [0x1699], 0xaf
  F2B8:2A23  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2A26  a39a16         mov word ptr [0x169a], ax              ; reg_AF_value
  F2B8:2A29  b80100         mov ax, 1
  F2B8:2A2C  1f             pop ds
  F2B8:2A2D  5d             pop bp
  F2B8:2A2E  cb             retf 

; ---------------- set_reg_A4   linear F55AF
; register A4
; called from F000:0975
set_reg_A4:
  F2B8:2A2F  55             push bp
  F2B8:2A30  8bec           mov bp, sp
  F2B8:2A32  1e             push ds
  F2B8:2A33  b84000         mov ax, 0x40
  F2B8:2A36  8ed8           mov ds, ax
  F2B8:2A38  c606a81501     mov byte ptr [0x15a8], 1               ; reg_A4_new
  F2B8:2A3D  c606a915a4     mov byte ptr [0x15a9], 0xa4
  F2B8:2A42  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2A45  a3aa15         mov word ptr [0x15aa], ax              ; reg_A4_value
  F2B8:2A48  b80100         mov ax, 1
  F2B8:2A4B  1f             pop ds
  F2B8:2A4C  5d             pop bp
  F2B8:2A4D  cb             retf 

; ---------------- set_reg_A6   linear F55CE
; register A6
; called from F000:095E
set_reg_A6:
  F2B8:2A4E  55             push bp
  F2B8:2A4F  8bec           mov bp, sp
  F2B8:2A51  1e             push ds
  F2B8:2A52  b84000         mov ax, 0x40
  F2B8:2A55  8ed8           mov ds, ax
  F2B8:2A57  c606ac1501     mov byte ptr [0x15ac], 1               ; reg_A6_new
  F2B8:2A5C  c606ad15a6     mov byte ptr [0x15ad], 0xa6
  F2B8:2A61  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2A64  a3ae15         mov word ptr [0x15ae], ax              ; reg_A6_value
  F2B8:2A67  b80100         mov ax, 1
  F2B8:2A6A  1f             pop ds
  F2B8:2A6B  5d             pop bp
  F2B8:2A6C  cb             retf 

; ---------------- set_reg_A7   linear F55ED
; register A7
; called from F000:096A
set_reg_A7:
  F2B8:2A6D  55             push bp
  F2B8:2A6E  8bec           mov bp, sp
  F2B8:2A70  1e             push ds
  F2B8:2A71  b84000         mov ax, 0x40
  F2B8:2A74  8ed8           mov ds, ax
  F2B8:2A76  c606b01501     mov byte ptr [0x15b0], 1               ; reg_A7_new
  F2B8:2A7B  c606b115a7     mov byte ptr [0x15b1], 0xa7
  F2B8:2A80  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2A83  a3b215         mov word ptr [0x15b2], ax              ; reg_A7_value
  F2B8:2A86  b80100         mov ax, 1
  F2B8:2A89  1f             pop ds
  F2B8:2A8A  5d             pop bp
  F2B8:2A8B  cb             retf 

; ---------------- set_reg_A8   linear F560C
; register A8
; called from F000:09E4
set_reg_A8:
  F2B8:2A8C  55             push bp
  F2B8:2A8D  8bec           mov bp, sp
  F2B8:2A8F  1e             push ds
  F2B8:2A90  b84000         mov ax, 0x40
  F2B8:2A93  8ed8           mov ds, ax
  F2B8:2A95  c606b41501     mov byte ptr [0x15b4], 1               ; reg_A8_new
  F2B8:2A9A  c606b515a8     mov byte ptr [0x15b5], 0xa8
  F2B8:2A9F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2AA2  a3b615         mov word ptr [0x15b6], ax              ; reg_A8_value
  F2B8:2AA5  b80100         mov ax, 1
  F2B8:2AA8  1f             pop ds
  F2B8:2AA9  5d             pop bp
  F2B8:2AAA  cb             retf 

; ---------------- set_reg_AA   linear F562B
; register AA
; called from F000:09CA
set_reg_AA:
  F2B8:2AAB  55             push bp
  F2B8:2AAC  8bec           mov bp, sp
  F2B8:2AAE  1e             push ds
  F2B8:2AAF  b84000         mov ax, 0x40
  F2B8:2AB2  8ed8           mov ds, ax
  F2B8:2AB4  c606b81501     mov byte ptr [0x15b8], 1               ; reg_AA_new
  F2B8:2AB9  c606b915aa     mov byte ptr [0x15b9], 0xaa
  F2B8:2ABE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2AC1  a3ba15         mov word ptr [0x15ba], ax              ; reg_AA_value
  F2B8:2AC4  b80100         mov ax, 1
  F2B8:2AC7  1f             pop ds
  F2B8:2AC8  5d             pop bp
  F2B8:2AC9  cb             retf 

; ---------------- set_reg_AB   linear F564A
; register AB
; called from F000:09D9
set_reg_AB:
  F2B8:2ACA  55             push bp
  F2B8:2ACB  8bec           mov bp, sp
  F2B8:2ACD  1e             push ds
  F2B8:2ACE  b84000         mov ax, 0x40
  F2B8:2AD1  8ed8           mov ds, ax
  F2B8:2AD3  c606bc1501     mov byte ptr [0x15bc], 1               ; reg_AB_new
  F2B8:2AD8  c606bd15ab     mov byte ptr [0x15bd], 0xab
  F2B8:2ADD  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2AE0  a3be15         mov word ptr [0x15be], ax              ; reg_AB_value
  F2B8:2AE3  b80100         mov ax, 1
  F2B8:2AE6  1f             pop ds
  F2B8:2AE7  5d             pop bp
  F2B8:2AE8  cb             retf 

; ---------------- set_reg_B0   linear F5669
; register B0
; called from F000:06E3
set_reg_B0:
  F2B8:2AE9  55             push bp
  F2B8:2AEA  8bec           mov bp, sp
  F2B8:2AEC  1e             push ds
  F2B8:2AED  b84000         mov ax, 0x40
  F2B8:2AF0  8ed8           mov ds, ax
  F2B8:2AF2  c606c01501     mov byte ptr [0x15c0], 1               ; reg_B0_new
  F2B8:2AF7  c606c115b0     mov byte ptr [0x15c1], 0xb0
  F2B8:2AFC  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2AFF  a3c215         mov word ptr [0x15c2], ax              ; reg_B0_value
  F2B8:2B02  b80100         mov ax, 1
  F2B8:2B05  1f             pop ds
  F2B8:2B06  5d             pop bp
  F2B8:2B07  cb             retf 

; ---------------- set_reg_B1   linear F5688
; register B1
; called from F000:0712
set_reg_B1:
  F2B8:2B08  55             push bp
  F2B8:2B09  8bec           mov bp, sp
  F2B8:2B0B  1e             push ds
  F2B8:2B0C  b84000         mov ax, 0x40
  F2B8:2B0F  8ed8           mov ds, ax
  F2B8:2B11  c606c41501     mov byte ptr [0x15c4], 1               ; reg_B1_new
  F2B8:2B16  c606c515b1     mov byte ptr [0x15c5], 0xb1
  F2B8:2B1B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2B1E  a3c615         mov word ptr [0x15c6], ax              ; reg_B1_value
  F2B8:2B21  b80100         mov ax, 1
  F2B8:2B24  1f             pop ds
  F2B8:2B25  5d             pop bp
  F2B8:2B26  cb             retf 

; ---------------- set_reg_B2   linear F56A7
; register B2
; called from F000:0741
set_reg_B2:
  F2B8:2B27  55             push bp
  F2B8:2B28  8bec           mov bp, sp
  F2B8:2B2A  1e             push ds
  F2B8:2B2B  b84000         mov ax, 0x40
  F2B8:2B2E  8ed8           mov ds, ax
  F2B8:2B30  c606c81501     mov byte ptr [0x15c8], 1               ; reg_B2_new
  F2B8:2B35  c606c915b2     mov byte ptr [0x15c9], 0xb2
  F2B8:2B3A  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2B3D  a3ca15         mov word ptr [0x15ca], ax              ; reg_B2_value
  F2B8:2B40  b80100         mov ax, 1
  F2B8:2B43  1f             pop ds
  F2B8:2B44  5d             pop bp
  F2B8:2B45  cb             retf 

; ---------------- set_reg_B3   linear F56C6
; register B3
; called from F000:0770
set_reg_B3:
  F2B8:2B46  55             push bp
  F2B8:2B47  8bec           mov bp, sp
  F2B8:2B49  1e             push ds
  F2B8:2B4A  b84000         mov ax, 0x40
  F2B8:2B4D  8ed8           mov ds, ax
  F2B8:2B4F  c606cc1501     mov byte ptr [0x15cc], 1               ; reg_B3_new
  F2B8:2B54  c606cd15b3     mov byte ptr [0x15cd], 0xb3
  F2B8:2B59  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2B5C  a3ce15         mov word ptr [0x15ce], ax              ; reg_B3_value
  F2B8:2B5F  b80100         mov ax, 1
  F2B8:2B62  1f             pop ds
  F2B8:2B63  5d             pop bp
  F2B8:2B64  cb             retf 

; ---------------- set_reg_B4_OL_WD   linear F56E5
; register B4
; called from F000:078F
set_reg_B4_OL_WD:
  F2B8:2B65  55             push bp
  F2B8:2B66  8bec           mov bp, sp
  F2B8:2B68  1e             push ds
  F2B8:2B69  b84000         mov ax, 0x40
  F2B8:2B6C  8ed8           mov ds, ax
  F2B8:2B6E  c606d01501     mov byte ptr [0x15d0], 1               ; reg_B4_new
  F2B8:2B73  c606d115b4     mov byte ptr [0x15d1], 0xb4
  F2B8:2B78  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2B7B  a3d215         mov word ptr [0x15d2], ax              ; reg_B4_value
  F2B8:2B7E  b80100         mov ax, 1
  F2B8:2B81  1f             pop ds
  F2B8:2B82  5d             pop bp
  F2B8:2B83  cb             retf 

; ---------------- set_reg_B5_ZsensorOff   linear F5704
; register B5
; called from F000:07DD
set_reg_B5_ZsensorOff:
  F2B8:2B84  55             push bp
  F2B8:2B85  8bec           mov bp, sp
  F2B8:2B87  1e             push ds
  F2B8:2B88  b84000         mov ax, 0x40
  F2B8:2B8B  8ed8           mov ds, ax
  F2B8:2B8D  c606d41501     mov byte ptr [0x15d4], 1               ; reg_B5_new
  F2B8:2B92  c606d515b5     mov byte ptr [0x15d5], 0xb5
  F2B8:2B97  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2B9A  a3d615         mov word ptr [0x15d6], ax              ; reg_B5_value
  F2B8:2B9D  b80100         mov ax, 1
  F2B8:2BA0  1f             pop ds
  F2B8:2BA1  5d             pop bp
  F2B8:2BA2  cb             retf 

; ---------------- set_reg_B6_ZsensorGain   linear F5723
; register B6
; called from F000:07E7
set_reg_B6_ZsensorGain:
  F2B8:2BA3  55             push bp
  F2B8:2BA4  8bec           mov bp, sp
  F2B8:2BA6  1e             push ds
  F2B8:2BA7  b84000         mov ax, 0x40
  F2B8:2BAA  8ed8           mov ds, ax
  F2B8:2BAC  c606d81501     mov byte ptr [0x15d8], 1               ; reg_B6_new
  F2B8:2BB1  c606d915b6     mov byte ptr [0x15d9], 0xb6
  F2B8:2BB6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2BB9  a3da15         mov word ptr [0x15da], ax              ; reg_B6_value
  F2B8:2BBC  b80100         mov ax, 1
  F2B8:2BBF  1f             pop ds
  F2B8:2BC0  5d             pop bp
  F2B8:2BC1  cb             retf 

; ---------------- set_reg_B7_VideoOff   linear F5742
; register B7
; called from F000:0813
set_reg_B7_VideoOff:
  F2B8:2BC2  55             push bp
  F2B8:2BC3  8bec           mov bp, sp
  F2B8:2BC5  1e             push ds
  F2B8:2BC6  b84000         mov ax, 0x40
  F2B8:2BC9  8ed8           mov ds, ax
  F2B8:2BCB  c606dc1501     mov byte ptr [0x15dc], 1               ; reg_B7_new
  F2B8:2BD0  c606dd15b7     mov byte ptr [0x15dd], 0xb7
  F2B8:2BD5  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2BD8  a3de15         mov word ptr [0x15de], ax              ; reg_B7_value
  F2B8:2BDB  b80100         mov ax, 1
  F2B8:2BDE  1f             pop ds
  F2B8:2BDF  5d             pop bp
  F2B8:2BE0  cb             retf 

; ---------------- set_reg_B8_VideoGain   linear F5761
; register B8
; called from F000:081D
set_reg_B8_VideoGain:
  F2B8:2BE1  55             push bp
  F2B8:2BE2  8bec           mov bp, sp
  F2B8:2BE4  1e             push ds
  F2B8:2BE5  b84000         mov ax, 0x40
  F2B8:2BE8  8ed8           mov ds, ax
  F2B8:2BEA  c606e01501     mov byte ptr [0x15e0], 1               ; reg_B8_new
  F2B8:2BEF  c606e115b8     mov byte ptr [0x15e1], 0xb8
  F2B8:2BF4  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2BF7  a3e215         mov word ptr [0x15e2], ax              ; reg_B8_value
  F2B8:2BFA  b80100         mov ax, 1
  F2B8:2BFD  1f             pop ds
  F2B8:2BFE  5d             pop bp
  F2B8:2BFF  cb             retf 

; ---------------- set_reg_BD_WdZsensor   linear F5780
; register BD
; called from F000:07B1
set_reg_BD_WdZsensor:
  F2B8:2C00  55             push bp
  F2B8:2C01  8bec           mov bp, sp
  F2B8:2C03  1e             push ds
  F2B8:2C04  b84000         mov ax, 0x40
  F2B8:2C07  8ed8           mov ds, ax
  F2B8:2C09  c606641601     mov byte ptr [0x1664], 1               ; reg_BD_new
  F2B8:2C0E  c6066516bd     mov byte ptr [0x1665], 0xbd
  F2B8:2C13  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2C16  a36616         mov word ptr [0x1666], ax              ; reg_BD_value
  F2B8:2C19  b80100         mov ax, 1
  F2B8:2C1C  1f             pop ds
  F2B8:2C1D  5d             pop bp
  F2B8:2C1E  cb             retf 

; ---------------- set_reg_B9_Zsensor_A_D   linear F579F
; register B9
; called from F000:0849
set_reg_B9_Zsensor_A_D:
  F2B8:2C1F  55             push bp
  F2B8:2C20  8bec           mov bp, sp
  F2B8:2C22  1e             push ds
  F2B8:2C23  b84000         mov ax, 0x40
  F2B8:2C26  8ed8           mov ds, ax
  F2B8:2C28  c606e81501     mov byte ptr [0x15e8], 1               ; reg_B9_new
  F2B8:2C2D  c606e915b9     mov byte ptr [0x15e9], 0xb9
  F2B8:2C32  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2C35  a3ea15         mov word ptr [0x15ea], ax              ; reg_B9_value
  F2B8:2C38  b80100         mov ax, 1
  F2B8:2C3B  1f             pop ds
  F2B8:2C3C  5d             pop bp
  F2B8:2C3D  cb             retf 

; ---------------- set_reg_BA_Video_A_D   linear F57BE
; register BA
; called from F000:0853
set_reg_BA_Video_A_D:
  F2B8:2C3E  55             push bp
  F2B8:2C3F  8bec           mov bp, sp
  F2B8:2C41  1e             push ds
  F2B8:2C42  b84000         mov ax, 0x40
  F2B8:2C45  8ed8           mov ds, ax
  F2B8:2C47  c606ec1501     mov byte ptr [0x15ec], 1               ; reg_BA_new
  F2B8:2C4C  c606ed15ba     mov byte ptr [0x15ed], 0xba
  F2B8:2C51  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2C54  a3ee15         mov word ptr [0x15ee], ax              ; reg_BA_value
  F2B8:2C57  b80100         mov ax, 1
  F2B8:2C5A  1f             pop ds
  F2B8:2C5B  5d             pop bp
  F2B8:2C5C  cb             retf 

; ---------------- set_reg_BB   linear F57DD
; register BB
; called from F000:0872
set_reg_BB:
  F2B8:2C5D  55             push bp
  F2B8:2C5E  8bec           mov bp, sp
  F2B8:2C60  1e             push ds
  F2B8:2C61  b84000         mov ax, 0x40
  F2B8:2C64  8ed8           mov ds, ax
  F2B8:2C66  c606041601     mov byte ptr [0x1604], 1               ; reg_BB_new
  F2B8:2C6B  c6060516bb     mov byte ptr [0x1605], 0xbb
  F2B8:2C70  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2C73  a30616         mov word ptr [0x1606], ax              ; reg_BB_value
  F2B8:2C76  b80100         mov ax, 1
  F2B8:2C79  1f             pop ds
  F2B8:2C7A  5d             pop bp
  F2B8:2C7B  cb             retf 

; ---------------- set_reg_BC   linear F57FC
; register BC
; called from F000:0891
set_reg_BC:
  F2B8:2C7C  55             push bp
  F2B8:2C7D  8bec           mov bp, sp
  F2B8:2C7F  1e             push ds
  F2B8:2C80  b84000         mov ax, 0x40
  F2B8:2C83  8ed8           mov ds, ax
  F2B8:2C85  c606081601     mov byte ptr [0x1608], 1               ; reg_BC_new
  F2B8:2C8A  c6060916bc     mov byte ptr [0x1609], 0xbc
  F2B8:2C8F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2C92  a30a16         mov word ptr [0x160a], ax              ; reg_BC_value
  F2B8:2C95  b80100         mov ax, 1
  F2B8:2C98  1f             pop ds
  F2B8:2C99  5d             pop bp
  F2B8:2C9A  cb             retf 

; ---------------- set_reg_C0_PRD_PHOTO   linear F581B
; register C0
; called from F000:15D8
set_reg_C0_PRD_PHOTO:
  F2B8:2C9B  55             push bp
  F2B8:2C9C  8bec           mov bp, sp
  F2B8:2C9E  1e             push ds
  F2B8:2C9F  b84000         mov ax, 0x40
  F2B8:2CA2  8ed8           mov ds, ax
  F2B8:2CA4  c606f01501     mov byte ptr [0x15f0], 1               ; reg_C0_new
  F2B8:2CA9  c606f115c0     mov byte ptr [0x15f1], 0xc0
  F2B8:2CAE  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2CB1  a3f215         mov word ptr [0x15f2], ax              ; reg_C0_value
  F2B8:2CB4  b80100         mov ax, 1
  F2B8:2CB7  1f             pop ds
  F2B8:2CB8  5d             pop bp
  F2B8:2CB9  cb             retf 

; ---------------- set_reg_C1_VideoPrinter   linear F583A
; register C1, marked new only if the value changes
; called from F2B8:11FE
set_reg_C1_VideoPrinter:
  F2B8:2CBA  55             push bp
  F2B8:2CBB  8bec           mov bp, sp
  F2B8:2CBD  1e             push ds
  F2B8:2CBE  b84000         mov ax, 0x40
  F2B8:2CC1  8ed8           mov ds, ax
  F2B8:2CC3  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2CC6  3b06f615       cmp ax, word ptr [0x15f6]              ; reg_C1_value
  F2B8:2CCA  7414           je loc_F2B8_2CE0
  F2B8:2CCC  c606f41501     mov byte ptr [0x15f4], 1               ; reg_C1_new
  F2B8:2CD1  c606f515c1     mov byte ptr [0x15f5], 0xc1
  F2B8:2CD6  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2CD9  a3f615         mov word ptr [0x15f6], ax              ; reg_C1_value
  F2B8:2CDC  b80100         mov ax, 1
  F2B8:2CDF  a92bc0         test ax, 0xc02b                        ; loc_F2B8_2CE0 is inside: sub ax, ax
  F2B8:2CE2  1f             pop ds
  F2B8:2CE3  5d             pop bp
  F2B8:2CE4  cb             retf 

; ---------------- set_reg_D0_V_BLK   linear F5865
; register D0
; called from F243:0284
set_reg_D0_V_BLK:
  F2B8:2CE5  55             push bp
  F2B8:2CE6  8bec           mov bp, sp
  F2B8:2CE8  1e             push ds
  F2B8:2CE9  b84000         mov ax, 0x40
  F2B8:2CEC  8ed8           mov ds, ax
  F2B8:2CEE  c606f81501     mov byte ptr [0x15f8], 1               ; reg_D0_new
  F2B8:2CF3  c606f915d0     mov byte ptr [0x15f9], 0xd0
  F2B8:2CF8  c706fa150100   mov word ptr [0x15fa], 1               ; reg_D0_value
  F2B8:2CFE  1f             pop ds
  F2B8:2CFF  5d             pop bp
  F2B8:2D00  cb             retf 

; ---------------- set_reg_D1   linear F5881
; register D1
; called from F2B8:004F
set_reg_D1:
  F2B8:2D01  55             push bp
  F2B8:2D02  8bec           mov bp, sp
  F2B8:2D04  1e             push ds
  F2B8:2D05  b84000         mov ax, 0x40
  F2B8:2D08  8ed8           mov ds, ax
  F2B8:2D0A  c606001601     mov byte ptr [0x1600], 1               ; reg_D1_new
  F2B8:2D0F  c6060116d1     mov byte ptr [0x1601], 0xd1
  F2B8:2D14  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2D17  a30216         mov word ptr [0x1602], ax              ; reg_D1_value
  F2B8:2D1A  1f             pop ds
  F2B8:2D1B  5d             pop bp
  F2B8:2D1C  cb             retf 

; ---------------- set_reg_F3_PcdStatus   linear F589D
; register F3
; called from F000:1C44
set_reg_F3_PcdStatus:
  F2B8:2D1D  55             push bp
  F2B8:2D1E  8bec           mov bp, sp
  F2B8:2D20  1e             push ds
  F2B8:2D21  b84000         mov ax, 0x40
  F2B8:2D24  8ed8           mov ds, ax
  F2B8:2D26  c606281601     mov byte ptr [0x1628], 1               ; reg_F3_new
  F2B8:2D2B  c6062916f3     mov byte ptr [0x1629], 0xf3
  F2B8:2D30  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2D33  a32a16         mov word ptr [0x162a], ax              ; reg_F3_value
  F2B8:2D36  1f             pop ds
  F2B8:2D37  5d             pop bp
  F2B8:2D38  cb             retf 

; ---------------- set_reg_F2_PcdMode   linear F58B9
; register F2
; called from F000:1C2F
set_reg_F2_PcdMode:
  F2B8:2D39  55             push bp
  F2B8:2D3A  8bec           mov bp, sp
  F2B8:2D3C  1e             push ds
  F2B8:2D3D  b84000         mov ax, 0x40
  F2B8:2D40  8ed8           mov ds, ax
  F2B8:2D42  c6062c1601     mov byte ptr [0x162c], 1               ; reg_F2_new
  F2B8:2D47  c6062d16f2     mov byte ptr [0x162d], 0xf2
  F2B8:2D4C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2D4F  a32e16         mov word ptr [0x162e], ax              ; reg_F2_value
  F2B8:2D52  1f             pop ds
  F2B8:2D53  5d             pop bp
  F2B8:2D54  cb             retf 

; ---------------- set_reg_F4_PcdWarning   linear F58D5
; register F4
; called from F000:1C4F
set_reg_F4_PcdWarning:
  F2B8:2D55  55             push bp
  F2B8:2D56  8bec           mov bp, sp
  F2B8:2D58  1e             push ds
  F2B8:2D59  b84000         mov ax, 0x40
  F2B8:2D5C  8ed8           mov ds, ax
  F2B8:2D5E  c606301601     mov byte ptr [0x1630], 1               ; reg_F4_new
  F2B8:2D63  c6063116f4     mov byte ptr [0x1631], 0xf4
  F2B8:2D68  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2D6B  a33216         mov word ptr [0x1632], ax              ; reg_F4_value
  F2B8:2D6E  1f             pop ds
  F2B8:2D6F  5d             pop bp
  F2B8:2D70  cb             retf 

; ---------------- set_reg_F0_VsitfStatus   linear F58F1
; register F0
; called from F000:1C91
set_reg_F0_VsitfStatus:
  F2B8:2D71  55             push bp
  F2B8:2D72  8bec           mov bp, sp
  F2B8:2D74  1e             push ds
  F2B8:2D75  b84000         mov ax, 0x40
  F2B8:2D78  8ed8           mov ds, ax
  F2B8:2D7A  c6060c1601     mov byte ptr [0x160c], 1               ; reg_F0_new
  F2B8:2D7F  c6060d16f0     mov byte ptr [0x160d], 0xf0
  F2B8:2D84  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2D87  a30e16         mov word ptr [0x160e], ax              ; reg_F0_value
  F2B8:2D8A  1f             pop ds
  F2B8:2D8B  5d             pop bp
  F2B8:2D8C  cb             retf 

; ---------------- set_reg_F1_VentLockMode   linear F590D
; register F1
; called from F000:1C81
set_reg_F1_VentLockMode:
  F2B8:2D8D  55             push bp
  F2B8:2D8E  8bec           mov bp, sp
  F2B8:2D90  1e             push ds
  F2B8:2D91  b84000         mov ax, 0x40
  F2B8:2D94  8ed8           mov ds, ax
  F2B8:2D96  c606101601     mov byte ptr [0x1610], 1               ; reg_F1_new
  F2B8:2D9B  c6061116f1     mov byte ptr [0x1611], 0xf1
  F2B8:2DA0  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2DA3  a31216         mov word ptr [0x1612], ax              ; reg_F1_value
  F2B8:2DA6  1f             pop ds
  F2B8:2DA7  5d             pop bp
  F2B8:2DA8  cb             retf 

; ---------------- set_reg_C2_EsitfStatus   linear F5929
; register C2
; called from F000:1D08
set_reg_C2_EsitfStatus:
  F2B8:2DA9  55             push bp
  F2B8:2DAA  8bec           mov bp, sp
  F2B8:2DAC  1e             push ds
  F2B8:2DAD  b84000         mov ax, 0x40
  F2B8:2DB0  8ed8           mov ds, ax
  F2B8:2DB2  c606141601     mov byte ptr [0x1614], 1               ; reg_C2_new
  F2B8:2DB7  c6061516c2     mov byte ptr [0x1615], 0xc2
  F2B8:2DBC  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2DBF  a31616         mov word ptr [0x1616], ax              ; reg_C2_value
  F2B8:2DC2  1f             pop ds
  F2B8:2DC3  5d             pop bp
  F2B8:2DC4  cb             retf 

; ---------------- set_reg_C3_EsitfExt   linear F5945
; register C3
; called from F000:1CDD
set_reg_C3_EsitfExt:
  F2B8:2DC5  55             push bp
  F2B8:2DC6  8bec           mov bp, sp
  F2B8:2DC8  1e             push ds
  F2B8:2DC9  b84000         mov ax, 0x40
  F2B8:2DCC  8ed8           mov ds, ax
  F2B8:2DCE  c606181601     mov byte ptr [0x1618], 1               ; reg_C3_new
  F2B8:2DD3  c6061916c3     mov byte ptr [0x1619], 0xc3
  F2B8:2DD8  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2DDB  a31a16         mov word ptr [0x161a], ax              ; reg_C3_value
  F2B8:2DDE  1f             pop ds
  F2B8:2DDF  5d             pop bp
  F2B8:2DE0  cb             retf 

; ---------------- set_reg_C4_EsitfCh   linear F5961
; register C4
; called from F000:1CEC
set_reg_C4_EsitfCh:
  F2B8:2DE1  55             push bp
  F2B8:2DE2  8bec           mov bp, sp
  F2B8:2DE4  1e             push ds
  F2B8:2DE5  b84000         mov ax, 0x40
  F2B8:2DE8  8ed8           mov ds, ax
  F2B8:2DEA  c6061c1601     mov byte ptr [0x161c], 1               ; reg_C4_new
  F2B8:2DEF  c6061d16c4     mov byte ptr [0x161d], 0xc4
  F2B8:2DF4  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2DF7  a31e16         mov word ptr [0x161e], ax              ; reg_C4_value
  F2B8:2DFA  1f             pop ds
  F2B8:2DFB  5d             pop bp
  F2B8:2DFC  cb             retf 

; ---------------- set_reg_C5_EsitfPort   linear F597D
; register C5
; called from F000:1D29
set_reg_C5_EsitfPort:
  F2B8:2DFD  55             push bp
  F2B8:2DFE  8bec           mov bp, sp
  F2B8:2E00  1e             push ds
  F2B8:2E01  b84000         mov ax, 0x40
  F2B8:2E04  8ed8           mov ds, ax
  F2B8:2E06  c606201601     mov byte ptr [0x1620], 1               ; reg_C5_new
  F2B8:2E0B  c6062116c5     mov byte ptr [0x1621], 0xc5
  F2B8:2E10  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2E13  a32216         mov word ptr [0x1622], ax              ; reg_C5_value
  F2B8:2E16  1f             pop ds
  F2B8:2E17  5d             pop bp
  F2B8:2E18  cb             retf 

; ---------------- set_reg_C6_EsitfErr   linear F5999
; register C6 = 1: the external scan board refused (message 75EF)
; called from F000:1CFD
set_reg_C6_EsitfErr:
  F2B8:2E19  55             push bp
  F2B8:2E1A  8bec           mov bp, sp
  F2B8:2E1C  1e             push ds
  F2B8:2E1D  b84000         mov ax, 0x40
  F2B8:2E20  8ed8           mov ds, ax
  F2B8:2E22  c606241601     mov byte ptr [0x1624], 1               ; reg_C6_new
  F2B8:2E27  c6062516c6     mov byte ptr [0x1625], 0xc6
  F2B8:2E2C  c70626160100   mov word ptr [0x1626], 1               ; reg_C6_value
  F2B8:2E32  1f             pop ds
  F2B8:2E33  5d             pop bp
  F2B8:2E34  cb             retf 

; ---------------- set_reg_D4_BcxMode   linear F59B5
; register D4
; called from F000:1B34
set_reg_D4_BcxMode:
  F2B8:2E35  55             push bp
  F2B8:2E36  8bec           mov bp, sp
  F2B8:2E38  1e             push ds
  F2B8:2E39  b84000         mov ax, 0x40
  F2B8:2E3C  8ed8           mov ds, ax
  F2B8:2E3E  c606381601     mov byte ptr [0x1638], 1               ; reg_D4_new
  F2B8:2E43  c6063916d4     mov byte ptr [0x1639], 0xd4
  F2B8:2E48  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2E4B  a33a16         mov word ptr [0x163a], ax              ; reg_D4_value
  F2B8:2E4E  1f             pop ds
  F2B8:2E4F  5d             pop bp
  F2B8:2E50  cb             retf 

; ---------------- set_reg_D5_BcxPosMode   linear F59D1
; register D5
; called from F000:1B47
set_reg_D5_BcxPosMode:
  F2B8:2E51  55             push bp
  F2B8:2E52  8bec           mov bp, sp
  F2B8:2E54  1e             push ds
  F2B8:2E55  b84000         mov ax, 0x40
  F2B8:2E58  8ed8           mov ds, ax
  F2B8:2E5A  c6063c1601     mov byte ptr [0x163c], 1               ; reg_D5_new
  F2B8:2E5F  c6063d16d5     mov byte ptr [0x163d], 0xd5
  F2B8:2E64  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2E67  a33e16         mov word ptr [0x163e], ax              ; reg_D5_value
  F2B8:2E6A  1f             pop ds
  F2B8:2E6B  5d             pop bp
  F2B8:2E6C  cb             retf 

; ---------------- set_reg_D6_BcxCh   linear F59ED
; register D6
; called from F000:1B5A
set_reg_D6_BcxCh:
  F2B8:2E6D  55             push bp
  F2B8:2E6E  8bec           mov bp, sp
  F2B8:2E70  1e             push ds
  F2B8:2E71  b84000         mov ax, 0x40
  F2B8:2E74  8ed8           mov ds, ax
  F2B8:2E76  c606401601     mov byte ptr [0x1640], 1               ; reg_D6_new
  F2B8:2E7B  c6064116d6     mov byte ptr [0x1641], 0xd6
  F2B8:2E80  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2E83  a34216         mov word ptr [0x1642], ax              ; reg_D6_value
  F2B8:2E86  1f             pop ds
  F2B8:2E87  5d             pop bp
  F2B8:2E88  cb             retf 

; ---------------- set_reg_D7_BcxSignal   linear F5A09
; register D7
; called from F000:1B6C
set_reg_D7_BcxSignal:
  F2B8:2E89  55             push bp
  F2B8:2E8A  8bec           mov bp, sp
  F2B8:2E8C  1e             push ds
  F2B8:2E8D  b84000         mov ax, 0x40
  F2B8:2E90  8ed8           mov ds, ax
  F2B8:2E92  c606441601     mov byte ptr [0x1644], 1               ; reg_D7_new
  F2B8:2E97  c6064516d7     mov byte ptr [0x1645], 0xd7
  F2B8:2E9C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2E9F  a34616         mov word ptr [0x1646], ax              ; reg_D7_value
  F2B8:2EA2  1f             pop ds
  F2B8:2EA3  5d             pop bp
  F2B8:2EA4  cb             retf 

; ---------------- set_reg_D8_BcxTime   linear F5A25
; register D8
; called from F000:1B7A
set_reg_D8_BcxTime:
  F2B8:2EA5  55             push bp
  F2B8:2EA6  8bec           mov bp, sp
  F2B8:2EA8  1e             push ds
  F2B8:2EA9  b84000         mov ax, 0x40
  F2B8:2EAC  8ed8           mov ds, ax
  F2B8:2EAE  c606481601     mov byte ptr [0x1648], 1               ; reg_D8_new
  F2B8:2EB3  c6064916d8     mov byte ptr [0x1649], 0xd8
  F2B8:2EB8  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2EBB  a34a16         mov word ptr [0x164a], ax              ; reg_D8_value
  F2B8:2EBE  1f             pop ds
  F2B8:2EBF  5d             pop bp
  F2B8:2EC0  cb             retf 

; ---------------- set_reg_D3_BcxStatus   linear F5A41
; register D3
; called from F000:1B85
set_reg_D3_BcxStatus:
  F2B8:2EC1  55             push bp
  F2B8:2EC2  8bec           mov bp, sp
  F2B8:2EC4  1e             push ds
  F2B8:2EC5  b84000         mov ax, 0x40
  F2B8:2EC8  8ed8           mov ds, ax
  F2B8:2ECA  c606341601     mov byte ptr [0x1634], 1               ; reg_D3_new
  F2B8:2ECF  c6063516d3     mov byte ptr [0x1635], 0xd3
  F2B8:2ED4  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2ED7  a33616         mov word ptr [0x1636], ax              ; reg_D3_value
  F2B8:2EDA  1f             pop ds
  F2B8:2EDB  5d             pop bp
  F2B8:2EDC  cb             retf 

; ---------------- set_reg_D2_BcxLsp   linear F5A5D
; register D2
; called from F000:1BF5
set_reg_D2_BcxLsp:
  F2B8:2EDD  55             push bp
  F2B8:2EDE  8bec           mov bp, sp
  F2B8:2EE0  1e             push ds
  F2B8:2EE1  b84000         mov ax, 0x40
  F2B8:2EE4  8ed8           mov ds, ax
  F2B8:2EE6  c6064c1601     mov byte ptr [0x164c], 1               ; reg_D2_new
  F2B8:2EEB  c6064d16d2     mov byte ptr [0x164d], 0xd2
  F2B8:2EF0  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2EF3  a34e16         mov word ptr [0x164e], ax              ; reg_D2_value
  F2B8:2EF6  1f             pop ds
  F2B8:2EF7  5d             pop bp
  F2B8:2EF8  cb             retf 

; ---------------- set_reg_DA_BcxHorGain   linear F5A79
; register DA
; called from F000:1B93
set_reg_DA_BcxHorGain:
  F2B8:2EF9  55             push bp
  F2B8:2EFA  8bec           mov bp, sp
  F2B8:2EFC  1e             push ds
  F2B8:2EFD  b84000         mov ax, 0x40
  F2B8:2F00  8ed8           mov ds, ax
  F2B8:2F02  c6065c1601     mov byte ptr [0x165c], 1               ; reg_DA_new
  F2B8:2F07  c6065d16da     mov byte ptr [0x165d], 0xda
  F2B8:2F0C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2F0F  a35e16         mov word ptr [0x165e], ax              ; reg_DA_value
  F2B8:2F12  1f             pop ds
  F2B8:2F13  5d             pop bp
  F2B8:2F14  cb             retf 

; ---------------- set_reg_DB_BcxVertGain   linear F5A95
; register DB
; called from F000:1BA1
set_reg_DB_BcxVertGain:
  F2B8:2F15  55             push bp
  F2B8:2F16  8bec           mov bp, sp
  F2B8:2F18  1e             push ds
  F2B8:2F19  b84000         mov ax, 0x40
  F2B8:2F1C  8ed8           mov ds, ax
  F2B8:2F1E  c606601601     mov byte ptr [0x1660], 1               ; reg_DB_new
  F2B8:2F23  c6066116db     mov byte ptr [0x1661], 0xdb
  F2B8:2F28  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2F2B  a36216         mov word ptr [0x1662], ax              ; reg_DB_value
  F2B8:2F2E  1f             pop ds
  F2B8:2F2F  5d             pop bp
  F2B8:2F30  cb             retf 

; ---------------- set_reg_DC_BcxHorOffset   linear F5AB1
; register DC
; called from F000:1BAF
set_reg_DC_BcxHorOffset:
  F2B8:2F31  55             push bp
  F2B8:2F32  8bec           mov bp, sp
  F2B8:2F34  1e             push ds
  F2B8:2F35  b84000         mov ax, 0x40
  F2B8:2F38  8ed8           mov ds, ax
  F2B8:2F3A  c606541601     mov byte ptr [0x1654], 1               ; reg_DC_new
  F2B8:2F3F  c6065516dc     mov byte ptr [0x1655], 0xdc
  F2B8:2F44  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2F47  a35616         mov word ptr [0x1656], ax              ; reg_DC_value
  F2B8:2F4A  1f             pop ds
  F2B8:2F4B  5d             pop bp
  F2B8:2F4C  cb             retf 

; ---------------- set_reg_DD_BcxVertOffset   linear F5ACD
; register DD
; called from F000:1BBD
set_reg_DD_BcxVertOffset:
  F2B8:2F4D  55             push bp
  F2B8:2F4E  8bec           mov bp, sp
  F2B8:2F50  1e             push ds
  F2B8:2F51  b84000         mov ax, 0x40
  F2B8:2F54  8ed8           mov ds, ax
  F2B8:2F56  c606581601     mov byte ptr [0x1658], 1               ; reg_DD_new
  F2B8:2F5B  c6065916dd     mov byte ptr [0x1659], 0xdd
  F2B8:2F60  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2F63  a35a16         mov word ptr [0x165a], ax              ; reg_DD_value
  F2B8:2F66  1f             pop ds
  F2B8:2F67  5d             pop bp
  F2B8:2F68  cb             retf 

; ---------------- set_reg_19_FilaMode   linear F5AE9
; register 19
; called from F000:1DAE
set_reg_19_FilaMode:
  F2B8:2F69  55             push bp
  F2B8:2F6A  8bec           mov bp, sp
  F2B8:2F6C  1e             push ds
  F2B8:2F6D  b84000         mov ax, 0x40
  F2B8:2F70  8ed8           mov ds, ax
  F2B8:2F72  c606701601     mov byte ptr [0x1670], 1               ; reg_19_new
  F2B8:2F77  c606711619     mov byte ptr [0x1671], 0x19
  F2B8:2F7C  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2F7F  a37216         mov word ptr [0x1672], ax              ; reg_19_value
  F2B8:2F82  1f             pop ds
  F2B8:2F83  5d             pop bp
  F2B8:2F84  cb             retf 

; ---------------- send_reg_19_answer   linear F5B05
; Bus answer 7700 or 7701: the filament mode, asked with 77FF
; called from F000:1E37
send_reg_19_answer:
  F2B8:2F85  55             push bp
  F2B8:2F86  8bec           mov bp, sp
  F2B8:2F88  1e             push ds
  F2B8:2F89  b84000         mov ax, 0x40
  F2B8:2F8C  8ed8           mov ds, ax
  F2B8:2F8E  833e721600     cmp word ptr [0x1672], 0               ; reg_19_value
  F2B8:2F93  7505           jne loc_F2B8_2F9A
  F2B8:2F95  b80077         mov ax, 0x7700
  F2B8:2F98  eb03           jmp loc_F2B8_2F9D
loc_F2B8_2F9A:
  F2B8:2F9A  b80177         mov ax, 0x7701
loc_F2B8_2F9D:
  F2B8:2F9D  50             push ax
  F2B8:2F9E  9a0a0097f8     lcall bus_send_2
  F2B8:2FA3  44             inc sp
  F2B8:2FA4  44             inc sp
  F2B8:2FA5  1f             pop ds
  F2B8:2FA6  5d             pop bp
  F2B8:2FA7  cb             retf 

; ---------------- set_reg_E9_VT1   linear F5B28
; register E9
; called from F000:1DC1
set_reg_E9_VT1:
  F2B8:2FA8  55             push bp
  F2B8:2FA9  8bec           mov bp, sp
  F2B8:2FAB  1e             push ds
  F2B8:2FAC  b84000         mov ax, 0x40
  F2B8:2FAF  8ed8           mov ds, ax
  F2B8:2FB1  c606741601     mov byte ptr [0x1674], 1               ; reg_E9_new
  F2B8:2FB6  c6067516e9     mov byte ptr [0x1675], 0xe9
  F2B8:2FBB  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2FBE  a37616         mov word ptr [0x1676], ax              ; reg_E9_value
  F2B8:2FC1  1f             pop ds
  F2B8:2FC2  5d             pop bp
  F2B8:2FC3  cb             retf 

; ---------------- set_reg_EA_VT3   linear F5B44
; register EA
; called from F000:1DD4
set_reg_EA_VT3:
  F2B8:2FC4  55             push bp
  F2B8:2FC5  8bec           mov bp, sp
  F2B8:2FC7  1e             push ds
  F2B8:2FC8  b84000         mov ax, 0x40
  F2B8:2FCB  8ed8           mov ds, ax
  F2B8:2FCD  c606781601     mov byte ptr [0x1678], 1               ; reg_EA_new
  F2B8:2FD2  c6067916ea     mov byte ptr [0x1679], 0xea
  F2B8:2FD7  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2FDA  a37a16         mov word ptr [0x167a], ax              ; reg_EA_value
  F2B8:2FDD  1f             pop ds
  F2B8:2FDE  5d             pop bp
  F2B8:2FDF  cb             retf 

; ---------------- set_reg_EB_ChamberPressure   linear F5B60
; register EB
; called from F000:1DE7
set_reg_EB_ChamberPressure:
  F2B8:2FE0  55             push bp
  F2B8:2FE1  8bec           mov bp, sp
  F2B8:2FE3  1e             push ds
  F2B8:2FE4  b84000         mov ax, 0x40
  F2B8:2FE7  8ed8           mov ds, ax
  F2B8:2FE9  c6067c1601     mov byte ptr [0x167c], 1               ; reg_EB_new
  F2B8:2FEE  c6067d16eb     mov byte ptr [0x167d], 0xeb
  F2B8:2FF3  8b4606         mov ax, word ptr [bp + 6]
  F2B8:2FF6  a37e16         mov word ptr [0x167e], ax              ; reg_EB_value
  F2B8:2FF9  1f             pop ds
  F2B8:2FFA  5d             pop bp
  F2B8:2FFB  cb             retf 

; ---------------- set_reg_EC_GunPressure   linear F5B7C
; register EC
; called from F000:1DFA
set_reg_EC_GunPressure:
  F2B8:2FFC  55             push bp
  F2B8:2FFD  8bec           mov bp, sp
  F2B8:2FFF  1e             push ds
  F2B8:3000  b84000         mov ax, 0x40
  F2B8:3003  8ed8           mov ds, ax
  F2B8:3005  c606801601     mov byte ptr [0x1680], 1               ; reg_EC_new
  F2B8:300A  c6068116ec     mov byte ptr [0x1681], 0xec
  F2B8:300F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3012  a38216         mov word ptr [0x1682], ax              ; reg_EC_value
  F2B8:3015  1f             pop ds
  F2B8:3016  5d             pop bp
  F2B8:3017  cb             retf 

; ---------------- set_reg_ED_SipMode   linear F5B98
; register ED
; called from F000:1E0C
set_reg_ED_SipMode:
  F2B8:3018  55             push bp
  F2B8:3019  8bec           mov bp, sp
  F2B8:301B  1e             push ds
  F2B8:301C  b84000         mov ax, 0x40
  F2B8:301F  8ed8           mov ds, ax
  F2B8:3021  c606841601     mov byte ptr [0x1684], 1               ; reg_ED_new
  F2B8:3026  c6068516ed     mov byte ptr [0x1685], 0xed
  F2B8:302B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:302E  a38616         mov word ptr [0x1686], ax              ; reg_ED_value
  F2B8:3031  1f             pop ds
  F2B8:3032  5d             pop bp
  F2B8:3033  cb             retf 

; ---------------- set_reg_EE_SipPowerMode   linear F5BB4
; register EE
; called from F000:1E1E
set_reg_EE_SipPowerMode:
  F2B8:3034  55             push bp
  F2B8:3035  8bec           mov bp, sp
  F2B8:3037  1e             push ds
  F2B8:3038  b84000         mov ax, 0x40
  F2B8:303B  8ed8           mov ds, ax
  F2B8:303D  c606881601     mov byte ptr [0x1688], 1               ; reg_EE_new
  F2B8:3042  c6068916ee     mov byte ptr [0x1689], 0xee
  F2B8:3047  8b4606         mov ax, word ptr [bp + 6]
  F2B8:304A  a38a16         mov word ptr [0x168a], ax              ; reg_EE_value
  F2B8:304D  1f             pop ds
  F2B8:304E  5d             pop bp
  F2B8:304F  cb             retf 

; ---------------- set_reg_EF_UHV_ProtectionMode   linear F5BD0
; register EF
; called from F000:1E30
set_reg_EF_UHV_ProtectionMode:
  F2B8:3050  55             push bp
  F2B8:3051  8bec           mov bp, sp
  F2B8:3053  1e             push ds
  F2B8:3054  b84000         mov ax, 0x40
  F2B8:3057  8ed8           mov ds, ax
  F2B8:3059  c6068c1601     mov byte ptr [0x168c], 1               ; reg_EF_new
  F2B8:305E  c6068d16ef     mov byte ptr [0x168d], 0xef
  F2B8:3063  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3066  a38e16         mov word ptr [0x168e], ax              ; reg_EF_value
  F2B8:3069  1f             pop ds
  F2B8:306A  5d             pop bp
  F2B8:306B  cb             retf 

; ---------------- set_reg_25_EmpMode   linear F5BEC
; register 25
; called from F000:1E4D
set_reg_25_EmpMode:
  F2B8:306C  55             push bp
  F2B8:306D  8bec           mov bp, sp
  F2B8:306F  1e             push ds
  F2B8:3070  b84000         mov ax, 0x40
  F2B8:3073  8ed8           mov ds, ax
  F2B8:3075  c606e01601     mov byte ptr [0x16e0], 1               ; reg_25_new
  F2B8:307A  c606e11625     mov byte ptr [0x16e1], 0x25
  F2B8:307F  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3082  a3e216         mov word ptr [0x16e2], ax              ; reg_25_value
  F2B8:3085  1f             pop ds
  F2B8:3086  5d             pop bp
  F2B8:3087  cb             retf 

; ---------------- set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp   linear F5C08
; register FC
; called from F000:1EB5
set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp:
  F2B8:3088  55             push bp
  F2B8:3089  8bec           mov bp, sp
  F2B8:308B  1e             push ds
  F2B8:308C  b84000         mov ax, 0x40
  F2B8:308F  8ed8           mov ds, ax
  F2B8:3091  c606b41601     mov byte ptr [0x16b4], 1               ; reg_FC_new
  F2B8:3096  c606b516fc     mov byte ptr [0x16b5], 0xfc
  F2B8:309B  8b4606         mov ax, word ptr [bp + 6]
  F2B8:309E  a3b616         mov word ptr [0x16b6], ax              ; reg_FC_value
  F2B8:30A1  1f             pop ds
  F2B8:30A2  5d             pop bp
  F2B8:30A3  cb             retf 

; ---------------- send_reg_78_answer   linear F5C24
; Bus answer 7800 to 7803: the stored mode, asked with 78FF
; called from F000:1EBE
send_reg_78_answer:
  F2B8:30A4  55             push bp
  F2B8:30A5  8bec           mov bp, sp
  F2B8:30A7  1e             push ds
  F2B8:30A8  b84000         mov ax, 0x40
  F2B8:30AB  8ed8           mov ds, ax
  F2B8:30AD  833eb61600     cmp word ptr [0x16b6], 0               ; reg_FC_value
  F2B8:30B2  7505           jne loc_F2B8_30B9
  F2B8:30B4  b80078         mov ax, 0x7800
  F2B8:30B7  eb22           jmp loc_F2B8_30DB
loc_F2B8_30B9:
  F2B8:30B9  833eb61601     cmp word ptr [0x16b6], 1               ; reg_FC_value
  F2B8:30BE  7505           jne loc_F2B8_30C5
  F2B8:30C0  b80178         mov ax, 0x7801
  F2B8:30C3  eb16           jmp loc_F2B8_30DB
loc_F2B8_30C5:
  F2B8:30C5  833eb61602     cmp word ptr [0x16b6], 2               ; reg_FC_value
  F2B8:30CA  7505           jne loc_F2B8_30D1
  F2B8:30CC  b80278         mov ax, 0x7802
  F2B8:30CF  eb0a           jmp loc_F2B8_30DB
loc_F2B8_30D1:
  F2B8:30D1  833eb61603     cmp word ptr [0x16b6], 3               ; reg_FC_value
  F2B8:30D6  750b           jne loc_F2B8_30E3
  F2B8:30D8  b80378         mov ax, 0x7803
loc_F2B8_30DB:
  F2B8:30DB  50             push ax
  F2B8:30DC  9a0a0097f8     lcall bus_send_2
  F2B8:30E1  44             inc sp
  F2B8:30E2  44             inc sp
loc_F2B8_30E3:
  F2B8:30E3  1f             pop ds
  F2B8:30E4  5d             pop bp
  F2B8:30E5  cb             retf 

; ---------------- set_reg_C7_AGB   linear F5C66
; register C7
; called from F000:1F0C
set_reg_C7_AGB:
  F2B8:30E6  55             push bp
  F2B8:30E7  8bec           mov bp, sp
  F2B8:30E9  1e             push ds
  F2B8:30EA  b84000         mov ax, 0x40
  F2B8:30ED  8ed8           mov ds, ax
  F2B8:30EF  c606b81601     mov byte ptr [0x16b8], 1               ; reg_C7_new
  F2B8:30F4  c606b916c7     mov byte ptr [0x16b9], 0xc7
  F2B8:30F9  8b4606         mov ax, word ptr [bp + 6]
  F2B8:30FC  a3ba16         mov word ptr [0x16ba], ax              ; reg_C7_value
  F2B8:30FF  1f             pop ds
  F2B8:3100  5d             pop bp
  F2B8:3101  cb             retf 

; ---------------- set_reg_C8_OLWD_AdjMode   linear F5C82
; register C8
; called from F000:1F21
set_reg_C8_OLWD_AdjMode:
  F2B8:3102  55             push bp
  F2B8:3103  8bec           mov bp, sp
  F2B8:3105  1e             push ds
  F2B8:3106  b84000         mov ax, 0x40
  F2B8:3109  8ed8           mov ds, ax
  F2B8:310B  c606bc1601     mov byte ptr [0x16bc], 1               ; reg_C8_new
  F2B8:3110  c606bd16c8     mov byte ptr [0x16bd], 0xc8
  F2B8:3115  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3118  a3be16         mov word ptr [0x16be], ax              ; reg_C8_value
  F2B8:311B  1f             pop ds
  F2B8:311C  5d             pop bp
  F2B8:311D  cb             retf 

; ---------------- set_reg_C9_AD_AdjMode   linear F5C9E
; register C9
; called from F000:1F36
set_reg_C9_AD_AdjMode:
  F2B8:311E  55             push bp
  F2B8:311F  8bec           mov bp, sp
  F2B8:3121  1e             push ds
  F2B8:3122  b84000         mov ax, 0x40
  F2B8:3125  8ed8           mov ds, ax
  F2B8:3127  c606c01601     mov byte ptr [0x16c0], 1               ; reg_C9_new
  F2B8:312C  c606c116c9     mov byte ptr [0x16c1], 0xc9
  F2B8:3131  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3134  a3c216         mov word ptr [0x16c2], ax              ; reg_C9_value
  F2B8:3137  1f             pop ds
  F2B8:3138  5d             pop bp
  F2B8:3139  cb             retf 

; ---------------- set_reg_CA_Zsensor_AdjMode   linear F5CBA
; register CA
; called from F000:1F4B
set_reg_CA_Zsensor_AdjMode:
  F2B8:313A  55             push bp
  F2B8:313B  8bec           mov bp, sp
  F2B8:313D  1e             push ds
  F2B8:313E  b84000         mov ax, 0x40
  F2B8:3141  8ed8           mov ds, ax
  F2B8:3143  c606c41601     mov byte ptr [0x16c4], 1               ; reg_CA_new
  F2B8:3148  c606c516ca     mov byte ptr [0x16c5], 0xca
  F2B8:314D  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3150  a3c616         mov word ptr [0x16c6], ax              ; reg_CA_value
  F2B8:3153  1f             pop ds
  F2B8:3154  5d             pop bp
  F2B8:3155  cb             retf 

; ---------------- set_reg_CB_StigXWobbMode   linear F5CD6
; register CB
; called from F000:1F60
set_reg_CB_StigXWobbMode:
  F2B8:3156  55             push bp
  F2B8:3157  8bec           mov bp, sp
  F2B8:3159  1e             push ds
  F2B8:315A  b84000         mov ax, 0x40
  F2B8:315D  8ed8           mov ds, ax
  F2B8:315F  c606c81601     mov byte ptr [0x16c8], 1               ; reg_CB_new
  F2B8:3164  c606c916cb     mov byte ptr [0x16c9], 0xcb
  F2B8:3169  8b4606         mov ax, word ptr [bp + 6]
  F2B8:316C  a3ca16         mov word ptr [0x16ca], ax              ; reg_CB_value
  F2B8:316F  1f             pop ds
  F2B8:3170  5d             pop bp
  F2B8:3171  cb             retf 

; ---------------- set_reg_CC_StigYWobbMode   linear F5CF2
; register CC
; called from F000:1F75
set_reg_CC_StigYWobbMode:
  F2B8:3172  55             push bp
  F2B8:3173  8bec           mov bp, sp
  F2B8:3175  1e             push ds
  F2B8:3176  b84000         mov ax, 0x40
  F2B8:3179  8ed8           mov ds, ax
  F2B8:317B  c606cc1601     mov byte ptr [0x16cc], 1               ; reg_CC_new
  F2B8:3180  c606cd16cc     mov byte ptr [0x16cd], 0xcc
  F2B8:3185  8b4606         mov ax, word ptr [bp + 6]
  F2B8:3188  a3ce16         mov word ptr [0x16ce], ax              ; reg_CC_value
  F2B8:318B  1f             pop ds
  F2B8:318C  5d             pop bp
  F2B8:318D  cb             retf 

; ---------------- set_lv_table_entry   linear F5D0E
; one entry of the low vacuum table
; called from F000:17EA
set_lv_table_entry:
  F2B8:318E  55             push bp
  F2B8:318F  8bec           mov bp, sp
  F2B8:3191  1e             push ds
  F2B8:3192  b84000         mov ax, 0x40
  F2B8:3195  8ed8           mov ds, ax
  F2B8:3197  8a5e06         mov bl, byte ptr [bp + 6]
  F2B8:319A  2aff           sub bh, bh
  F2B8:319C  d1e3           shl bx, 1
  F2B8:319E  8a4608         mov al, byte ptr [bp + 8]
  F2B8:31A1  88876622       mov byte ptr [bx + 0x2266], al         ; lv_table
  F2B8:31A5  8a5e06         mov bl, byte ptr [bp + 6]
  F2B8:31A8  2aff           sub bh, bh
  F2B8:31AA  d1e3           shl bx, 1
  F2B8:31AC  8a460a         mov al, byte ptr [bp + 0xa]
  F2B8:31AF  88876722       mov byte ptr [bx + 0x2267], al
  F2B8:31B3  1f             pop ds
  F2B8:31B4  5d             pop bp
  F2B8:31B5  cb             retf 

; ---------------- mark_something_new   linear F5D36
; a register is new, for command 02
; called from F000:025F, F000:06EA, F000:0719, F000:0748, F000:0777, F000:0796, F000:07B8, F000:07EE, F000:0824, F000:085A, F000:0879, F000:0898 and 87 more
mark_something_new:
  F2B8:31B6  55             push bp
  F2B8:31B7  8bec           mov bp, sp
  F2B8:31B9  1e             push ds
  F2B8:31BA  b84000         mov ax, 0x40
  F2B8:31BD  8ed8           mov ds, ax
  F2B8:31BF  c606860001     mov byte ptr [0x86], 1                 ; something_new
  F2B8:31C4  1f             pop ds
  F2B8:31C5  5d             pop bp
  F2B8:31C6  cb             retf 

; ---------------- is_something_new   linear F5D47
; 1 = something is new
; called from F2B8:0ADF
is_something_new:
  F2B8:31C7  55             push bp
  F2B8:31C8  8bec           mov bp, sp
  F2B8:31CA  1e             push ds
  F2B8:31CB  b84000         mov ax, 0x40
  F2B8:31CE  8ed8           mov ds, ax
  F2B8:31D0  a08600         mov al, byte ptr [0x86]                ; something_new
  F2B8:31D3  2ae4           sub ah, ah
  F2B8:31D5  1f             pop ds
  F2B8:31D6  5d             pop bp
  F2B8:31D7  cb             retf 

; ---------------- clear_new_marks   linear F5D58
; clears the marks after D0
; called from F2B8:1254
clear_new_marks:
  F2B8:31D8  55             push bp
  F2B8:31D9  8bec           mov bp, sp
  F2B8:31DB  83ec08         sub sp, 8
  F2B8:31DE  1e             push ds
  F2B8:31DF  b84000         mov ax, 0x40
  F2B8:31E2  8ed8           mov ds, ax
  F2B8:31E4  c746fc8e00     mov word ptr [bp - 4], 0x8e
  F2B8:31E9  c746f8b414     mov word ptr [bp - 8], 0x14b4
  F2B8:31EE  8c5efa         mov word ptr [bp - 6], ds
  F2B8:31F1  c746fe0000     mov word ptr [bp - 2], 0
  F2B8:31F6  eb0e           jmp loc_F2B8_3206
loc_F2B8_31F8:
  F2B8:31F8  c45ef8         les bx, ptr [bp - 8]
  F2B8:31FB  26c60700       mov byte ptr es:[bx], 0
  F2B8:31FF  8346f804       add word ptr [bp - 8], 4
  F2B8:3203  ff46fe         inc word ptr [bp - 2]
loc_F2B8_3206:
  F2B8:3206  8b46fe         mov ax, word ptr [bp - 2]
  F2B8:3209  3b46fc         cmp ax, word ptr [bp - 4]
  F2B8:320C  7cea           jl loc_F2B8_31F8
  F2B8:320E  c606860000     mov byte ptr [0x86], 0                 ; something_new
  F2B8:3213  1f             pop ds
  F2B8:3214  8be5           mov sp, bp
  F2B8:3216  5d             pop bp
  F2B8:3217  cb             retf 

; ---------------- palette_init   linear F5D98
; brightness table and mode of the video converter, ports 220 to 22B
; called from F000:21C5
palette_init:
  F5D9:0008  55             push bp
  F5D9:0009  8bec           mov bp, sp
  F5D9:000B  83ec04         sub sp, 4
  F5D9:000E  1e             push ds
  F5D9:000F  b84000         mov ax, 0x40
  F5D9:0012  8ed8           mov ds, ax
  F5D9:0014  b8ff00         mov ax, 0xff
  F5D9:0017  ba2402         mov dx, 0x224
  F5D9:001A  ee             out dx, al                             ; port 0224 dac_pixel_mask = FF
  F5D9:001B  2bc0           sub ax, ax
  F5D9:001D  ba2002         mov dx, 0x220
  F5D9:0020  ee             out dx, al                             ; port 0220 dac_palette_address = 00
  F5D9:0021  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0026  eb39           jmp loc_F5D9_0061
loc_F5D9_0028:
  F5D9:0028  ba2002         mov dx, 0x220
  F5D9:002B  ec             in al, dx                              ; port 0220 dac_palette_address
  F5D9:002C  98             cwde 
  F5D9:002D  8a4efe         mov cl, byte ptr [bp - 2]
  F5D9:0030  2aed           sub ch, ch
  F5D9:0032  3bc1           cmp ax, cx
  F5D9:0034  7407           je loc_F5D9_003D
  F5D9:0036  8a46fe         mov al, byte ptr [bp - 2]
  F5D9:0039  ba2002         mov dx, 0x220
  F5D9:003C  ee             out dx, al                             ; port 0220 dac_palette_address
loc_F5D9_003D:
  F5D9:003D  c646fd00       mov byte ptr [bp - 3], 0
  F5D9:0041  eb15           jmp loc_F5D9_0058
loc_F5D9_0043:
  F5D9:0043  8a46fe         mov al, byte ptr [bp - 2]
  F5D9:0046  ba2202         mov dx, 0x222
  F5D9:0049  ee             out dx, al                             ; port 0222 dac_palette_data
  F5D9:004A  b80a00         mov ax, 0xa
  F5D9:004D  50             push ax
  F5D9:004E  9a090043f2     lcall delay
  F5D9:0053  44             inc sp
  F5D9:0054  44             inc sp
  F5D9:0055  fe46fd         inc byte ptr [bp - 3]
loc_F5D9_0058:
  F5D9:0058  807efd03       cmp byte ptr [bp - 3], 3
  F5D9:005C  72e5           jb loc_F5D9_0043
  F5D9:005E  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0061:
  F5D9:0061  817efe0001     cmp word ptr [bp - 2], 0x100
  F5D9:0066  72c0           jb loc_F5D9_0028
  F5D9:0068  2bc0           sub ax, ax
  F5D9:006A  ba2802         mov dx, 0x228
  F5D9:006D  ee             out dx, al                             ; port 0228 dac_overlay_address = 00
  F5D9:006E  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0073  eb3d           jmp loc_F5D9_00B2
loc_F5D9_0075:
  F5D9:0075  ba2802         mov dx, 0x228
  F5D9:0078  ec             in al, dx                              ; port 0228 dac_overlay_address
  F5D9:0079  98             cwde 
  F5D9:007A  8a4efe         mov cl, byte ptr [bp - 2]
  F5D9:007D  2aed           sub ch, ch
  F5D9:007F  3bc1           cmp ax, cx
  F5D9:0081  7407           je loc_F5D9_008A
  F5D9:0083  8a46fe         mov al, byte ptr [bp - 2]
  F5D9:0086  ba2802         mov dx, 0x228
  F5D9:0089  ee             out dx, al                             ; port 0228 dac_overlay_address
loc_F5D9_008A:
  F5D9:008A  c646fd00       mov byte ptr [bp - 3], 0
  F5D9:008E  eb19           jmp loc_F5D9_00A9
loc_F5D9_0090:
  F5D9:0090  8b5efe         mov bx, word ptr [bp - 2]
  F5D9:0093  8a87e800       mov al, byte ptr [bx + 0xe8]
  F5D9:0097  ba2a02         mov dx, 0x22a
  F5D9:009A  ee             out dx, al                             ; port 022A dac_overlay_data
  F5D9:009B  b80a00         mov ax, 0xa
  F5D9:009E  50             push ax
  F5D9:009F  9a090043f2     lcall delay
  F5D9:00A4  44             inc sp
  F5D9:00A5  44             inc sp
  F5D9:00A6  fe46fd         inc byte ptr [bp - 3]
loc_F5D9_00A9:
  F5D9:00A9  807efd03       cmp byte ptr [bp - 3], 3
  F5D9:00AD  72e1           jb loc_F5D9_0090
  F5D9:00AF  ff46fe         inc word ptr [bp - 2]
loc_F5D9_00B2:
  F5D9:00B2  837efe10       cmp word ptr [bp - 2], 0x10
  F5D9:00B6  72bd           jb loc_F5D9_0075
  F5D9:00B8  1f             pop ds
  F5D9:00B9  8be5           mov sp, bp
  F5D9:00BB  5d             pop bp
  F5D9:00BC  cb             retf 

; ---------------- average_lut_build   linear F5E4D
; never used. Builds the averaging table for n pictures
; called from nowhere directly
average_lut_build:
  F5D9:00BD  55             push bp
  F5D9:00BE  8bec           mov bp, sp
  F5D9:00C0  83ec12         sub sp, 0x12
  F5D9:00C3  1e             push ds
  F5D9:00C4  b84000         mov ax, 0x40
  F5D9:00C7  8ed8           mov ds, ax
  F5D9:00C9  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:00CE  c746ee0000     mov word ptr [bp - 0x12], 0
  F5D9:00D3  c746f00080     mov word ptr [bp - 0x10], 0x8000
  F5D9:00D8  0e             push cs
  F5D9:00D9  e8560a         call port218_bit3_off
  F5D9:00DC  b81e00         mov ax, 0x1e
  F5D9:00DF  50             push ax
  F5D9:00E0  0e             push cs
  F5D9:00E1  e86409         call select_bank
loc_F5D9_00E4:
  F5D9:00E4  ba5001         mov dx, 0x150
  F5D9:00E7  ec             in al, dx                              ; port 0150 status_in
  F5D9:00E8  a880           test al, 0x80
  F5D9:00EA  74f8           je loc_F5D9_00E4
  F5D9:00EC  8b4606         mov ax, word ptr [bp + 6]
  F5D9:00EF  99             cdq 
  F5D9:00F0  52             push dx
  F5D9:00F1  50             push ax
  F5D9:00F2  b80004         mov ax, 0x400
  F5D9:00F5  99             cdq 
  F5D9:00F6  9aba00baf8     lcall ldiv
  F5D9:00FB  8946f6         mov word ptr [bp - 0xa], ax
  F5D9:00FE  8956f8         mov word ptr [bp - 8], dx
  F5D9:0101  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0106  e98400         jmp loc_F5D9_018D
loc_F5D9_0109:
  F5D9:0109  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:010E  eb73           jmp loc_F5D9_0183
loc_F5D9_0110:
  F5D9:0110  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:0113  99             cdq 
  F5D9:0114  52             push dx
  F5D9:0115  50             push ax
  F5D9:0116  b80004         mov ax, 0x400
  F5D9:0119  99             cdq 
  F5D9:011A  2b46f6         sub ax, word ptr [bp - 0xa]
  F5D9:011D  1b56f8         sbb dx, word ptr [bp - 8]
  F5D9:0120  9a7400baf8     lcall lmul
  F5D9:0125  52             push dx
  F5D9:0126  50             push ax
  F5D9:0127  ff76f8         push word ptr [bp - 8]
  F5D9:012A  ff76f6         push word ptr [bp - 0xa]
  F5D9:012D  8b46fc         mov ax, word ptr [bp - 4]
  F5D9:0130  99             cdq 
  F5D9:0131  9a7400baf8     lcall lmul
  F5D9:0136  59             pop cx
  F5D9:0137  03c1           add ax, cx
  F5D9:0139  59             pop cx
  F5D9:013A  13d1           adc dx, cx
  F5D9:013C  8946f2         mov word ptr [bp - 0xe], ax
  F5D9:013F  8956f4         mov word ptr [bp - 0xc], dx
  F5D9:0142  8b46f2         mov ax, word ptr [bp - 0xe]
  F5D9:0145  8b56f4         mov dx, word ptr [bp - 0xc]
  F5D9:0148  b90a00         mov cx, 0xa
loc_F5D9_014B:
  F5D9:014B  d1fa           sar dx, 1
  F5D9:014D  d1d8           rcr ax, 1
  F5D9:014F  e2fa           loop loc_F5D9_014B
  F5D9:0151  8946f2         mov word ptr [bp - 0xe], ax
  F5D9:0154  8956f4         mov word ptr [bp - 0xc], dx
  F5D9:0157  c45eee         les bx, ptr [bp - 0x12]
  F5D9:015A  8bcb           mov cx, bx
  F5D9:015C  8cc3           mov bx, es
  F5D9:015E  034efa         add cx, word ptr [bp - 6]
  F5D9:0161  8bd9           mov bx, cx
  F5D9:0163  8a46f2         mov al, byte ptr [bp - 0xe]
  F5D9:0166  268807         mov byte ptr es:[bx], al
  F5D9:0169  c45eee         les bx, ptr [bp - 0x12]
  F5D9:016C  8bcb           mov cx, bx
  F5D9:016E  8cc3           mov bx, es
  F5D9:0170  034efa         add cx, word ptr [bp - 6]
  F5D9:0173  8bd9           mov bx, cx
  F5D9:0175  8a46f2         mov al, byte ptr [bp - 0xe]
  F5D9:0178  26884701       mov byte ptr es:[bx + 1], al
  F5D9:017C  8346fa02       add word ptr [bp - 6], 2
  F5D9:0180  ff46fc         inc word ptr [bp - 4]
loc_F5D9_0183:
  F5D9:0183  817efc0001     cmp word ptr [bp - 4], 0x100
  F5D9:0188  7c86           jl loc_F5D9_0110
  F5D9:018A  ff46fe         inc word ptr [bp - 2]
loc_F5D9_018D:
  F5D9:018D  817efe8000     cmp word ptr [bp - 2], 0x80
  F5D9:0192  7d03           jge loc_F5D9_0197
  F5D9:0194  e972ff         jmp loc_F5D9_0109
loc_F5D9_0197:
  F5D9:0197  b81f00         mov ax, 0x1f
  F5D9:019A  50             push ax
  F5D9:019B  0e             push cs
  F5D9:019C  e8a908         call select_bank
  F5D9:019F  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:01A4  c746fe8000     mov word ptr [bp - 2], 0x80
  F5D9:01A9  e98400         jmp loc_F5D9_0230
loc_F5D9_01AC:
  F5D9:01AC  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:01B1  eb73           jmp loc_F5D9_0226
loc_F5D9_01B3:
  F5D9:01B3  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:01B6  99             cdq 
  F5D9:01B7  52             push dx
  F5D9:01B8  50             push ax
  F5D9:01B9  b80004         mov ax, 0x400
  F5D9:01BC  99             cdq 
  F5D9:01BD  2b46f6         sub ax, word ptr [bp - 0xa]
  F5D9:01C0  1b56f8         sbb dx, word ptr [bp - 8]
  F5D9:01C3  9a7400baf8     lcall lmul
  F5D9:01C8  52             push dx
  F5D9:01C9  50             push ax
  F5D9:01CA  ff76f8         push word ptr [bp - 8]
  F5D9:01CD  ff76f6         push word ptr [bp - 0xa]
  F5D9:01D0  8b46fc         mov ax, word ptr [bp - 4]
  F5D9:01D3  99             cdq 
  F5D9:01D4  9a7400baf8     lcall lmul
  F5D9:01D9  59             pop cx
  F5D9:01DA  03c1           add ax, cx
  F5D9:01DC  59             pop cx
  F5D9:01DD  13d1           adc dx, cx
  F5D9:01DF  8946f2         mov word ptr [bp - 0xe], ax
  F5D9:01E2  8956f4         mov word ptr [bp - 0xc], dx
  F5D9:01E5  8b46f2         mov ax, word ptr [bp - 0xe]
  F5D9:01E8  8b56f4         mov dx, word ptr [bp - 0xc]
  F5D9:01EB  b90a00         mov cx, 0xa
loc_F5D9_01EE:
  F5D9:01EE  d1fa           sar dx, 1
  F5D9:01F0  d1d8           rcr ax, 1
  F5D9:01F2  e2fa           loop loc_F5D9_01EE
  F5D9:01F4  8946f2         mov word ptr [bp - 0xe], ax
  F5D9:01F7  8956f4         mov word ptr [bp - 0xc], dx
  F5D9:01FA  c45eee         les bx, ptr [bp - 0x12]
  F5D9:01FD  8bcb           mov cx, bx
  F5D9:01FF  8cc3           mov bx, es
  F5D9:0201  034efa         add cx, word ptr [bp - 6]
  F5D9:0204  8bd9           mov bx, cx
  F5D9:0206  8a46f2         mov al, byte ptr [bp - 0xe]
  F5D9:0209  268807         mov byte ptr es:[bx], al
  F5D9:020C  c45eee         les bx, ptr [bp - 0x12]
  F5D9:020F  8bcb           mov cx, bx
  F5D9:0211  8cc3           mov bx, es
  F5D9:0213  034efa         add cx, word ptr [bp - 6]
  F5D9:0216  8bd9           mov bx, cx
  F5D9:0218  8a46f2         mov al, byte ptr [bp - 0xe]
  F5D9:021B  26884701       mov byte ptr es:[bx + 1], al
  F5D9:021F  8346fa02       add word ptr [bp - 6], 2
  F5D9:0223  ff46fc         inc word ptr [bp - 4]
loc_F5D9_0226:
  F5D9:0226  817efc0001     cmp word ptr [bp - 4], 0x100
  F5D9:022B  7c86           jl loc_F5D9_01B3
  F5D9:022D  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0230:
  F5D9:0230  817efe0001     cmp word ptr [bp - 2], 0x100
  F5D9:0235  7d03           jge loc_F5D9_023A
  F5D9:0237  e972ff         jmp loc_F5D9_01AC
loc_F5D9_023A:
  F5D9:023A  b88000         mov ax, 0x80
  F5D9:023D  50             push ax
  F5D9:023E  0e             push cs
  F5D9:023F  e80608         call select_bank
  F5D9:0242  0e             push cs
  F5D9:0243  e8ea02         call get_memory_mode
  F5D9:0246  50             push ax
  F5D9:0247  0e             push cs
  F5D9:0248  e8b502         call set_memory_mode
  F5D9:024B  83c408         add sp, 8
  F5D9:024E  1f             pop ds
  F5D9:024F  8be5           mov sp, bp
  F5D9:0251  5d             pop bp
  F5D9:0252  cb             retf 

; ---------------- lut_identity   linear F5FE3
; averaging table: new picture = new value
; called from F000:2021
lut_identity:
  F5D9:0253  55             push bp
  F5D9:0254  8bec           mov bp, sp
  F5D9:0256  83ec0a         sub sp, 0xa
  F5D9:0259  1e             push ds
  F5D9:025A  b84000         mov ax, 0x40
  F5D9:025D  8ed8           mov ds, ax
  F5D9:025F  c746f60000     mov word ptr [bp - 0xa], 0
  F5D9:0264  c746f80080     mov word ptr [bp - 8], 0x8000
  F5D9:0269  0e             push cs
  F5D9:026A  e8c508         call port218_bit3_off
  F5D9:026D  b81e00         mov ax, 0x1e
  F5D9:0270  50             push ax
  F5D9:0271  0e             push cs
  F5D9:0272  e8d307         call select_bank
loc_F5D9_0275:
  F5D9:0275  ba5001         mov dx, 0x150
  F5D9:0278  ec             in al, dx                              ; port 0150 status_in
  F5D9:0279  a880           test al, 0x80
  F5D9:027B  74f8           je loc_F5D9_0275
  F5D9:027D  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:0282  c646ff00       mov byte ptr [bp - 1], 0
  F5D9:0286  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:028B  eb2f           jmp loc_F5D9_02BC
loc_F5D9_028D:
  F5D9:028D  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:0290  8bcb           mov cx, bx
  F5D9:0292  8cc3           mov bx, es
  F5D9:0294  034efa         add cx, word ptr [bp - 6]
  F5D9:0297  8bd9           mov bx, cx
  F5D9:0299  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:029C  268807         mov byte ptr es:[bx], al
  F5D9:029F  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:02A2  8bcb           mov cx, bx
  F5D9:02A4  8cc3           mov bx, es
  F5D9:02A6  034efa         add cx, word ptr [bp - 6]
  F5D9:02A9  8bd9           mov bx, cx
  F5D9:02AB  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:02AE  26884701       mov byte ptr es:[bx + 1], al
  F5D9:02B2  8346fa02       add word ptr [bp - 6], 2
  F5D9:02B6  fe46ff         inc byte ptr [bp - 1]
  F5D9:02B9  ff46fc         inc word ptr [bp - 4]
loc_F5D9_02BC:
  F5D9:02BC  817efc0080     cmp word ptr [bp - 4], 0x8000
  F5D9:02C1  72ca           jb loc_F5D9_028D
  F5D9:02C3  b81f00         mov ax, 0x1f
  F5D9:02C6  50             push ax
  F5D9:02C7  0e             push cs
  F5D9:02C8  e87d07         call select_bank
loc_F5D9_02CB:
  F5D9:02CB  ba5001         mov dx, 0x150
  F5D9:02CE  ec             in al, dx                              ; port 0150 status_in
  F5D9:02CF  a880           test al, 0x80
  F5D9:02D1  74f8           je loc_F5D9_02CB
  F5D9:02D3  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:02D8  c646ff00       mov byte ptr [bp - 1], 0
  F5D9:02DC  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:02E1  eb2f           jmp loc_F5D9_0312
loc_F5D9_02E3:
  F5D9:02E3  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:02E6  8bcb           mov cx, bx
  F5D9:02E8  8cc3           mov bx, es
  F5D9:02EA  034efa         add cx, word ptr [bp - 6]
  F5D9:02ED  8bd9           mov bx, cx
  F5D9:02EF  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:02F2  268807         mov byte ptr es:[bx], al
  F5D9:02F5  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:02F8  8bcb           mov cx, bx
  F5D9:02FA  8cc3           mov bx, es
  F5D9:02FC  034efa         add cx, word ptr [bp - 6]
  F5D9:02FF  8bd9           mov bx, cx
  F5D9:0301  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:0304  26884701       mov byte ptr es:[bx + 1], al
  F5D9:0308  8346fa02       add word ptr [bp - 6], 2
  F5D9:030C  fe46ff         inc byte ptr [bp - 1]
  F5D9:030F  ff46fc         inc word ptr [bp - 4]
loc_F5D9_0312:
  F5D9:0312  817efc0080     cmp word ptr [bp - 4], 0x8000
  F5D9:0317  72ca           jb loc_F5D9_02E3
  F5D9:0319  b88000         mov ax, 0x80
  F5D9:031C  50             push ax
  F5D9:031D  0e             push cs
  F5D9:031E  e82707         call select_bank
  F5D9:0321  83c406         add sp, 6
  F5D9:0324  1f             pop ds
  F5D9:0325  8be5           mov sp, bp
  F5D9:0327  5d             pop bp
  F5D9:0328  cb             retf 

; ---------------- char_ram_clear   linear F60B9
; clears the character memory, bank 9D
; called from F000:2026
char_ram_clear:
  F5D9:0329  55             push bp
  F5D9:032A  8bec           mov bp, sp
  F5D9:032C  83ec08         sub sp, 8
  F5D9:032F  1e             push ds
  F5D9:0330  b84000         mov ax, 0x40
  F5D9:0333  8ed8           mov ds, ax
  F5D9:0335  c646fd00       mov byte ptr [bp - 3], 0
  F5D9:0339  c746f80000     mov word ptr [bp - 8], 0
  F5D9:033E  c746fa0080     mov word ptr [bp - 6], 0x8000
  F5D9:0343  b89d00         mov ax, 0x9d
  F5D9:0346  50             push ax
  F5D9:0347  0e             push cs
  F5D9:0348  e8fd06         call select_bank
  F5D9:034B  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0350  eb13           jmp loc_F5D9_0365
loc_F5D9_0352:
  F5D9:0352  c45ef8         les bx, ptr [bp - 8]
  F5D9:0355  8bcb           mov cx, bx
  F5D9:0357  8cc3           mov bx, es
  F5D9:0359  034efe         add cx, word ptr [bp - 2]
  F5D9:035C  8bd9           mov bx, cx
  F5D9:035E  26c60720       mov byte ptr es:[bx], 0x20
  F5D9:0362  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0365:
  F5D9:0365  817efe0080     cmp word ptr [bp - 2], 0x8000
  F5D9:036A  72e6           jb loc_F5D9_0352
  F5D9:036C  b88000         mov ax, 0x80
  F5D9:036F  50             push ax
  F5D9:0370  0e             push cs
  F5D9:0371  e8d406         call select_bank
  F5D9:0374  83c404         add sp, 4
  F5D9:0377  1f             pop ds
  F5D9:0378  8be5           mov sp, bp
  F5D9:037A  5d             pop bp
  F5D9:037B  cb             retf 

; ---------------- lut_hold   linear F610C
; Averaging table: always the old value. The picture stands still
; called from F000:201C
lut_hold:
  F5D9:037C  55             push bp
  F5D9:037D  8bec           mov bp, sp
  F5D9:037F  83ec0a         sub sp, 0xa
  F5D9:0382  1e             push ds
  F5D9:0383  b84000         mov ax, 0x40
  F5D9:0386  8ed8           mov ds, ax
  F5D9:0388  c746f60000     mov word ptr [bp - 0xa], 0
  F5D9:038D  c746f80080     mov word ptr [bp - 8], 0x8000
  F5D9:0392  0e             push cs
  F5D9:0393  e88407         call port218_bit3_on
  F5D9:0396  b81e00         mov ax, 0x1e
  F5D9:0399  50             push ax
  F5D9:039A  0e             push cs
  F5D9:039B  e8aa06         call select_bank
loc_F5D9_039E:
  F5D9:039E  ba5001         mov dx, 0x150
  F5D9:03A1  ec             in al, dx                              ; port 0150 status_in
  F5D9:03A2  a880           test al, 0x80
  F5D9:03A4  74f8           je loc_F5D9_039E
  F5D9:03A6  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:03AB  c646ff00       mov byte ptr [bp - 1], 0
  F5D9:03AF  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:03B4  eb3a           jmp loc_F5D9_03F0
loc_F5D9_03B6:
  F5D9:03B6  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:03B9  8bcb           mov cx, bx
  F5D9:03BB  8cc3           mov bx, es
  F5D9:03BD  034efa         add cx, word ptr [bp - 6]
  F5D9:03C0  8bd9           mov bx, cx
  F5D9:03C2  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:03C5  268807         mov byte ptr es:[bx], al
  F5D9:03C8  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:03CB  8bcb           mov cx, bx
  F5D9:03CD  8cc3           mov bx, es
  F5D9:03CF  034efa         add cx, word ptr [bp - 6]
  F5D9:03D2  8bd9           mov bx, cx
  F5D9:03D4  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:03D7  26884701       mov byte ptr es:[bx + 1], al
  F5D9:03DB  8b46fa         mov ax, word ptr [bp - 6]
  F5D9:03DE  25fe01         and ax, 0x1fe
  F5D9:03E1  3dfe01         cmp ax, 0x1fe
  F5D9:03E4  7503           jne loc_F5D9_03E9
  F5D9:03E6  fe46ff         inc byte ptr [bp - 1]
loc_F5D9_03E9:
  F5D9:03E9  8346fa02       add word ptr [bp - 6], 2
  F5D9:03ED  ff46fc         inc word ptr [bp - 4]
loc_F5D9_03F0:
  F5D9:03F0  817efc0080     cmp word ptr [bp - 4], 0x8000
  F5D9:03F5  72bf           jb loc_F5D9_03B6
  F5D9:03F7  b81f00         mov ax, 0x1f
  F5D9:03FA  50             push ax
  F5D9:03FB  0e             push cs
  F5D9:03FC  e84906         call select_bank
  F5D9:03FF  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:0404  c646ff80       mov byte ptr [bp - 1], 0x80
  F5D9:0408  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:040D  eb3a           jmp loc_F5D9_0449
loc_F5D9_040F:
  F5D9:040F  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:0412  8bcb           mov cx, bx
  F5D9:0414  8cc3           mov bx, es
  F5D9:0416  034efa         add cx, word ptr [bp - 6]
  F5D9:0419  8bd9           mov bx, cx
  F5D9:041B  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:041E  268807         mov byte ptr es:[bx], al
  F5D9:0421  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:0424  8bcb           mov cx, bx
  F5D9:0426  8cc3           mov bx, es
  F5D9:0428  034efa         add cx, word ptr [bp - 6]
  F5D9:042B  8bd9           mov bx, cx
  F5D9:042D  8a46ff         mov al, byte ptr [bp - 1]
  F5D9:0430  26884701       mov byte ptr es:[bx + 1], al
  F5D9:0434  8b46fa         mov ax, word ptr [bp - 6]
  F5D9:0437  25fe01         and ax, 0x1fe
  F5D9:043A  3dfe01         cmp ax, 0x1fe
  F5D9:043D  7503           jne loc_F5D9_0442
  F5D9:043F  fe46ff         inc byte ptr [bp - 1]
loc_F5D9_0442:
  F5D9:0442  8346fa02       add word ptr [bp - 6], 2
  F5D9:0446  ff46fc         inc word ptr [bp - 4]
loc_F5D9_0449:
  F5D9:0449  817efc0080     cmp word ptr [bp - 4], 0x8000
  F5D9:044E  72bf           jb loc_F5D9_040F
  F5D9:0450  b88000         mov ax, 0x80
  F5D9:0453  50             push ax
  F5D9:0454  0e             push cs
  F5D9:0455  e8f005         call select_bank
  F5D9:0458  83c406         add sp, 6
  F5D9:045B  1f             pop ds
  F5D9:045C  8be5           mov sp, bp
  F5D9:045E  5d             pop bp
  F5D9:045F  cb             retf 

; ---------------- test_ramp   linear F61F0
; never used. Test ramp
; called from nowhere directly
test_ramp:
  F5D9:0460  55             push bp
  F5D9:0461  8bec           mov bp, sp
  F5D9:0463  83ec0a         sub sp, 0xa
  F5D9:0466  1e             push ds
  F5D9:0467  b84000         mov ax, 0x40
  F5D9:046A  8ed8           mov ds, ax
  F5D9:046C  c746f60000     mov word ptr [bp - 0xa], 0
  F5D9:0471  06             push es
  F5D9:0472  b80080         mov ax, 0x8000
  F5D9:0475  8ec0           mov es, ax
  F5D9:0477  2bc0           sub ax, ax
  F5D9:0479  50             push ax
  F5D9:047A  0e             push cs
  F5D9:047B  e8ca05         call select_bank
  F5D9:047E  c746f80080     mov word ptr [bp - 8], 0x8000
  F5D9:0483  c746fa0000     mov word ptr [bp - 6], 0
  F5D9:0488  eb57           jmp loc_F5D9_04E1
loc_F5D9_048A:
  F5D9:048A  2bc0           sub ax, ax
  F5D9:048C  8946fc         mov word ptr [bp - 4], ax
  F5D9:048F  8946fe         mov word ptr [bp - 2], ax
  F5D9:0492  eb36           jmp loc_F5D9_04CA
loc_F5D9_0494:
  F5D9:0494  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:0497  8b56fa         mov dx, word ptr [bp - 6]
  F5D9:049A  b91000         mov cx, 0x10
loc_F5D9_049D:
  F5D9:049D  d1e0           shl ax, 1
  F5D9:049F  d1d2           rcl dx, 1
  F5D9:04A1  e2fa           loop loc_F5D9_049D
  F5D9:04A3  0b46fc         or ax, word ptr [bp - 4]
  F5D9:04A6  0b56fe         or dx, word ptr [bp - 2]
  F5D9:04A9  93             xchg bx, ax
  F5D9:04AA  8b46f6         mov ax, word ptr [bp - 0xa]
  F5D9:04AD  268907         mov word ptr es:[bx], ax
  F5D9:04B0  837ef6ff       cmp word ptr [bp - 0xa], -1
  F5D9:04B4  7507           jne loc_F5D9_04BD
  F5D9:04B6  c746f60000     mov word ptr [bp - 0xa], 0
  F5D9:04BB  eb05           jmp loc_F5D9_04C2
loc_F5D9_04BD:
  F5D9:04BD  8146f60101     add word ptr [bp - 0xa], 0x101
loc_F5D9_04C2:
  F5D9:04C2  8346fc02       add word ptr [bp - 4], 2
  F5D9:04C6  8356fe00       adc word ptr [bp - 2], 0
loc_F5D9_04CA:
  F5D9:04CA  8b46fc         mov ax, word ptr [bp - 4]
  F5D9:04CD  8b56fe         mov dx, word ptr [bp - 2]
  F5D9:04D0  2d0000         sub ax, 0
  F5D9:04D3  83da01         sbb dx, 1
  F5D9:04D6  7cbc           jl loc_F5D9_0494
  F5D9:04D8  8146f80010     add word ptr [bp - 8], 0x1000
  F5D9:04DD  8356fa00       adc word ptr [bp - 6], 0
loc_F5D9_04E1:
  F5D9:04E1  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:04E4  8b56fa         mov dx, word ptr [bp - 6]
  F5D9:04E7  2d00c0         sub ax, 0xc000
  F5D9:04EA  83da00         sbb dx, 0
  F5D9:04ED  7c9b           jl loc_F5D9_048A
  F5D9:04EF  b88000         mov ax, 0x80
  F5D9:04F2  50             push ax
  F5D9:04F3  0e             push cs
  F5D9:04F4  e85105         call select_bank
  F5D9:04F7  83c404         add sp, 4
  F5D9:04FA  07             pop es
  F5D9:04FB  1f             pop ds
  F5D9:04FC  8be5           mov sp, bp
  F5D9:04FE  5d             pop bp
  F5D9:04FF  cb             retf 

; ---------------- set_memory_mode   linear F6290
; 0 = running, 1 = frozen (port 218 bit 3)
; called from F000:207C, F2B8:07F2, F2B8:0899, F2B8:0EF2, F5D9:0248, F5D9:056E, F5D9:0625
set_memory_mode:
  F5D9:0500  55             push bp
  F5D9:0501  8bec           mov bp, sp
  F5D9:0503  1e             push ds
  F5D9:0504  b84000         mov ax, 0x40
  F5D9:0507  8ed8           mov ds, ax
  F5D9:0509  8b4606         mov ax, word ptr [bp + 6]
  F5D9:050C  0bc0           or ax, ax
  F5D9:050E  7407           je loc_F5D9_0517
  F5D9:0510  3d0100         cmp ax, 1
  F5D9:0513  740e           je loc_F5D9_0523
  F5D9:0515  eb16           jmp loc_F5D9_052D
loc_F5D9_0517:
  F5D9:0517  0e             push cs
  F5D9:0518  e81706         call port218_bit3_off
  F5D9:051B  c706ca220000   mov word ptr [0x22ca], 0               ; memory_mode
  F5D9:0521  eb0a           jmp loc_F5D9_052D
loc_F5D9_0523:
  F5D9:0523  0e             push cs
  F5D9:0524  e8f305         call port218_bit3_on
  F5D9:0527  c706ca220100   mov word ptr [0x22ca], 1               ; memory_mode
loc_F5D9_052D:
  F5D9:052D  1f             pop ds
  F5D9:052E  5d             pop bp
  F5D9:052F  cb             retf 

; ---------------- get_memory_mode   linear F62C0
; the same, read
; called from F2B8:07EC, F2B8:0EBC, F2B8:0ED1, F5D9:0243
get_memory_mode:
  F5D9:0530  55             push bp
  F5D9:0531  8bec           mov bp, sp
  F5D9:0533  1e             push ds
  F5D9:0534  b84000         mov ax, 0x40
  F5D9:0537  8ed8           mov ds, ax
  F5D9:0539  a1ca22         mov ax, word ptr [0x22ca]              ; memory_mode
  F5D9:053C  1f             pop ds
  F5D9:053D  5d             pop bp
  F5D9:053E  cb             retf 

; ---------------- cdb_D3_fill_bank   linear F62CF
; D3: fills half of a 256 KB block, the first 32 KB of each 64 KB. Leaves the memory frozen
; called from F2B8:036C
cdb_D3_fill_bank:
  F5D9:053F  55             push bp
  F5D9:0540  8bec           mov bp, sp
  F5D9:0542  83ec10         sub sp, 0x10
  F5D9:0545  1e             push ds
  F5D9:0546  b84000         mov ax, 0x40
  F5D9:0549  8ed8           mov ds, ax
  F5D9:054B  c746fa0080     mov word ptr [bp - 6], 0x8000
  F5D9:0550  c746f80000     mov word ptr [bp - 8], 0
  F5D9:0555  c746f40000     mov word ptr [bp - 0xc], 0
  F5D9:055A  c746f60100     mov word ptr [bp - 0xa], 1
  F5D9:055F  c746f00000     mov word ptr [bp - 0x10], 0
  F5D9:0564  c746f20080     mov word ptr [bp - 0xe], 0x8000
  F5D9:0569  b80100         mov ax, 1
  F5D9:056C  50             push ax
  F5D9:056D  0e             push cs
  F5D9:056E  e88fff         call set_memory_mode
  F5D9:0571  ff7606         push word ptr [bp + 6]
  F5D9:0574  0e             push cs
  F5D9:0575  e8d004         call select_bank
loc_F5D9_0578:
  F5D9:0578  ba5001         mov dx, 0x150
  F5D9:057B  ec             in al, dx                              ; port 0150 status_in
  F5D9:057C  a880           test al, 0x80
  F5D9:057E  74f8           je loc_F5D9_0578
  F5D9:0580  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0585  eb4e           jmp loc_F5D9_05D5
loc_F5D9_0587:
  F5D9:0587  8b46fa         mov ax, word ptr [bp - 6]
  F5D9:058A  2bd2           sub dx, dx
  F5D9:058C  b91000         mov cx, 0x10
loc_F5D9_058F:
  F5D9:058F  d1e0           shl ax, 1
  F5D9:0591  d1d2           rcl dx, 1
  F5D9:0593  e2fa           loop loc_F5D9_058F
  F5D9:0595  0346f8         add ax, word ptr [bp - 8]
  F5D9:0598  83d200         adc dx, 0
  F5D9:059B  8946f0         mov word ptr [bp - 0x10], ax
  F5D9:059E  8956f2         mov word ptr [bp - 0xe], dx
  F5D9:05A1  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:05A6  eb15           jmp loc_F5D9_05BD
loc_F5D9_05A8:
  F5D9:05A8  c45ef0         les bx, ptr [bp - 0x10]
  F5D9:05AB  8bcb           mov cx, bx
  F5D9:05AD  8cc3           mov bx, es
  F5D9:05AF  034efc         add cx, word ptr [bp - 4]
  F5D9:05B2  8bd9           mov bx, cx
  F5D9:05B4  8a4608         mov al, byte ptr [bp + 8]
  F5D9:05B7  268807         mov byte ptr es:[bx], al
  F5D9:05BA  ff46fc         inc word ptr [bp - 4]
loc_F5D9_05BD:
  F5D9:05BD  8b46fc         mov ax, word ptr [bp - 4]
  F5D9:05C0  99             cdq 
  F5D9:05C1  3b56f6         cmp dx, word ptr [bp - 0xa]
  F5D9:05C4  72e2           jb loc_F5D9_05A8
  F5D9:05C6  7505           jne loc_F5D9_05CD
  F5D9:05C8  3b46f4         cmp ax, word ptr [bp - 0xc]
  F5D9:05CB  72db           jb loc_F5D9_05A8
loc_F5D9_05CD:
  F5D9:05CD  8146fa0010     add word ptr [bp - 6], 0x1000
  F5D9:05D2  ff46fe         inc word ptr [bp - 2]
loc_F5D9_05D5:
  F5D9:05D5  837efe04       cmp word ptr [bp - 2], 4
  F5D9:05D9  7cac           jl loc_F5D9_0587
  F5D9:05DB  b88000         mov ax, 0x80
  F5D9:05DE  50             push ax
  F5D9:05DF  0e             push cs
  F5D9:05E0  e86504         call select_bank
  F5D9:05E3  2bc0           sub ax, ax
  F5D9:05E5  50             push ax
  F5D9:05E6  9ad7026ef2     lcall scsi_set_status
  F5D9:05EB  83c408         add sp, 8
  F5D9:05EE  1f             pop ds
  F5D9:05EF  8be5           mov sp, bp
  F5D9:05F1  5d             pop bp
  F5D9:05F2  cb             retf 

; ---------------- cdb_D2_test_pattern   linear F6383
; D2: test pattern
; called from F2B8:0355
cdb_D2_test_pattern:
  F5D9:05F3  55             push bp
  F5D9:05F4  8bec           mov bp, sp
  F5D9:05F6  81ec160a       sub sp, 0xa16
  F5D9:05FA  1e             push ds
  F5D9:05FB  b84000         mov ax, 0x40
  F5D9:05FE  8ed8           mov ds, ax
  F5D9:0600  57             push di
  F5D9:0601  c746f40080     mov word ptr [bp - 0xc], 0x8000
  F5D9:0606  c746f20000     mov word ptr [bp - 0xe], 0
  F5D9:060B  c746f00000     mov word ptr [bp - 0x10], 0
  F5D9:0610  c646ee00       mov byte ptr [bp - 0x12], 0
  F5D9:0614  c786eaf50000   mov word ptr [bp - 0xa16], 0
  F5D9:061A  c786ecf50080   mov word ptr [bp - 0xa14], 0x8000
  F5D9:0620  b80100         mov ax, 1
  F5D9:0623  50             push ax
  F5D9:0624  0e             push cs
  F5D9:0625  e8d8fe         call set_memory_mode
  F5D9:0628  ff76ee         push word ptr [bp - 0x12]
  F5D9:062B  0e             push cs
  F5D9:062C  e81904         call select_bank
  F5D9:062F  83c404         add sp, 4
loc_F5D9_0632:
  F5D9:0632  ba5001         mov dx, 0x150
  F5D9:0635  ec             in al, dx                              ; port 0150 status_in
  F5D9:0636  a880           test al, 0x80
  F5D9:0638  74f8           je loc_F5D9_0632
  F5D9:063A  8b4606         mov ax, word ptr [bp + 6]
  F5D9:063D  0bc0           or ax, ax
  F5D9:063F  740c           je loc_F5D9_064D
  F5D9:0641  3d0100         cmp ax, 1
  F5D9:0644  7413           je loc_F5D9_0659
  F5D9:0646  3d0200         cmp ax, 2
  F5D9:0649  741a           je loc_F5D9_0665
  F5D9:064B  eb22           jmp loc_F5D9_066F
loc_F5D9_064D:
  F5D9:064D  c746f88002     mov word ptr [bp - 8], 0x280
  F5D9:0652  c746f6e001     mov word ptr [bp - 0xa], 0x1e0
  F5D9:0657  eb16           jmp loc_F5D9_066F
loc_F5D9_0659:
  F5D9:0659  c746f80005     mov word ptr [bp - 8], 0x500
  F5D9:065E  c746f6c003     mov word ptr [bp - 0xa], 0x3c0
  F5D9:0663  eb0a           jmp loc_F5D9_066F
loc_F5D9_0665:
  F5D9:0665  c746f8000a     mov word ptr [bp - 8], 0xa00
  F5D9:066A  c746f68007     mov word ptr [bp - 0xa], 0x780
loc_F5D9_066F:
  F5D9:066F  c646ef00       mov byte ptr [bp - 0x11], 0
  F5D9:0673  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0678  eb10           jmp loc_F5D9_068A
loc_F5D9_067A:
  F5D9:067A  8b7efe         mov di, word ptr [bp - 2]
  F5D9:067D  8a46ef         mov al, byte ptr [bp - 0x11]
  F5D9:0680  8883eef5       mov byte ptr [bp + di - 0xa12], al
  F5D9:0684  fe46ef         inc byte ptr [bp - 0x11]
  F5D9:0687  ff46fe         inc word ptr [bp - 2]
loc_F5D9_068A:
  F5D9:068A  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:068D  3b46f8         cmp ax, word ptr [bp - 8]
  F5D9:0690  72e8           jb loc_F5D9_067A
  F5D9:0692  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0697  e9ee00         jmp loc_F5D9_0788
loc_F5D9_069A:
  F5D9:069A  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:069D  b104           mov cl, 4
  F5D9:069F  d3e8           shr ax, cl
  F5D9:06A1  0346f4         add ax, word ptr [bp - 0xc]
  F5D9:06A4  3d00c0         cmp ax, 0xc000
  F5D9:06A7  7303           jae loc_F5D9_06AC
  F5D9:06A9  e99500         jmp loc_F5D9_0741
loc_F5D9_06AC:
  F5D9:06AC  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:06AF  b104           mov cl, 4
  F5D9:06B1  d3e8           shr ax, cl
  F5D9:06B3  0346f4         add ax, word ptr [bp - 0xc]
  F5D9:06B6  b104           mov cl, 4
  F5D9:06B8  d3e0           shl ax, cl
  F5D9:06BA  40             inc ax
  F5D9:06BB  8946fa         mov word ptr [bp - 6], ax
  F5D9:06BE  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:06C1  2b46fa         sub ax, word ptr [bp - 6]
  F5D9:06C4  8946fc         mov word ptr [bp - 4], ax
  F5D9:06C7  50             push ax
  F5D9:06C8  8d86eef5       lea ax, [bp - 0xa12]
  F5D9:06CC  16             push ss
  F5D9:06CD  50             push ax
  F5D9:06CE  ffb6ecf5       push word ptr [bp - 0xa14]
  F5D9:06D2  ffb6eaf5       push word ptr [bp - 0xa16]
  F5D9:06D6  9add04baf8     lcall memcpy
  F5D9:06DB  fe46ee         inc byte ptr [bp - 0x12]
  F5D9:06DE  ff76ee         push word ptr [bp - 0x12]
  F5D9:06E1  0e             push cs
  F5D9:06E2  e86303         call select_bank
  F5D9:06E5  c746f40080     mov word ptr [bp - 0xc], 0x8000
  F5D9:06EA  c746f20000     mov word ptr [bp - 0xe], 0
  F5D9:06EF  8b46f4         mov ax, word ptr [bp - 0xc]
  F5D9:06F2  2bd2           sub dx, dx
  F5D9:06F4  b91000         mov cx, 0x10
loc_F5D9_06F7:
  F5D9:06F7  d1e0           shl ax, 1
  F5D9:06F9  d1d2           rcl dx, 1
  F5D9:06FB  e2fa           loop loc_F5D9_06F7
  F5D9:06FD  0346f2         add ax, word ptr [bp - 0xe]
  F5D9:0700  83d200         adc dx, 0
  F5D9:0703  8986eaf5       mov word ptr [bp - 0xa16], ax
  F5D9:0707  8996ecf5       mov word ptr [bp - 0xa14], dx
  F5D9:070B  ff76fa         push word ptr [bp - 6]
  F5D9:070E  8d86eef5       lea ax, [bp - 0xa12]
  F5D9:0712  0346fc         add ax, word ptr [bp - 4]
  F5D9:0715  1e             push ds
  F5D9:0716  50             push ax
  F5D9:0717  ffb6ecf5       push word ptr [bp - 0xa14]
  F5D9:071B  ffb6eaf5       push word ptr [bp - 0xa16]
  F5D9:071F  9add04baf8     lcall memcpy
  F5D9:0724  83c416         add sp, 0x16
  F5D9:0727  8b46fa         mov ax, word ptr [bp - 6]
  F5D9:072A  b104           mov cl, 4
  F5D9:072C  d3e8           shr ax, cl
  F5D9:072E  0146f4         add word ptr [bp - 0xc], ax
  F5D9:0731  8b46f4         mov ax, word ptr [bp - 0xc]
  F5D9:0734  2bd2           sub dx, dx
  F5D9:0736  b91000         mov cx, 0x10
loc_F5D9_0739:
  F5D9:0739  d1e0           shl ax, 1
  F5D9:073B  d1d2           rcl dx, 1
  F5D9:073D  e2fa           loop loc_F5D9_0739
  F5D9:073F  eb36           jmp loc_F5D9_0777
loc_F5D9_0741:
  F5D9:0741  ff76f8         push word ptr [bp - 8]
  F5D9:0744  8d86eef5       lea ax, [bp - 0xa12]
  F5D9:0748  16             push ss
  F5D9:0749  50             push ax
  F5D9:074A  ffb6ecf5       push word ptr [bp - 0xa14]
  F5D9:074E  ffb6eaf5       push word ptr [bp - 0xa16]
  F5D9:0752  9add04baf8     lcall memcpy
  F5D9:0757  83c40a         add sp, 0xa
  F5D9:075A  8b46f8         mov ax, word ptr [bp - 8]
  F5D9:075D  b104           mov cl, 4
  F5D9:075F  d3e8           shr ax, cl
  F5D9:0761  0146f4         add word ptr [bp - 0xc], ax
  F5D9:0764  c746f20000     mov word ptr [bp - 0xe], 0
  F5D9:0769  8b46f4         mov ax, word ptr [bp - 0xc]
  F5D9:076C  2bd2           sub dx, dx
  F5D9:076E  b91000         mov cx, 0x10
loc_F5D9_0771:
  F5D9:0771  d1e0           shl ax, 1
  F5D9:0773  d1d2           rcl dx, 1
  F5D9:0775  e2fa           loop loc_F5D9_0771
loc_F5D9_0777:
  F5D9:0777  0346f2         add ax, word ptr [bp - 0xe]
  F5D9:077A  83d200         adc dx, 0
  F5D9:077D  8986eaf5       mov word ptr [bp - 0xa16], ax
  F5D9:0781  8996ecf5       mov word ptr [bp - 0xa14], dx
  F5D9:0785  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0788:
  F5D9:0788  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:078B  3b46f6         cmp ax, word ptr [bp - 0xa]
  F5D9:078E  7303           jae loc_F5D9_0793
  F5D9:0790  e907ff         jmp loc_F5D9_069A
loc_F5D9_0793:
  F5D9:0793  b88000         mov ax, 0x80
  F5D9:0796  50             push ax
  F5D9:0797  0e             push cs
  F5D9:0798  e8ad02         call select_bank
  F5D9:079B  2bc0           sub ax, ax
  F5D9:079D  50             push ax
  F5D9:079E  9ad7026ef2     lcall scsi_set_status
  F5D9:07A3  83c404         add sp, 4
  F5D9:07A6  5f             pop di
  F5D9:07A7  1f             pop ds
  F5D9:07A8  8be5           mov sp, bp
  F5D9:07AA  5d             pop bp
  F5D9:07AB  cb             retf 

; ---------------- put_char   linear F653C
; one character, normal
; called from F2B8:1052
put_char:
  F5D9:07AC  55             push bp
  F5D9:07AD  8bec           mov bp, sp
  F5D9:07AF  83ec04         sub sp, 4
  F5D9:07B2  1e             push ds
  F5D9:07B3  b84000         mov ax, 0x40
  F5D9:07B6  8ed8           mov ds, ax
  F5D9:07B8  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:07BD  c746fe0080     mov word ptr [bp - 2], 0x8000
  F5D9:07C2  b89d00         mov ax, 0x9d
  F5D9:07C5  50             push ax
  F5D9:07C6  0e             push cs
  F5D9:07C7  e87e02         call select_bank
  F5D9:07CA  8a460a         mov al, byte ptr [bp + 0xa]
  F5D9:07CD  2ae4           sub ah, ah
  F5D9:07CF  b106           mov cl, 6
  F5D9:07D1  d3e0           shl ax, cl
  F5D9:07D3  8a4e08         mov cl, byte ptr [bp + 8]
  F5D9:07D6  2aed           sub ch, ch
  F5D9:07D8  03c1           add ax, cx
  F5D9:07DA  c45efc         les bx, ptr [bp - 4]
  F5D9:07DD  03d8           add bx, ax
  F5D9:07DF  8a4606         mov al, byte ptr [bp + 6]
  F5D9:07E2  268807         mov byte ptr es:[bx], al
  F5D9:07E5  b88000         mov ax, 0x80
  F5D9:07E8  50             push ax
  F5D9:07E9  0e             push cs
  F5D9:07EA  e85b02         call select_bank
  F5D9:07ED  83c404         add sp, 4
  F5D9:07F0  1f             pop ds
  F5D9:07F1  8be5           mov sp, bp
  F5D9:07F3  5d             pop bp
  F5D9:07F4  cb             retf 

; ---------------- put_char_attr   linear F6585
; one character with the present attribute
; called from F6CB:0E83, F7D0:013C, F7D0:015D, F7D0:0176, F7D0:018F
put_char_attr:
  F5D9:07F5  55             push bp
  F5D9:07F6  8bec           mov bp, sp
  F5D9:07F8  83ec04         sub sp, 4
  F5D9:07FB  1e             push ds
  F5D9:07FC  b84000         mov ax, 0x40
  F5D9:07FF  8ed8           mov ds, ax
  F5D9:0801  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:0806  c746fe0080     mov word ptr [bp - 2], 0x8000
  F5D9:080B  b89d00         mov ax, 0x9d
  F5D9:080E  50             push ax
  F5D9:080F  0e             push cs
  F5D9:0810  e83502         call select_bank
  F5D9:0813  833ef80000     cmp word ptr [0xf8], 0                 ; text_attribute
  F5D9:0818  7404           je loc_F5D9_081E
  F5D9:081A  804e0680       or byte ptr [bp + 6], 0x80
loc_F5D9_081E:
  F5D9:081E  8a460a         mov al, byte ptr [bp + 0xa]
  F5D9:0821  2ae4           sub ah, ah
  F5D9:0823  b106           mov cl, 6
  F5D9:0825  d3e0           shl ax, cl
  F5D9:0827  8a4e08         mov cl, byte ptr [bp + 8]
  F5D9:082A  2aed           sub ch, ch
  F5D9:082C  03c1           add ax, cx
  F5D9:082E  c45efc         les bx, ptr [bp - 4]
  F5D9:0831  03d8           add bx, ax
  F5D9:0833  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0836  268807         mov byte ptr es:[bx], al
  F5D9:0839  b88000         mov ax, 0x80
  F5D9:083C  50             push ax
  F5D9:083D  0e             push cs
  F5D9:083E  e80702         call select_bank
  F5D9:0841  83c404         add sp, 4
  F5D9:0844  1f             pop ds
  F5D9:0845  8be5           mov sp, bp
  F5D9:0847  5d             pop bp
  F5D9:0848  cb             retf 

; ---------------- put_string   linear F65D9
; text up to its zero byte
; called from F6CB:02A7, F6CB:02BA, F6CB:02CE, F6CB:02E2, F6CB:0317, F6CB:032A, F6CB:033E, F6CB:0352, F6CB:0386, F6CB:0399, F6CB:03AD, F6CB:03C1 and 22 more
put_string:
  F5D9:0849  55             push bp
  F5D9:084A  8bec           mov bp, sp
  F5D9:084C  83ec0c         sub sp, 0xc
  F5D9:084F  1e             push ds
  F5D9:0850  b84000         mov ax, 0x40
  F5D9:0853  8ed8           mov ds, ax
  F5D9:0855  c746f40000     mov word ptr [bp - 0xc], 0
  F5D9:085A  c746f60080     mov word ptr [bp - 0xa], 0x8000
  F5D9:085F  b89d00         mov ax, 0x9d
  F5D9:0862  50             push ax
  F5D9:0863  0e             push cs
  F5D9:0864  e8e101         call select_bank
  F5D9:0867  8a460c         mov al, byte ptr [bp + 0xc]
  F5D9:086A  2ae4           sub ah, ah
  F5D9:086C  b106           mov cl, 6
  F5D9:086E  d3e0           shl ax, cl
  F5D9:0870  8a4e0a         mov cl, byte ptr [bp + 0xa]
  F5D9:0873  2aed           sub ch, ch
  F5D9:0875  03c1           add ax, cx
  F5D9:0877  8946fa         mov word ptr [bp - 6], ax
  F5D9:087A  ff7608         push word ptr [bp + 8]
  F5D9:087D  ff7606         push word ptr [bp + 6]
  F5D9:0880  9ae802baf8     lcall strlen
  F5D9:0885  8946fc         mov word ptr [bp - 4], ax
  F5D9:0888  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:088D  eb35           jmp loc_F5D9_08C4
loc_F5D9_088F:
  F5D9:088F  c45e06         les bx, ptr [bp + 6]
  F5D9:0892  8bcb           mov cx, bx
  F5D9:0894  8cc3           mov bx, es
  F5D9:0896  034efe         add cx, word ptr [bp - 2]
  F5D9:0899  8bd9           mov bx, cx
  F5D9:089B  268a07         mov al, byte ptr es:[bx]
  F5D9:089E  8846f9         mov byte ptr [bp - 7], al
  F5D9:08A1  833ef80000     cmp word ptr [0xf8], 0                 ; text_attribute
  F5D9:08A6  7404           je loc_F5D9_08AC
  F5D9:08A8  804ef980       or byte ptr [bp - 7], 0x80
loc_F5D9_08AC:
  F5D9:08AC  c45ef4         les bx, ptr [bp - 0xc]
  F5D9:08AF  8bcb           mov cx, bx
  F5D9:08B1  8cc3           mov bx, es
  F5D9:08B3  034efa         add cx, word ptr [bp - 6]
  F5D9:08B6  8bd9           mov bx, cx
  F5D9:08B8  8a46f9         mov al, byte ptr [bp - 7]
  F5D9:08BB  268807         mov byte ptr es:[bx], al
  F5D9:08BE  ff46fa         inc word ptr [bp - 6]
  F5D9:08C1  ff46fe         inc word ptr [bp - 2]
loc_F5D9_08C4:
  F5D9:08C4  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:08C7  3b46fc         cmp ax, word ptr [bp - 4]
  F5D9:08CA  7cc3           jl loc_F5D9_088F
  F5D9:08CC  b88000         mov ax, 0x80
  F5D9:08CF  50             push ax
  F5D9:08D0  0e             push cs
  F5D9:08D1  e87401         call select_bank
  F5D9:08D4  83c408         add sp, 8
  F5D9:08D7  1f             pop ds
  F5D9:08D8  8be5           mov sp, bp
  F5D9:08DA  5d             pop bp
  F5D9:08DB  cb             retf 

; ---------------- put_chars   linear F666C
; a given number of characters
; called from F6CB:06D6, F6CB:0773
put_chars:
  F5D9:08DC  55             push bp
  F5D9:08DD  8bec           mov bp, sp
  F5D9:08DF  83ec0c         sub sp, 0xc
  F5D9:08E2  1e             push ds
  F5D9:08E3  b84000         mov ax, 0x40
  F5D9:08E6  8ed8           mov ds, ax
  F5D9:08E8  c746f40000     mov word ptr [bp - 0xc], 0
  F5D9:08ED  c746f60080     mov word ptr [bp - 0xa], 0x8000
  F5D9:08F2  b89d00         mov ax, 0x9d
  F5D9:08F5  50             push ax
  F5D9:08F6  0e             push cs
  F5D9:08F7  e84e01         call select_bank
  F5D9:08FA  8a460e         mov al, byte ptr [bp + 0xe]
  F5D9:08FD  2ae4           sub ah, ah
  F5D9:08FF  b106           mov cl, 6
  F5D9:0901  d3e0           shl ax, cl
  F5D9:0903  8a4e0c         mov cl, byte ptr [bp + 0xc]
  F5D9:0906  2aed           sub ch, ch
  F5D9:0908  03c1           add ax, cx
  F5D9:090A  8946fa         mov word ptr [bp - 6], ax
  F5D9:090D  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0910  2ae4           sub ah, ah
  F5D9:0912  8946fc         mov word ptr [bp - 4], ax
  F5D9:0915  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:091A  eb35           jmp loc_F5D9_0951
loc_F5D9_091C:
  F5D9:091C  c45e08         les bx, ptr [bp + 8]
  F5D9:091F  8bcb           mov cx, bx
  F5D9:0921  8cc3           mov bx, es
  F5D9:0923  034efe         add cx, word ptr [bp - 2]
  F5D9:0926  8bd9           mov bx, cx
  F5D9:0928  268a07         mov al, byte ptr es:[bx]
  F5D9:092B  8846f9         mov byte ptr [bp - 7], al
  F5D9:092E  833ef80000     cmp word ptr [0xf8], 0                 ; text_attribute
  F5D9:0933  7404           je loc_F5D9_0939
  F5D9:0935  804ef980       or byte ptr [bp - 7], 0x80
loc_F5D9_0939:
  F5D9:0939  c45ef4         les bx, ptr [bp - 0xc]
  F5D9:093C  8bcb           mov cx, bx
  F5D9:093E  8cc3           mov bx, es
  F5D9:0940  034efa         add cx, word ptr [bp - 6]
  F5D9:0943  8bd9           mov bx, cx
  F5D9:0945  8a46f9         mov al, byte ptr [bp - 7]
  F5D9:0948  268807         mov byte ptr es:[bx], al
  F5D9:094B  ff46fa         inc word ptr [bp - 6]
  F5D9:094E  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0951:
  F5D9:0951  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:0954  3b46fc         cmp ax, word ptr [bp - 4]
  F5D9:0957  7cc3           jl loc_F5D9_091C
  F5D9:0959  b88000         mov ax, 0x80
  F5D9:095C  50             push ax
  F5D9:095D  0e             push cs
  F5D9:095E  e8e700         call select_bank
  F5D9:0961  83c404         add sp, 4
  F5D9:0964  1f             pop ds
  F5D9:0965  8be5           mov sp, bp
  F5D9:0967  5d             pop bp
  F5D9:0968  cb             retf 

; ---------------- set_text_attribute   linear F66F9
; 0 normal, 1 inverse
; called from F6CB:0295, F6CB:0305, F6CB:0374, F6CB:04FF, F6CB:0536, F6CB:05D4, F6CB:060C, F6CB:06AA, F6CB:06EE, F6CB:0748, F6CB:078B, F6CB:07E5 and 13 more
set_text_attribute:
  F5D9:0969  55             push bp
  F5D9:096A  8bec           mov bp, sp
  F5D9:096C  1e             push ds
  F5D9:096D  b84000         mov ax, 0x40
  F5D9:0970  8ed8           mov ds, ax
  F5D9:0972  8b4606         mov ax, word ptr [bp + 6]
  F5D9:0975  a3f800         mov word ptr [0xf8], ax                ; text_attribute
  F5D9:0978  1f             pop ds
  F5D9:0979  5d             pop bp
  F5D9:097A  cb             retf 

; ---------------- clear_text_area   linear F670B
; clears the text area of the PC, 24 lines of 36
; called from F2B8:103B
clear_text_area:
  F5D9:097B  55             push bp
  F5D9:097C  8bec           mov bp, sp
  F5D9:097E  83ec0a         sub sp, 0xa
  F5D9:0981  1e             push ds
  F5D9:0982  b84000         mov ax, 0x40
  F5D9:0985  8ed8           mov ds, ax
  F5D9:0987  c746f60000     mov word ptr [bp - 0xa], 0
  F5D9:098C  c746f80080     mov word ptr [bp - 8], 0x8000
  F5D9:0991  b89d00         mov ax, 0x9d
  F5D9:0994  50             push ax
  F5D9:0995  0e             push cs
  F5D9:0996  e8af00         call select_bank
  F5D9:0999  c746fa8200     mov word ptr [bp - 6], 0x82
  F5D9:099E  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:09A3  eb2a           jmp loc_F5D9_09CF
loc_F5D9_09A5:
  F5D9:09A5  c746fc0000     mov word ptr [bp - 4], 0
  F5D9:09AA  eb16           jmp loc_F5D9_09C2
loc_F5D9_09AC:
  F5D9:09AC  c45ef6         les bx, ptr [bp - 0xa]
  F5D9:09AF  8bcb           mov cx, bx
  F5D9:09B1  8cc3           mov bx, es
  F5D9:09B3  034efa         add cx, word ptr [bp - 6]
  F5D9:09B6  034efc         add cx, word ptr [bp - 4]
  F5D9:09B9  8bd9           mov bx, cx
  F5D9:09BB  26c60720       mov byte ptr es:[bx], 0x20
  F5D9:09BF  ff46fc         inc word ptr [bp - 4]
loc_F5D9_09C2:
  F5D9:09C2  837efc24       cmp word ptr [bp - 4], 0x24
  F5D9:09C6  7ce4           jl loc_F5D9_09AC
  F5D9:09C8  8346fa40       add word ptr [bp - 6], 0x40
  F5D9:09CC  ff46fe         inc word ptr [bp - 2]
loc_F5D9_09CF:
  F5D9:09CF  837efe18       cmp word ptr [bp - 2], 0x18
  F5D9:09D3  7cd0           jl loc_F5D9_09A5
  F5D9:09D5  b88000         mov ax, 0x80
  F5D9:09D8  50             push ax
  F5D9:09D9  0e             push cs
  F5D9:09DA  e86b00         call select_bank
  F5D9:09DD  83c404         add sp, 4
  F5D9:09E0  1f             pop ds
  F5D9:09E1  8be5           mov sp, bp
  F5D9:09E3  5d             pop bp
  F5D9:09E4  cb             retf 

; ---------------- frame_interrupt_on   linear F6775
; V50 interrupt 7 on
; called from F5D9:0A2A
frame_interrupt_on:
  F5D9:09E5  55             push bp
  F5D9:09E6  8bec           mov bp, sp
  F5D9:09E8  1e             push ds
  F5D9:09E9  b84000         mov ax, 0x40
  F5D9:09EC  8ed8           mov ds, ax
  F5D9:09EE  ba02f8         mov dx, 0xf802
  F5D9:09F1  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F5D9:09F2  247f           and al, 0x7f
  F5D9:09F4  ba02f8         mov dx, 0xf802
  F5D9:09F7  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F5D9:09F8  1f             pop ds
  F5D9:09F9  5d             pop bp
  F5D9:09FA  cb             retf 

; ---------------- frame_interrupt_off   linear F678B
; V50 interrupt 7 off
; called from F2B8:0F71
frame_interrupt_off:
  F5D9:09FB  55             push bp
  F5D9:09FC  8bec           mov bp, sp
  F5D9:09FE  1e             push ds
  F5D9:09FF  b84000         mov ax, 0x40
  F5D9:0A02  8ed8           mov ds, ax
  F5D9:0A04  ba02f8         mov dx, 0xf802
  F5D9:0A07  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F5D9:0A08  0c80           or al, 0x80
  F5D9:0A0A  ba02f8         mov dx, 0xf802
  F5D9:0A0D  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F5D9:0A0E  1f             pop ds
  F5D9:0A0F  5d             pop bp
  F5D9:0A10  cb             retf 

; ---------------- freeze_pending_check   linear F67A1
; every 250 ms: starts the single freeze that waits
; called from F000:21EC
freeze_pending_check:
  F5D9:0A11  55             push bp
  F5D9:0A12  8bec           mov bp, sp
  F5D9:0A14  1e             push ds
  F5D9:0A15  b84000         mov ax, 0x40
  F5D9:0A18  8ed8           mov ds, ax
  F5D9:0A1A  833ece2201     cmp word ptr [0x22ce], 1               ; freeze_pending
  F5D9:0A1F  7512           jne loc_F5D9_0A33
loc_F5D9_0A21:
  F5D9:0A21  ba00f8         mov dx, 0xf800
  F5D9:0A24  ec             in al, dx                              ; port F800 v50_interrupt_control
  F5D9:0A25  a880           test al, 0x80
  F5D9:0A27  75f8           jne loc_F5D9_0A21
  F5D9:0A29  0e             push cs
  F5D9:0A2A  e8b8ff         call frame_interrupt_on
  F5D9:0A2D  c706ce220000   mov word ptr [0x22ce], 0               ; freeze_pending
loc_F5D9_0A33:
  F5D9:0A33  1f             pop ds
  F5D9:0A34  5d             pop bp
  F5D9:0A35  cb             retf 

; ---------------- set_freeze_pending   linear F67C6
; 1 = freeze waits for the next check
; called from F2B8:0F79
set_freeze_pending:
  F5D9:0A36  55             push bp
  F5D9:0A37  8bec           mov bp, sp
  F5D9:0A39  1e             push ds
  F5D9:0A3A  b84000         mov ax, 0x40
  F5D9:0A3D  8ed8           mov ds, ax
  F5D9:0A3F  8b4606         mov ax, word ptr [bp + 6]
  F5D9:0A42  a3ce22         mov word ptr [0x22ce], ax              ; freeze_pending
  F5D9:0A45  1f             pop ds
  F5D9:0A46  5d             pop bp
  F5D9:0A47  cb             retf 

; ---------------- select_bank   linear F67D8
; port 100
; called from F2B8:0647, F2B8:067E, F2B8:0729, F2B8:07B0, F2B8:07E7, F2B8:08A1, F2B8:092D, F2B8:0966, F5D9:00E1, F5D9:019C, F5D9:023F, F5D9:0272 and 31 more
select_bank:
  F5D9:0A48  55             push bp
  F5D9:0A49  8bec           mov bp, sp
  F5D9:0A4B  1e             push ds
  F5D9:0A4C  b84000         mov ax, 0x40
  F5D9:0A4F  8ed8           mov ds, ax
  F5D9:0A51  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0A54  ba0001         mov dx, 0x100
  F5D9:0A57  ee             out dx, al                             ; port 0100 image_bank
  F5D9:0A58  1f             pop ds
  F5D9:0A59  5d             pop bp
  F5D9:0A5A  cb             retf 

; ---------------- out_21A   linear F67EB
; kind of cursor
; called from F000:203A, F2B8:0FE7
out_21A:
  F5D9:0A5B  55             push bp
  F5D9:0A5C  8bec           mov bp, sp
  F5D9:0A5E  1e             push ds
  F5D9:0A5F  b84000         mov ax, 0x40
  F5D9:0A62  8ed8           mov ds, ax
  F5D9:0A64  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0A67  ba1a02         mov dx, 0x21a
  F5D9:0A6A  ee             out dx, al                             ; port 021A cursor_kind
  F5D9:0A6B  1f             pop ds
  F5D9:0A6C  5d             pop bp
  F5D9:0A6D  cb             retf 

; ---------------- out_21E   linear F67FE
; first horizontal cursor position
; called from F000:2042, F2B8:0FFD
out_21E:
  F5D9:0A6E  55             push bp
  F5D9:0A6F  8bec           mov bp, sp
  F5D9:0A71  1e             push ds
  F5D9:0A72  b84000         mov ax, 0x40
  F5D9:0A75  8ed8           mov ds, ax
  F5D9:0A77  8b4606         mov ax, word ptr [bp + 6]
  F5D9:0A7A  ba1e02         mov dx, 0x21e
  F5D9:0A7D  ee             out dx, al                             ; port 021E cursor_x1
  F5D9:0A7E  1f             pop ds
  F5D9:0A7F  5d             pop bp
  F5D9:0A80  cb             retf 

; ---------------- out_21C   linear F6811
; second horizontal cursor position
; called from F000:204A, F2B8:1014
out_21C:
  F5D9:0A81  55             push bp
  F5D9:0A82  8bec           mov bp, sp
  F5D9:0A84  1e             push ds
  F5D9:0A85  b84000         mov ax, 0x40
  F5D9:0A88  8ed8           mov ds, ax
  F5D9:0A8A  8b4606         mov ax, word ptr [bp + 6]
  F5D9:0A8D  ba1c02         mov dx, 0x21c
  F5D9:0A90  ee             out dx, al                             ; port 021C cursor_x2
  F5D9:0A91  1f             pop ds
  F5D9:0A92  5d             pop bp
  F5D9:0A93  cb             retf 

; ---------------- out_214   linear F6824
; first vertical cursor position
; called from F000:2052, F2B8:101F
out_214:
  F5D9:0A94  55             push bp
  F5D9:0A95  8bec           mov bp, sp
  F5D9:0A97  1e             push ds
  F5D9:0A98  b84000         mov ax, 0x40
  F5D9:0A9B  8ed8           mov ds, ax
  F5D9:0A9D  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0AA0  ba1402         mov dx, 0x214
  F5D9:0AA3  ee             out dx, al                             ; port 0214 cursor_y1
  F5D9:0AA4  1f             pop ds
  F5D9:0AA5  5d             pop bp
  F5D9:0AA6  cb             retf 

; ---------------- out_212   linear F6837
; second vertical cursor position
; called from F000:205A, F2B8:102D
out_212:
  F5D9:0AA7  55             push bp
  F5D9:0AA8  8bec           mov bp, sp
  F5D9:0AAA  1e             push ds
  F5D9:0AAB  b84000         mov ax, 0x40
  F5D9:0AAE  8ed8           mov ds, ax
  F5D9:0AB0  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0AB3  ba1202         mov dx, 0x212
  F5D9:0AB6  ee             out dx, al                             ; port 0212 cursor_y2
  F5D9:0AB7  1f             pop ds
  F5D9:0AB8  5d             pop bp
  F5D9:0AB9  cb             retf 

; ---------------- port218_bit0_on   linear F684A
; scan runs
; called from F000:2081, F2B8:0F9C
port218_bit0_on:
  F5D9:0ABA  55             push bp
  F5D9:0ABB  8bec           mov bp, sp
  F5D9:0ABD  1e             push ds
  F5D9:0ABE  b84000         mov ax, 0x40
  F5D9:0AC1  8ed8           mov ds, ax
  F5D9:0AC3  800ecc2201     or byte ptr [0x22cc], 1                ; port218_copy
  F5D9:0AC8  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0ACB  ba1802         mov dx, 0x218
  F5D9:0ACE  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0ACF  1f             pop ds
  F5D9:0AD0  5d             pop bp
  F5D9:0AD1  cb             retf 

; ---------------- port218_bit0_off   linear F6862
; scan held, before a restart
; called from F000:206F, F2B8:0F94
port218_bit0_off:
  F5D9:0AD2  55             push bp
  F5D9:0AD3  8bec           mov bp, sp
  F5D9:0AD5  1e             push ds
  F5D9:0AD6  b84000         mov ax, 0x40
  F5D9:0AD9  8ed8           mov ds, ax
  F5D9:0ADB  8026cc22fe     and byte ptr [0x22cc], 0xfe            ; port218_copy
  F5D9:0AE0  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0AE3  ba1802         mov dx, 0x218
  F5D9:0AE6  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0AE7  1f             pop ds
  F5D9:0AE8  5d             pop bp
  F5D9:0AE9  cb             retf 

; ---------------- port218_bit1_off   linear F687A
; display follows the scan
; called from F000:2074, F2B8:0FB8
port218_bit1_off:
  F5D9:0AEA  55             push bp
  F5D9:0AEB  8bec           mov bp, sp
  F5D9:0AED  1e             push ds
  F5D9:0AEE  b84000         mov ax, 0x40
  F5D9:0AF1  8ed8           mov ds, ax
  F5D9:0AF3  8026cc22fd     and byte ptr [0x22cc], 0xfd            ; port218_copy
  F5D9:0AF8  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0AFB  ba1802         mov dx, 0x218
  F5D9:0AFE  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0AFF  1f             pop ds
  F5D9:0B00  5d             pop bp
  F5D9:0B01  cb             retf 

; ---------------- port218_bit1_on   linear F6892
; display keeps the picture
; called from F2B8:0FB0
port218_bit1_on:
  F5D9:0B02  55             push bp
  F5D9:0B03  8bec           mov bp, sp
  F5D9:0B05  1e             push ds
  F5D9:0B06  b84000         mov ax, 0x40
  F5D9:0B09  8ed8           mov ds, ax
  F5D9:0B0B  800ecc2202     or byte ptr [0x22cc], 2                ; port218_copy
  F5D9:0B10  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0B13  ba1802         mov dx, 0x218
  F5D9:0B16  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0B17  1f             pop ds
  F5D9:0B18  5d             pop bp
  F5D9:0B19  cb             retf 

; ---------------- port218_bit3_on   linear F68AA
; image memory frozen
; called from F2B8:0721, F5D9:0393, F5D9:0524
port218_bit3_on:
  F5D9:0B1A  55             push bp
  F5D9:0B1B  8bec           mov bp, sp
  F5D9:0B1D  1e             push ds
  F5D9:0B1E  b84000         mov ax, 0x40
  F5D9:0B21  8ed8           mov ds, ax
  F5D9:0B23  800ecc2208     or byte ptr [0x22cc], 8                ; port218_copy
  F5D9:0B28  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0B2B  ba1802         mov dx, 0x218
  F5D9:0B2E  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0B2F  1f             pop ds
  F5D9:0B30  5d             pop bp
  F5D9:0B31  cb             retf 

; ---------------- port218_bit3_off   linear F68C2
; image memory running
; called from F5D9:00D9, F5D9:026A, F5D9:0518
port218_bit3_off:
  F5D9:0B32  55             push bp
  F5D9:0B33  8bec           mov bp, sp
  F5D9:0B35  1e             push ds
  F5D9:0B36  b84000         mov ax, 0x40
  F5D9:0B39  8ed8           mov ds, ax
  F5D9:0B3B  8026cc22f7     and byte ptr [0x22cc], 0xf7            ; port218_copy
  F5D9:0B40  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0B43  ba1802         mov dx, 0x218
  F5D9:0B46  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0B47  1f             pop ds
  F5D9:0B48  5d             pop bp
  F5D9:0B49  cb             retf 

; ---------------- set_scan_mode   linear F68DA
; ports 216 and 218 for each mode
; called from F000:2017, F2B8:0E16
set_scan_mode:
  F5D9:0B4A  55             push bp
  F5D9:0B4B  8bec           mov bp, sp
  F5D9:0B4D  1e             push ds
  F5D9:0B4E  b84000         mov ax, 0x40
  F5D9:0B51  8ed8           mov ds, ax
  F5D9:0B53  8b5e06         mov bx, word ptr [bp + 6]
  F5D9:0B56  83fb0d         cmp bx, 0xd
  F5D9:0B59  7603           jbe loc_F5D9_0B5E
  F5D9:0B5B  e93e01         jmp loc_F5D9_0C9C
loc_F5D9_0B5E:
  F5D9:0B5E  d1e3           shl bx, 1
  F5D9:0B60  2effa7650b     jmp word ptr cs:[bx + 0xb65]
  ; jump table, 14 entries
  F5D9:0B65  .dw loc_F5D9_0B81   ; 0
  F5D9:0B67  .dw loc_F5D9_0B9D   ; 1
  F5D9:0B69  .dw loc_F5D9_0BBD   ; 2
  F5D9:0B6B  .dw loc_F5D9_0BDD   ; 3
  F5D9:0B6D  .dw loc_F5D9_0C02   ; 4
  F5D9:0B6F  .dw loc_F5D9_0C25   ; 5
  F5D9:0B71  .dw loc_F5D9_0C48   ; 6
  F5D9:0B73  .dw loc_F5D9_0BDD   ; 7
  F5D9:0B75  .dw loc_F5D9_0C25   ; 8
  F5D9:0B77  .dw loc_F5D9_0B9D   ; 9
  F5D9:0B79  .dw loc_F5D9_0C54   ; 10
  F5D9:0B7B  .dw loc_F5D9_0C77   ; 11
  F5D9:0B7D  .dw loc_F5D9_0BBD   ; 12
  F5D9:0B7F  .dw loc_F5D9_0BDD   ; 13
loc_F5D9_0B81:
  F5D9:0B81  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0B86  800ecc22e0     or byte ptr [0x22cc], 0xe0             ; port218_copy
  F5D9:0B8B  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0B8E  ba1802         mov dx, 0x218
  F5D9:0B91  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0B92  0e             push cs
  F5D9:0B93  e80d02         call is_mains_60Hz
  F5D9:0B96  0bc0           or ax, ax
  F5D9:0B98  2bc0           sub ax, ax
  F5D9:0B9A  e9fb00         jmp loc_F5D9_0C98
loc_F5D9_0B9D:
  F5D9:0B9D  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0BA2  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0BA5  ba1802         mov dx, 0x218
  F5D9:0BA8  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0BA9  0e             push cs
  F5D9:0BAA  e8f601         call is_mains_60Hz
  F5D9:0BAD  0bc0           or ax, ax
  F5D9:0BAF  b80c00         mov ax, 0xc
  F5D9:0BB2  ba1602         mov dx, 0x216
  F5D9:0BB5  7403           je loc_F5D9_0BBA
  F5D9:0BB7  e9e100         jmp loc_F5D9_0C9B
loc_F5D9_0BBA:
  F5D9:0BBA  e9de00         jmp loc_F5D9_0C9B
loc_F5D9_0BBD:
  F5D9:0BBD  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0BC2  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0BC5  ba1802         mov dx, 0x218
  F5D9:0BC8  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0BC9  0e             push cs
  F5D9:0BCA  e8d601         call is_mains_60Hz
  F5D9:0BCD  0bc0           or ax, ax
  F5D9:0BCF  7506           jne loc_F5D9_0BD7
  F5D9:0BD1  b85100         mov ax, 0x51
  F5D9:0BD4  e9c100         jmp loc_F5D9_0C98
loc_F5D9_0BD7:
  F5D9:0BD7  b85500         mov ax, 0x55
  F5D9:0BDA  e9bb00         jmp loc_F5D9_0C98
loc_F5D9_0BDD:
  F5D9:0BDD  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0BE2  800ecc2220     or byte ptr [0x22cc], 0x20             ; port218_copy
loc_F5D9_0BE7:
  F5D9:0BE7  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0BEA  ba1802         mov dx, 0x218
  F5D9:0BED  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0BEE  0e             push cs
  F5D9:0BEF  e8b101         call is_mains_60Hz
  F5D9:0BF2  0bc0           or ax, ax
  F5D9:0BF4  7506           jne loc_F5D9_0BFC
  F5D9:0BF6  b89a00         mov ax, 0x9a
  F5D9:0BF9  e99c00         jmp loc_F5D9_0C98
loc_F5D9_0BFC:
  F5D9:0BFC  b89e00         mov ax, 0x9e
  F5D9:0BFF  e99600         jmp loc_F5D9_0C98
loc_F5D9_0C02:
  F5D9:0C02  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0C07  800ecc2220     or byte ptr [0x22cc], 0x20             ; port218_copy
  F5D9:0C0C  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0C0F  ba1802         mov dx, 0x218
  F5D9:0C12  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0C13  0e             push cs
  F5D9:0C14  e88c01         call is_mains_60Hz
  F5D9:0C17  0bc0           or ax, ax
  F5D9:0C19  7505           jne loc_F5D9_0C20
  F5D9:0C1B  b8e200         mov ax, 0xe2
  F5D9:0C1E  eb78           jmp loc_F5D9_0C98
loc_F5D9_0C20:
  F5D9:0C20  b8e600         mov ax, 0xe6
  F5D9:0C23  eb73           jmp loc_F5D9_0C98
loc_F5D9_0C25:
  F5D9:0C25  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0C2A  800ecc2260     or byte ptr [0x22cc], 0x60             ; port218_copy
  F5D9:0C2F  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0C32  ba1802         mov dx, 0x218
  F5D9:0C35  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0C36  0e             push cs
  F5D9:0C37  e86901         call is_mains_60Hz
  F5D9:0C3A  0bc0           or ax, ax
  F5D9:0C3C  7505           jne loc_F5D9_0C43
  F5D9:0C3E  b8eb00         mov ax, 0xeb
  F5D9:0C41  eb55           jmp loc_F5D9_0C98
loc_F5D9_0C43:
  F5D9:0C43  b8ef00         mov ax, 0xef
  F5D9:0C46  eb50           jmp loc_F5D9_0C98
loc_F5D9_0C48:
  F5D9:0C48  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0C4D  800ecc2280     or byte ptr [0x22cc], 0x80             ; port218_copy
  F5D9:0C52  eb93           jmp loc_F5D9_0BE7
loc_F5D9_0C54:
  F5D9:0C54  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0C59  800ecc2220     or byte ptr [0x22cc], 0x20             ; port218_copy
  F5D9:0C5E  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0C61  ba1802         mov dx, 0x218
  F5D9:0C64  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0C65  0e             push cs
  F5D9:0C66  e83a01         call is_mains_60Hz
  F5D9:0C69  0bc0           or ax, ax
  F5D9:0C6B  7505           jne loc_F5D9_0C72
  F5D9:0C6D  b80a00         mov ax, 0xa
  F5D9:0C70  eb26           jmp loc_F5D9_0C98
loc_F5D9_0C72:
  F5D9:0C72  b80e00         mov ax, 0xe
  F5D9:0C75  eb21           jmp loc_F5D9_0C98
loc_F5D9_0C77:
  F5D9:0C77  8026cc221f     and byte ptr [0x22cc], 0x1f            ; port218_copy
  F5D9:0C7C  800ecc2260     or byte ptr [0x22cc], 0x60             ; port218_copy
  F5D9:0C81  a0cc22         mov al, byte ptr [0x22cc]              ; port218_copy
  F5D9:0C84  ba1802         mov dx, 0x218
  F5D9:0C87  ee             out dx, al                             ; port 0218 scan_format
  F5D9:0C88  0e             push cs
  F5D9:0C89  e81701         call is_mains_60Hz
  F5D9:0C8C  0bc0           or ax, ax
  F5D9:0C8E  7505           jne loc_F5D9_0C95
  F5D9:0C90  b80b00         mov ax, 0xb
  F5D9:0C93  eb03           jmp loc_F5D9_0C98
loc_F5D9_0C95:
  F5D9:0C95  b80f00         mov ax, 0xf
loc_F5D9_0C98:
  F5D9:0C98  ba1602         mov dx, 0x216
loc_F5D9_0C9B:
  F5D9:0C9B  ee             out dx, al                             ; port 0216 scan_timing
loc_F5D9_0C9C:
  F5D9:0C9C  1f             pop ds
  F5D9:0C9D  5d             pop bp
  F5D9:0C9E  cb             retf 

; ---------------- out_210_low   linear F6A2F
; Port 210 bits 0 to 3: image source
; called from F000:2062
out_210_low:
  F5D9:0C9F  55             push bp
  F5D9:0CA0  8bec           mov bp, sp
  F5D9:0CA2  1e             push ds
  F5D9:0CA3  b84000         mov ax, 0x40
  F5D9:0CA6  8ed8           mov ds, ax
  F5D9:0CA8  8026cd22f0     and byte ptr [0x22cd], 0xf0            ; port210_copy
  F5D9:0CAD  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0CB0  240f           and al, 0xf
  F5D9:0CB2  0806cd22       or byte ptr [0x22cd], al               ; port210_copy
  F5D9:0CB6  a0cd22         mov al, byte ptr [0x22cd]              ; port210_copy
  F5D9:0CB9  ba1002         mov dx, 0x210
  F5D9:0CBC  ee             out dx, al                             ; port 0210 image_source
  F5D9:0CBD  1f             pop ds
  F5D9:0CBE  5d             pop bp
  F5D9:0CBF  cb             retf 

; ---------------- out_210_bit7   linear F6A50
; Port 210 bit 7: 1 for signals 5 and 6
; called from F000:1020, F000:206A
out_210_bit7:
  F5D9:0CC0  55             push bp
  F5D9:0CC1  8bec           mov bp, sp
  F5D9:0CC3  1e             push ds
  F5D9:0CC4  b84000         mov ax, 0x40
  F5D9:0CC7  8ed8           mov ds, ax
  F5D9:0CC9  807e0600       cmp byte ptr [bp + 6], 0
  F5D9:0CCD  7507           jne loc_F5D9_0CD6
  F5D9:0CCF  8026cd227f     and byte ptr [0x22cd], 0x7f            ; port210_copy
  F5D9:0CD4  eb05           jmp loc_F5D9_0CDB
loc_F5D9_0CD6:
  F5D9:0CD6  800ecd2280     or byte ptr [0x22cd], 0x80             ; port210_copy
loc_F5D9_0CDB:
  F5D9:0CDB  a0cd22         mov al, byte ptr [0x22cd]              ; port210_copy
  F5D9:0CDE  ba1002         mov dx, 0x210
  F5D9:0CE1  ee             out dx, al                             ; port 0210 image_source
  F5D9:0CE2  1f             pop ds
  F5D9:0CE3  5d             pop bp
  F5D9:0CE4  cb             retf 

; ---------------- clear_banks   linear F6A75
; fills banks with one value
; called from F000:2032, F2B8:0E73
clear_banks:
  F5D9:0CE5  55             push bp
  F5D9:0CE6  8bec           mov bp, sp
  F5D9:0CE8  83ec04         sub sp, 4
  F5D9:0CEB  1e             push ds
  F5D9:0CEC  b84000         mov ax, 0x40
  F5D9:0CEF  8ed8           mov ds, ax
  F5D9:0CF1  c746fc0080     mov word ptr [bp - 4], 0x8000
  F5D9:0CF6  837e0601       cmp word ptr [bp + 6], 1
  F5D9:0CFA  7d03           jge loc_F5D9_0CFF
  F5D9:0CFC  e98d00         jmp loc_F5D9_0D8C
loc_F5D9_0CFF:
  F5D9:0CFF  837e0614       cmp word ptr [bp + 6], 0x14
  F5D9:0D03  7e03           jle loc_F5D9_0D08
  F5D9:0D05  e98400         jmp loc_F5D9_0D8C
loc_F5D9_0D08:
  F5D9:0D08  2bc0           sub ax, ax
  F5D9:0D0A  50             push ax
  F5D9:0D0B  0e             push cs
  F5D9:0D0C  e839fd         call select_bank
  F5D9:0D0F  44             inc sp
  F5D9:0D10  44             inc sp
loc_F5D9_0D11:
  F5D9:0D11  ba5001         mov dx, 0x150
  F5D9:0D14  ec             in al, dx                              ; port 0150 status_in
  F5D9:0D15  a880           test al, 0x80
  F5D9:0D17  74f8           je loc_F5D9_0D11
  F5D9:0D19  c746fe0000     mov word ptr [bp - 2], 0
  F5D9:0D1E  eb58           jmp loc_F5D9_0D78
  F6AB0  .data 90                                               .
loc_F5D9_0D21:
  F5D9:0D21  ff76fe         push word ptr [bp - 2]
  F5D9:0D24  0e             push cs
  F5D9:0D25  e820fd         call select_bank
  F5D9:0D28  44             inc sp
  F5D9:0D29  44             inc sp
  F5D9:0D2A  fc             cld 
  F5D9:0D2B  06             push es
  F5D9:0D2C  b80080         mov ax, 0x8000
  F5D9:0D2F  8ec0           mov es, ax
  F5D9:0D31  bf0000         mov di, 0
  F5D9:0D34  b90080         mov cx, 0x8000
  F5D9:0D37  8a4608         mov al, byte ptr [bp + 8]
  F5D9:0D3A  8ae0           mov ah, al
  F5D9:0D3C  f3ab           rep stosw word ptr es:[di], ax
  F5D9:0D3E  b80090         mov ax, 0x9000
  F5D9:0D41  8ec0           mov es, ax
  F5D9:0D43  bf0000         mov di, 0
  F5D9:0D46  b90080         mov cx, 0x8000
  F5D9:0D49  8a4608         mov al, byte ptr [bp + 8]
  F5D9:0D4C  8ae0           mov ah, al
  F5D9:0D4E  f3ab           rep stosw word ptr es:[di], ax
  F5D9:0D50  b800a0         mov ax, 0xa000
  F5D9:0D53  8ec0           mov es, ax
  F5D9:0D55  bf0000         mov di, 0
  F5D9:0D58  b90080         mov cx, 0x8000
  F5D9:0D5B  8a4608         mov al, byte ptr [bp + 8]
  F5D9:0D5E  8ae0           mov ah, al
  F5D9:0D60  f3ab           rep stosw word ptr es:[di], ax
  F5D9:0D62  b800b0         mov ax, 0xb000
  F5D9:0D65  8ec0           mov es, ax
  F5D9:0D67  bf0000         mov di, 0
  F5D9:0D6A  b90080         mov cx, 0x8000
  F5D9:0D6D  8a4608         mov al, byte ptr [bp + 8]
  F5D9:0D70  8ae0           mov ah, al
  F5D9:0D72  f3ab           rep stosw word ptr es:[di], ax
  F5D9:0D74  07             pop es
  F5D9:0D75  ff46fe         inc word ptr [bp - 2]
loc_F5D9_0D78:
  F5D9:0D78  8b46fe         mov ax, word ptr [bp - 2]
  F5D9:0D7B  3b4606         cmp ax, word ptr [bp + 6]
  F5D9:0D7E  7d02           jge loc_F5D9_0D82
  F5D9:0D80  eb9f           jmp loc_F5D9_0D21
loc_F5D9_0D82:
  F5D9:0D82  b88000         mov ax, 0x80
  F5D9:0D85  50             push ax
  F5D9:0D86  0e             push cs
  F5D9:0D87  e8befc         call select_bank
  F5D9:0D8A  44             inc sp
  F5D9:0D8B  44             inc sp
loc_F5D9_0D8C:
  F5D9:0D8C  1f             pop ds
  F5D9:0D8D  8be5           mov sp, bp
  F5D9:0D8F  5d             pop bp
  F5D9:0D90  cb             retf 

; ---------------- set_mains_60Hz   linear F6B21
; Stores the mains frequency choice for set_scan_mode
; called from F000:037B
set_mains_60Hz:
  F5D9:0D91  55             push bp
  F5D9:0D92  8bec           mov bp, sp
  F5D9:0D94  1e             push ds
  F5D9:0D95  b84000         mov ax, 0x40
  F5D9:0D98  8ed8           mov ds, ax
  F5D9:0D9A  8b4606         mov ax, word ptr [bp + 6]
  F5D9:0D9D  a3d022         mov word ptr [0x22d0], ax              ; mains_60hz
  F5D9:0DA0  1f             pop ds
  F5D9:0DA1  5d             pop bp
  F5D9:0DA2  cb             retf 

; ---------------- is_mains_60Hz   linear F6B33
; 1 = 60 Hz
; pointer to it in data at 0D9D
; called from F5D9:0B93, F5D9:0BAA, F5D9:0BCA, F5D9:0BEF, F5D9:0C14, F5D9:0C37, F5D9:0C66, F5D9:0C89
is_mains_60Hz:
  F5D9:0DA3  55             push bp
  F5D9:0DA4  8bec           mov bp, sp
  F5D9:0DA6  1e             push ds
  F5D9:0DA7  b84000         mov ax, 0x40
  F5D9:0DAA  8ed8           mov ds, ax
  F5D9:0DAC  a1d022         mov ax, word ptr [0x22d0]              ; mains_60hz
  F5D9:0DAF  1f             pop ds
  F5D9:0DB0  5d             pop bp
  F5D9:0DB1  cb             retf 

; ---------------- out_170_mag_code   linear F6B42
; magnification code to NM11
; called from F000:140E
out_170_mag_code:
  F5D9:0DB2  55             push bp
  F5D9:0DB3  8bec           mov bp, sp
  F5D9:0DB5  1e             push ds
  F5D9:0DB6  b84000         mov ax, 0x40
  F5D9:0DB9  8ed8           mov ds, ax
  F5D9:0DBB  8a4606         mov al, byte ptr [bp + 6]
  F5D9:0DBE  ba7001         mov dx, 0x170
  F5D9:0DC1  ee             out dx, al                             ; port 0170 mag_code_nm11
  F5D9:0DC2  1f             pop ds
  F5D9:0DC3  5d             pop bp
  F5D9:0DC4  cb             retf 

; ---------------- wait_queue_room   linear F6B55
; waits until the send queue has room
; called from F2B8:0CD6
wait_queue_room:
  F6B5:0005  55             push bp
  F6B5:0006  8bec           mov bp, sp
  F6B5:0008  83ec04         sub sp, 4
  F6B5:000B  1e             push ds
  F6B5:000C  b84000         mov ax, 0x40
  F6B5:000F  8ed8           mov ds, ax
  F6B5:0011  8b4608         mov ax, word ptr [bp + 8]
  F6B5:0014  8946fc         mov word ptr [bp - 4], ax
  F6B5:0017  8b4606         mov ax, word ptr [bp + 6]
  F6B5:001A  8946fe         mov word ptr [bp - 2], ax
  F6B5:001D  8b46fc         mov ax, word ptr [bp - 4]
  F6B5:0020  8b56fe         mov dx, word ptr [bp - 2]
  F6B5:0023  1f             pop ds
  F6B5:0024  8be5           mov sp, bp
  F6B5:0026  5d             pop bp
  F6B5:0027  cb             retf 

; ---------------- read_word_argument   linear F6B78
; two bytes of a message as one word
; called from F2B8:0BDB, F2B8:0F5A
read_word_argument:
  F6B5:0028  55             push bp
  F6B5:0029  8bec           mov bp, sp
  F6B5:002B  83ec06         sub sp, 6
  F6B5:002E  1e             push ds
  F6B5:002F  b84000         mov ax, 0x40
  F6B5:0032  8ed8           mov ds, ax
  F6B5:0034  c45e06         les bx, ptr [bp + 6]
  F6B5:0037  ff4606         inc word ptr [bp + 6]
  F6B5:003A  268a07         mov al, byte ptr es:[bx]
  F6B5:003D  2ae4           sub ah, ah
  F6B5:003F  8946fc         mov word ptr [bp - 4], ax
  F6B5:0042  b108           mov cl, 8
  F6B5:0044  d366fc         shl word ptr [bp - 4], cl
  F6B5:0047  c45e06         les bx, ptr [bp + 6]
  F6B5:004A  ff4606         inc word ptr [bp + 6]
  F6B5:004D  268a07         mov al, byte ptr es:[bx]
  F6B5:0050  2ae4           sub ah, ah
  F6B5:0052  8946fa         mov word ptr [bp - 6], ax
  F6B5:0055  8b46fc         mov ax, word ptr [bp - 4]
  F6B5:0058  0346fa         add ax, word ptr [bp - 6]
  F6B5:005B  8946fe         mov word ptr [bp - 2], ax
  F6B5:005E  1f             pop ds
  F6B5:005F  8be5           mov sp, bp
  F6B5:0061  5d             pop bp
  F6B5:0062  cb             retf 

; ---------------- read_long_argument   linear F6BB3
; four bytes of a message as one long word
; called from F2B8:0CC9
read_long_argument:
  F6B5:0063  55             push bp
  F6B5:0064  8bec           mov bp, sp
  F6B5:0066  83ec14         sub sp, 0x14
  F6B5:0069  1e             push ds
  F6B5:006A  b84000         mov ax, 0x40
  F6B5:006D  8ed8           mov ds, ax
  F6B5:006F  c45e06         les bx, ptr [bp + 6]
  F6B5:0072  ff4606         inc word ptr [bp + 6]
  F6B5:0075  268a07         mov al, byte ptr es:[bx]
  F6B5:0078  2ae4           sub ah, ah
  F6B5:007A  2bd2           sub dx, dx
  F6B5:007C  8946f8         mov word ptr [bp - 8], ax
  F6B5:007F  8956fa         mov word ptr [bp - 6], dx
  F6B5:0082  8b46f8         mov ax, word ptr [bp - 8]
  F6B5:0085  8b56fa         mov dx, word ptr [bp - 6]
  F6B5:0088  b91800         mov cx, 0x18
loc_F6B5_008B:
  F6B5:008B  d1e0           shl ax, 1
  F6B5:008D  d1d2           rcl dx, 1
  F6B5:008F  e2fa           loop loc_F6B5_008B
  F6B5:0091  8946f8         mov word ptr [bp - 8], ax
  F6B5:0094  8956fa         mov word ptr [bp - 6], dx
  F6B5:0097  c45e06         les bx, ptr [bp + 6]
  F6B5:009A  ff4606         inc word ptr [bp + 6]
  F6B5:009D  268a07         mov al, byte ptr es:[bx]
  F6B5:00A0  2ae4           sub ah, ah
  F6B5:00A2  2bd2           sub dx, dx
  F6B5:00A4  8946f4         mov word ptr [bp - 0xc], ax
  F6B5:00A7  8956f6         mov word ptr [bp - 0xa], dx
  F6B5:00AA  8b46f4         mov ax, word ptr [bp - 0xc]
  F6B5:00AD  8b56f6         mov dx, word ptr [bp - 0xa]
  F6B5:00B0  b91000         mov cx, 0x10
loc_F6B5_00B3:
  F6B5:00B3  d1e0           shl ax, 1
  F6B5:00B5  d1d2           rcl dx, 1
  F6B5:00B7  e2fa           loop loc_F6B5_00B3
  F6B5:00B9  8946f4         mov word ptr [bp - 0xc], ax
  F6B5:00BC  8956f6         mov word ptr [bp - 0xa], dx
  F6B5:00BF  c45e06         les bx, ptr [bp + 6]
  F6B5:00C2  ff4606         inc word ptr [bp + 6]
  F6B5:00C5  268a07         mov al, byte ptr es:[bx]
  F6B5:00C8  2ae4           sub ah, ah
  F6B5:00CA  2bd2           sub dx, dx
  F6B5:00CC  8946f0         mov word ptr [bp - 0x10], ax
  F6B5:00CF  8956f2         mov word ptr [bp - 0xe], dx
  F6B5:00D2  8b46f0         mov ax, word ptr [bp - 0x10]
  F6B5:00D5  8b56f2         mov dx, word ptr [bp - 0xe]
  F6B5:00D8  b90800         mov cx, 8
loc_F6B5_00DB:
  F6B5:00DB  d1e0           shl ax, 1
  F6B5:00DD  d1d2           rcl dx, 1
  F6B5:00DF  e2fa           loop loc_F6B5_00DB
  F6B5:00E1  8946f0         mov word ptr [bp - 0x10], ax
  F6B5:00E4  8956f2         mov word ptr [bp - 0xe], dx
  F6B5:00E7  c45e06         les bx, ptr [bp + 6]
  F6B5:00EA  ff4606         inc word ptr [bp + 6]
  F6B5:00ED  268a07         mov al, byte ptr es:[bx]
  F6B5:00F0  2ae4           sub ah, ah
  F6B5:00F2  2bd2           sub dx, dx
  F6B5:00F4  8946ec         mov word ptr [bp - 0x14], ax
  F6B5:00F7  8956ee         mov word ptr [bp - 0x12], dx
  F6B5:00FA  8b46f8         mov ax, word ptr [bp - 8]
  F6B5:00FD  8b56fa         mov dx, word ptr [bp - 6]
  F6B5:0100  0346f4         add ax, word ptr [bp - 0xc]
  F6B5:0103  1356f6         adc dx, word ptr [bp - 0xa]
  F6B5:0106  0346f0         add ax, word ptr [bp - 0x10]
  F6B5:0109  1356f2         adc dx, word ptr [bp - 0xe]
  F6B5:010C  0346ec         add ax, word ptr [bp - 0x14]
  F6B5:010F  1356ee         adc dx, word ptr [bp - 0x12]
  F6B5:0112  8946fc         mov word ptr [bp - 4], ax
  F6B5:0115  8956fe         mov word ptr [bp - 2], dx
  F6B5:0118  8b46fc         mov ax, word ptr [bp - 4]
  F6B5:011B  8b56fe         mov dx, word ptr [bp - 2]
  F6B5:011E  1f             pop ds
  F6B5:011F  8be5           mov sp, bp
  F6B5:0121  5d             pop bp
  F6B5:0122  cb             retf 

; ---------------- copy_bytes_unused   linear F6C73
; never used
; called from nowhere directly
copy_bytes_unused:
  F6B5:0123  55             push bp
  F6B5:0124  8bec           mov bp, sp
  F6B5:0126  4c             dec sp
  F6B5:0127  4c             dec sp
  F6B5:0128  1e             push ds
  F6B5:0129  b84000         mov ax, 0x40
  F6B5:012C  8ed8           mov ds, ax
  F6B5:012E  c746fe0000     mov word ptr [bp - 2], 0
  F6B5:0133  eb21           jmp loc_F6B5_0156
loc_F6B5_0135:
  F6B5:0135  c45e06         les bx, ptr [bp + 6]
  F6B5:0138  8bcb           mov cx, bx
  F6B5:013A  8cc3           mov bx, es
  F6B5:013C  034efe         add cx, word ptr [bp - 2]
  F6B5:013F  8bd9           mov bx, cx
  F6B5:0141  268a07         mov al, byte ptr es:[bx]
  F6B5:0144  c45e0a         les bx, ptr [bp + 0xa]
  F6B5:0147  8bcb           mov cx, bx
  F6B5:0149  8cc3           mov bx, es
  F6B5:014B  034efe         add cx, word ptr [bp - 2]
  F6B5:014E  8bd9           mov bx, cx
  F6B5:0150  268807         mov byte ptr es:[bx], al
  F6B5:0153  ff46fe         inc word ptr [bp - 2]
loc_F6B5_0156:
  F6B5:0156  8b46fe         mov ax, word ptr [bp - 2]
  F6B5:0159  3b460e         cmp ax, word ptr [bp + 0xe]
  F6B5:015C  7cd7           jl loc_F6B5_0135
  F6B5:015E  1f             pop ds
  F6B5:015F  8be5           mov sp, bp
  F6B5:0161  5d             pop bp
  F6B5:0162  cb             retf 

; ---------------- photo_text   linear F6CB3
; 25 functions of the text under the picture
; called from F000:0AC0, F000:0AFE, F000:0CF0, F000:0D0B, F000:1038, F000:109C, F000:12F1, F000:1425, F000:1459, F000:1611, F000:16B4, F000:208E and 9 more
photo_text:
  F6CB:0003  55             push bp
  F6CB:0004  8bec           mov bp, sp
  F6CB:0006  1e             push ds
  F6CB:0007  b84000         mov ax, 0x40
  F6CB:000A  8ed8           mov ds, ax
  F6CB:000C  8a5e06         mov bl, byte ptr [bp + 6]
  F6CB:000F  2aff           sub bh, bh
  F6CB:0011  83fb18         cmp bx, 0x18
  F6CB:0014  7603           jbe loc_F6CB_0019
  F6CB:0016  e92e01         jmp loc_F6CB_0147
loc_F6CB_0019:
  F6CB:0019  d1e3           shl bx, 1
  F6CB:001B  2effa72000     jmp word ptr cs:[bx + 0x20]
  ; jump table, 25 entries
  F6CB:0020  .dw loc_F6CB_0052   ; 0
  F6CB:0022  .dw loc_F6CB_0059   ; 1
  F6CB:0024  .dw loc_F6CB_0078   ; 2
  F6CB:0026  .dw loc_F6CB_0082   ; 3
  F6CB:0028  .dw loc_F6CB_008C   ; 4
  F6CB:002A  .dw loc_F6CB_0096   ; 5
  F6CB:002C  .dw loc_F6CB_00A0   ; 6
  F6CB:002E  .dw loc_F6CB_00B0   ; 7
  F6CB:0030  .dw loc_F6CB_00BC   ; 8
  F6CB:0032  .dw loc_F6CB_00C8   ; 9
  F6CB:0034  .dw loc_F6CB_00DA   ; 10
  F6CB:0036  .dw loc_F6CB_0060   ; 11
  F6CB:0038  .dw loc_F6CB_00E3   ; 12
  F6CB:003A  .dw loc_F6CB_00EC   ; 13
  F6CB:003C  .dw loc_F6CB_00F5   ; 14
  F6CB:003E  .dw loc_F6CB_0107   ; 15
  F6CB:0040  .dw loc_F6CB_0110   ; 16
  F6CB:0042  .dw loc_F6CB_0119   ; 17
  F6CB:0044  .dw loc_F6CB_006A   ; 18
  F6CB:0046  .dw loc_F6CB_0071   ; 19
  F6CB:0048  .dw loc_F6CB_0122   ; 20
  F6CB:004A  .dw loc_F6CB_00D1   ; 21
  F6CB:004C  .dw loc_F6CB_012B   ; 22
  F6CB:004E  .dw loc_F6CB_0131   ; 23
  F6CB:0050  .dw loc_F6CB_013E   ; 24
loc_F6CB_0052:
  F6CB:0052  0e             push cs
  F6CB:0053  e8f400         call photo_text_draw
  F6CB:0056  e9ee00         jmp loc_F6CB_0147
loc_F6CB_0059:
  F6CB:0059  0e             push cs
  F6CB:005A  e8fd00         call photo_text_refresh
  F6CB:005D  e9e700         jmp loc_F6CB_0147
loc_F6CB_0060:
  F6CB:0060  ff7608         push word ptr [bp + 8]
  F6CB:0063  0e             push cs
  F6CB:0064  e88602         call photo_text_set_inverse
  F6CB:0067  e9db00         jmp loc_F6CB_0145
loc_F6CB_006A:
  F6CB:006A  0e             push cs
  F6CB:006B  e8f302         call photo_text_init
  F6CB:006E  e9d600         jmp loc_F6CB_0147
loc_F6CB_0071:
  F6CB:0071  0e             push cs
  F6CB:0072  e8d203         call photo_text_clear_values
  F6CB:0075  e9cf00         jmp loc_F6CB_0147
loc_F6CB_0078:
  F6CB:0078  ff7608         push word ptr [bp + 8]
  F6CB:007B  0e             push cs
  F6CB:007C  e8fd04         call set_accv
  F6CB:007F  e9c300         jmp loc_F6CB_0145
loc_F6CB_0082:
  F6CB:0082  ff7608         push word ptr [bp + 8]
  F6CB:0085  0e             push cs
  F6CB:0086  e8c905         call set_magnification
  F6CB:0089  e9b900         jmp loc_F6CB_0145
loc_F6CB_008C:
  F6CB:008C  ff7608         push word ptr [bp + 8]
  F6CB:008F  0e             push cs
  F6CB:0090  e8b80a         call set_wd
  F6CB:0093  e9af00         jmp loc_F6CB_0145
loc_F6CB_0096:
  F6CB:0096  ff7608         push word ptr [bp + 8]
  F6CB:0099  0e             push cs
  F6CB:009A  e8ad0b         call set_cl_for_spot_size
  F6CB:009D  e9a500         jmp loc_F6CB_0145
loc_F6CB_00A0:
  F6CB:00A0  ff760c         push word ptr [bp + 0xc]
  F6CB:00A3  ff760a         push word ptr [bp + 0xa]
  F6CB:00A6  0e             push cs
  F6CB:00A7  e8f008         call set_title
loc_F6CB_00AA:
  F6CB:00AA  83c404         add sp, 4
  F6CB:00AD  e99700         jmp loc_F6CB_0147
loc_F6CB_00B0:
  F6CB:00B0  ff760c         push word ptr [bp + 0xc]
  F6CB:00B3  ff760a         push word ptr [bp + 0xa]
  F6CB:00B6  0e             push cs
  F6CB:00B7  e89b07         call set_photo_number
  F6CB:00BA  ebee           jmp loc_F6CB_00AA
loc_F6CB_00BC:
  F6CB:00BC  ff760c         push word ptr [bp + 0xc]
  F6CB:00BF  ff760a         push word ptr [bp + 0xa]
  F6CB:00C2  0e             push cs
  F6CB:00C3  e86e09         call set_second_text
  F6CB:00C6  ebe2           jmp loc_F6CB_00AA
loc_F6CB_00C8:
  F6CB:00C8  ff7608         push word ptr [bp + 8]
  F6CB:00CB  0e             push cs
  F6CB:00CC  e8a30c         call set_signal
  F6CB:00CF  eb74           jmp loc_F6CB_0145
loc_F6CB_00D1:
  F6CB:00D1  ff7608         push word ptr [bp + 8]
  F6CB:00D4  0e             push cs
  F6CB:00D5  e8be0c         call set_gain_filter
  F6CB:00D8  eb6b           jmp loc_F6CB_0145
loc_F6CB_00DA:
  F6CB:00DA  ff7608         push word ptr [bp + 8]
  F6CB:00DD  0e             push cs
  F6CB:00DE  e8af0d         call set_pressure
  F6CB:00E1  eb62           jmp loc_F6CB_0145
loc_F6CB_00E3:
  F6CB:00E3  ff7608         push word ptr [bp + 8]
  F6CB:00E6  0e             push cs
  F6CB:00E7  e86904         call show_accv
  F6CB:00EA  eb59           jmp loc_F6CB_0145
loc_F6CB_00EC:
  F6CB:00EC  ff7608         push word ptr [bp + 8]
  F6CB:00EF  0e             push cs
  F6CB:00F0  e83605         call show_magnification
  F6CB:00F3  eb50           jmp loc_F6CB_0145
loc_F6CB_00F5:
  F6CB:00F5  ff7608         push word ptr [bp + 8]
  F6CB:00F8  0e             push cs
  F6CB:00F9  e80f06         call show_scale_value
  F6CB:00FC  44             inc sp
  F6CB:00FD  44             inc sp
  F6CB:00FE  ff7608         push word ptr [bp + 8]
  F6CB:0101  0e             push cs
  F6CB:0102  e8a306         call show_scale_bar
  F6CB:0105  eb3e           jmp loc_F6CB_0145
loc_F6CB_0107:
  F6CB:0107  ff7608         push word ptr [bp + 8]
  F6CB:010A  0e             push cs
  F6CB:010B  e81e07         call show_photo_number
  F6CB:010E  eb35           jmp loc_F6CB_0145
loc_F6CB_0110:
  F6CB:0110  ff7608         push word ptr [bp + 8]
  F6CB:0113  0e             push cs
  F6CB:0114  e80008         call show_last_field
  F6CB:0117  eb2c           jmp loc_F6CB_0145
loc_F6CB_0119:
  F6CB:0119  ff7608         push word ptr [bp + 8]
  F6CB:011C  0e             push cs
  F6CB:011D  e82008         call choose_last_field
  F6CB:0120  eb23           jmp loc_F6CB_0145
loc_F6CB_0122:
  F6CB:0122  ff7608         push word ptr [bp + 8]
  F6CB:0125  0e             push cs
  F6CB:0126  e8d00b         call choose_signal_or_pressure
  F6CB:0129  eb1a           jmp loc_F6CB_0145
loc_F6CB_012B:
  F6CB:012B  0e             push cs
  F6CB:012C  e85a01         call photo_text_clear_lines
  F6CB:012F  eb16           jmp loc_F6CB_0147
loc_F6CB_0131:
  F6CB:0131  ff760c         push word ptr [bp + 0xc]
  F6CB:0134  ff760a         push word ptr [bp + 0xa]
  F6CB:0137  0e             push cs
  F6CB:0138  e8990d         call photo_text_show_label
  F6CB:013B  e96cff         jmp loc_F6CB_00AA
loc_F6CB_013E:
  F6CB:013E  ff7608         push word ptr [bp + 8]
  F6CB:0141  0e             push cs
  F6CB:0142  e8a10e         call photo_text_field_mask
loc_F6CB_0145:
  F6CB:0145  44             inc sp
  F6CB:0146  44             inc sp
loc_F6CB_0147:
  F6CB:0147  1f             pop ds
  F6CB:0148  5d             pop bp
  F6CB:0149  cb             retf 

; ---------------- photo_text_draw   linear F6DFA
; function 0: draws all. Only one table of spot sizes
; called from F6CB:0053
photo_text_draw:
  F6CB:014A  55             push bp
  F6CB:014B  8bec           mov bp, sp
  F6CB:014D  1e             push ds
  F6CB:014E  b84000         mov ax, 0x40
  F6CB:0151  8ed8           mov ds, ax
  F6CB:0153  0e             push cs
  F6CB:0154  e84d03         call photo_text_draw_all
  F6CB:0157  1f             pop ds
  F6CB:0158  5d             pop bp
  F6CB:0159  cb             retf 

; ---------------- photo_text_refresh   linear F6E0A
; function 1, every 50 ms: draws the values that have changed
; called from F6CB:005A
photo_text_refresh:
  F6CB:015A  55             push bp
  F6CB:015B  8bec           mov bp, sp
  F6CB:015D  1e             push ds
  F6CB:015E  b84000         mov ax, 0x40
  F6CB:0161  8ed8           mov ds, ax
  F6CB:0163  833e080100     cmp word ptr [0x108], 0                ; accv_new
  F6CB:0168  7411           je loc_F6CB_017B
  F6CB:016A  833e060100     cmp word ptr [0x106], 0                ; accv_shown
  F6CB:016F  7404           je loc_F6CB_0175
  F6CB:0171  0e             push cs
  F6CB:0172  e87603         call draw_accv
loc_F6CB_0175:
  F6CB:0175  c70608010000   mov word ptr [0x108], 0                ; accv_new
loc_F6CB_017B:
  F6CB:017B  833e4c0300     cmp word ptr [0x34c], 0                ; mag_new
  F6CB:0180  7420           je loc_F6CB_01A2
  F6CB:0182  833e4a0300     cmp word ptr [0x34a], 0                ; mag_shown
  F6CB:0187  7404           je loc_F6CB_018D
  F6CB:0189  0e             push cs
  F6CB:018A  e83304         call draw_magnification
loc_F6CB_018D:
  F6CB:018D  833e4a0b00     cmp word ptr [0xb4a], 0                ; scale_shown
  F6CB:0192  7408           je loc_F6CB_019C
  F6CB:0194  0e             push cs
  F6CB:0195  e8fe04         call draw_scale_value
  F6CB:0198  0e             push cs
  F6CB:0199  e89805         call draw_scale_bar
loc_F6CB_019C:
  F6CB:019C  c7064c030000   mov word ptr [0x34c], 0                ; mag_new
loc_F6CB_01A2:
  F6CB:01A2  833e440c00     cmp word ptr [0xc44], 0                ; number_new
  F6CB:01A7  7411           je loc_F6CB_01BA
  F6CB:01A9  833e420c00     cmp word ptr [0xc42], 0                ; number_shown
  F6CB:01AE  7404           je loc_F6CB_01B4
  F6CB:01B0  0e             push cs
  F6CB:01B1  e81d06         call draw_photo_number
loc_F6CB_01B4:
  F6CB:01B4  c706440c0000   mov word ptr [0xc44], 0                ; number_new
loc_F6CB_01BA:
  F6CB:01BA  833e6a0c00     cmp word ptr [0xc6a], 0                ; title_new
  F6CB:01BF  741c           je loc_F6CB_01DD
  F6CB:01C1  803e640c00     cmp byte ptr [0xc64], 0                ; last_field_choice
  F6CB:01C6  750f           jne loc_F6CB_01D7
  F6CB:01C8  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:01CD  7408           je loc_F6CB_01D7
  F6CB:01CF  0e             push cs
  F6CB:01D0  e81a07         call blank_last_field
  F6CB:01D3  0e             push cs
  F6CB:01D4  e89207         call draw_title
loc_F6CB_01D7:
  F6CB:01D7  c7066a0c0000   mov word ptr [0xc6a], 0                ; title_new
loc_F6CB_01DD:
  F6CB:01DD  833e880c00     cmp word ptr [0xc88], 0                ; second_new
  F6CB:01E2  7418           je loc_F6CB_01FC
  F6CB:01E4  803e640c01     cmp byte ptr [0xc64], 1                ; last_field_choice
  F6CB:01E9  750b           jne loc_F6CB_01F6
  F6CB:01EB  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:01F0  7404           je loc_F6CB_01F6
  F6CB:01F2  0e             push cs
  F6CB:01F3  e80d08         call draw_second_text
loc_F6CB_01F6:
  F6CB:01F6  c706880c0000   mov word ptr [0xc88], 0                ; second_new
loc_F6CB_01FC:
  F6CB:01FC  833e0a0d00     cmp word ptr [0xd0a], 0                ; wd_new
  F6CB:0201  7418           je loc_F6CB_021B
  F6CB:0203  803e640c02     cmp byte ptr [0xc64], 2                ; last_field_choice
  F6CB:0208  750b           jne loc_F6CB_0215
  F6CB:020A  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:020F  7404           je loc_F6CB_0215
  F6CB:0211  0e             push cs
  F6CB:0212  e8a008         call draw_wd
loc_F6CB_0215:
  F6CB:0215  c7060a0d0000   mov word ptr [0xd0a], 0                ; wd_new
loc_F6CB_021B:
  F6CB:021B  833e160d00     cmp word ptr [0xd16], 0                ; spot_new
  F6CB:0220  7418           je loc_F6CB_023A
  F6CB:0222  803e640c02     cmp byte ptr [0xc64], 2                ; last_field_choice
  F6CB:0227  750b           jne loc_F6CB_0234
  F6CB:0229  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:022E  7404           je loc_F6CB_0234
  F6CB:0230  0e             push cs
  F6CB:0231  e85b09         call draw_spot_size
loc_F6CB_0234:
  F6CB:0234  c706160d0000   mov word ptr [0xd16], 0                ; spot_new
loc_F6CB_023A:
  F6CB:023A  833eb60e00     cmp word ptr [0xeb6], 0                ; signal_new
  F6CB:023F  741f           je loc_F6CB_0260
  F6CB:0241  803e640c02     cmp byte ptr [0xc64], 2                ; last_field_choice
  F6CB:0246  7512           jne loc_F6CB_025A
  F6CB:0248  803eb00e00     cmp byte ptr [0xeb0], 0                ; signal_or_pressure
  F6CB:024D  750b           jne loc_F6CB_025A
  F6CB:024F  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:0254  7404           je loc_F6CB_025A
  F6CB:0256  0e             push cs
  F6CB:0257  e8ce0a         call draw_signal_name
loc_F6CB_025A:
  F6CB:025A  c706b60e0000   mov word ptr [0xeb6], 0                ; signal_new
loc_F6CB_0260:
  F6CB:0260  833e720f00     cmp word ptr [0xf72], 0                ; pressure_new
  F6CB:0265  741f           je loc_F6CB_0286
  F6CB:0267  803e640c02     cmp byte ptr [0xc64], 2                ; last_field_choice
  F6CB:026C  7512           jne loc_F6CB_0280
  F6CB:026E  803eb00e01     cmp byte ptr [0xeb0], 1                ; signal_or_pressure
  F6CB:0273  750b           jne loc_F6CB_0280
  F6CB:0275  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:027A  7404           je loc_F6CB_0280
  F6CB:027C  0e             push cs
  F6CB:027D  e8480b         call draw_pressure
loc_F6CB_0280:
  F6CB:0280  c706720f0000   mov word ptr [0xf72], 0                ; pressure_new
loc_F6CB_0286:
  F6CB:0286  1f             pop ds
  F6CB:0287  5d             pop bp
  F6CB:0288  cb             retf 

; ---------------- photo_text_clear_lines   linear F6F39
; writes spaces over the four text lines, not inverse
; called from F6CB:012C
photo_text_clear_lines:
  F6CB:0289  55             push bp
  F6CB:028A  8bec           mov bp, sp
  F6CB:028C  1e             push ds
  F6CB:028D  b84000         mov ax, 0x40
  F6CB:0290  8ed8           mov ds, ax
  F6CB:0292  2bc0           sub ax, ax
  F6CB:0294  50             push ax
  F6CB:0295  9a6909d9f5     lcall set_text_attribute
  F6CB:029A  ff360201       push word ptr [0x102]                  ; text_start_rows
  F6CB:029E  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:02A2  b87a0f         mov ax, 0xf7a                          ; blank_lines_1, '                                        '
  F6CB:02A5  1e             push ds
  F6CB:02A6  50             push ax
  F6CB:02A7  9a4908d9f5     lcall put_string
  F6CB:02AC  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:02AF  40             inc ax
  F6CB:02B0  50             push ax
  F6CB:02B1  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:02B5  b8a30f         mov ax, 0xfa3                          ; blank_line_2, '                                        '
  F6CB:02B8  1e             push ds
  F6CB:02B9  50             push ax
  F6CB:02BA  9a4908d9f5     lcall put_string
  F6CB:02BF  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:02C2  40             inc ax
  F6CB:02C3  40             inc ax
  F6CB:02C4  50             push ax
  F6CB:02C5  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:02C9  b8cc0f         mov ax, 0xfcc                          ; blank_line_3, '                                        '
  F6CB:02CC  1e             push ds
  F6CB:02CD  50             push ax
  F6CB:02CE  9a4908d9f5     lcall put_string
  F6CB:02D3  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:02D6  0403           add al, 3
  F6CB:02D8  50             push ax
  F6CB:02D9  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:02DD  b8f50f         mov ax, 0xff5                          ; blank_line_4, '                                        '
  F6CB:02E0  1e             push ds
  F6CB:02E1  50             push ax
  F6CB:02E2  9a4908d9f5     lcall put_string
  F6CB:02E7  83c422         add sp, 0x22
  F6CB:02EA  1f             pop ds
  F6CB:02EB  5d             pop bp
  F6CB:02EC  cb             retf 

; ---------------- photo_text_set_inverse   linear F6F9D
; changes the text between normal and inverse, clears the lines and draws them again
; called from F6CB:0064
photo_text_set_inverse:
  F6CB:02ED  55             push bp
  F6CB:02EE  8bec           mov bp, sp
  F6CB:02F0  1e             push ds
  F6CB:02F1  b84000         mov ax, 0x40
  F6CB:02F4  8ed8           mov ds, ax
  F6CB:02F6  a1fc00         mov ax, word ptr [0xfc]                ; field_attribute
  F6CB:02F9  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:02FC  7460           je loc_F6CB_035E
  F6CB:02FE  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0301  a3fc00         mov word ptr [0xfc], ax                ; field_attribute
  F6CB:0304  50             push ax
  F6CB:0305  9a6909d9f5     lcall set_text_attribute
  F6CB:030A  ff360201       push word ptr [0x102]                  ; text_start_rows
  F6CB:030E  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0312  b81e10         mov ax, 0x101e                         ; blank_lines_2, '                                        '
  F6CB:0315  1e             push ds
  F6CB:0316  50             push ax
  F6CB:0317  9a4908d9f5     lcall put_string
  F6CB:031C  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:031F  40             inc ax
  F6CB:0320  50             push ax
  F6CB:0321  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0325  b84710         mov ax, 0x1047                         ; inverse_line_2, '                                        '
  F6CB:0328  1e             push ds
  F6CB:0329  50             push ax
  F6CB:032A  9a4908d9f5     lcall put_string
  F6CB:032F  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:0332  40             inc ax
  F6CB:0333  40             inc ax
  F6CB:0334  50             push ax
  F6CB:0335  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0339  b87010         mov ax, 0x1070                         ; inverse_line_3, '                                        '
  F6CB:033C  1e             push ds
  F6CB:033D  50             push ax
  F6CB:033E  9a4908d9f5     lcall put_string
  F6CB:0343  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:0346  0403           add al, 3
  F6CB:0348  50             push ax
  F6CB:0349  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:034D  b89910         mov ax, 0x1099                         ; inverse_line_4, '                                        '
  F6CB:0350  1e             push ds
  F6CB:0351  50             push ax
  F6CB:0352  9a4908d9f5     lcall put_string
  F6CB:0357  83c422         add sp, 0x22
  F6CB:035A  0e             push cs
  F6CB:035B  e84601         call photo_text_draw_all
loc_F6CB_035E:
  F6CB:035E  1f             pop ds
  F6CB:035F  5d             pop bp
  F6CB:0360  cb             retf 

; ---------------- photo_text_init   linear F7011
; at power-on: empty values, all fields allowed, lines cleared
; called from F6CB:006B
photo_text_init:
  F6CB:0361  55             push bp
  F6CB:0362  8bec           mov bp, sp
  F6CB:0364  1e             push ds
  F6CB:0365  b84000         mov ax, 0x40
  F6CB:0368  8ed8           mov ds, ax
  F6CB:036A  c706fe000000   mov word ptr [0xfe], 0                 ; mode_reset
  F6CB:0370  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0374  9a6909d9f5     lcall set_text_attribute
  F6CB:0379  ff360201       push word ptr [0x102]                  ; text_start_rows
  F6CB:037D  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0381  b8c210         mov ax, 0x10c2                         ; blank_lines_3, '                                        '
  F6CB:0384  1e             push ds
  F6CB:0385  50             push ax
  F6CB:0386  9a4908d9f5     lcall put_string
  F6CB:038B  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:038E  40             inc ax
  F6CB:038F  50             push ax
  F6CB:0390  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0394  b8eb10         mov ax, 0x10eb                         ; init_line_2, '                                        '
  F6CB:0397  1e             push ds
  F6CB:0398  50             push ax
  F6CB:0399  9a4908d9f5     lcall put_string
  F6CB:039E  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:03A1  40             inc ax
  F6CB:03A2  40             inc ax
  F6CB:03A3  50             push ax
  F6CB:03A4  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:03A8  b81411         mov ax, 0x1114                         ; init_line_3, '                                        '
  F6CB:03AB  1e             push ds
  F6CB:03AC  50             push ax
  F6CB:03AD  9a4908d9f5     lcall put_string
  F6CB:03B2  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:03B5  0403           add al, 3
  F6CB:03B7  50             push ax
  F6CB:03B8  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:03BC  b83d11         mov ax, 0x113d                         ; init_line_4, '                                        '
  F6CB:03BF  1e             push ds
  F6CB:03C0  50             push ax
  F6CB:03C1  9a4908d9f5     lcall put_string
  F6CB:03C6  2bc0           sub ax, ax
  F6CB:03C8  50             push ax
  F6CB:03C9  0e             push cs
  F6CB:03CA  e8d301         call clear_accv
  F6CB:03CD  2bc0           sub ax, ax
  F6CB:03CF  50             push ax
  F6CB:03D0  0e             push cs
  F6CB:03D1  e8a202         call clear_magnification
  F6CB:03D4  2bc0           sub ax, ax
  F6CB:03D6  50             push ax
  F6CB:03D7  0e             push cs
  F6CB:03D8  e8b504         call clear_photo_number
  F6CB:03DB  2bc0           sub ax, ax
  F6CB:03DD  50             push ax
  F6CB:03DE  0e             push cs
  F6CB:03DF  e8f305         call clear_title
  F6CB:03E2  2bc0           sub ax, ax
  F6CB:03E4  50             push ax
  F6CB:03E5  0e             push cs
  F6CB:03E6  e88606         call clear_second_text
  F6CB:03E9  2bc0           sub ax, ax
  F6CB:03EB  50             push ax
  F6CB:03EC  0e             push cs
  F6CB:03ED  e87f07         call clear_wd
  F6CB:03F0  2bc0           sub ax, ax
  F6CB:03F2  50             push ax
  F6CB:03F3  0e             push cs
  F6CB:03F4  e87708         call clear_spot_size
  F6CB:03F7  2bc0           sub ax, ax
  F6CB:03F9  50             push ax
  F6CB:03FA  0e             push cs
  F6CB:03FB  e8aa09         call clear_signal
  F6CB:03FE  83c432         add sp, 0x32
  F6CB:0401  2bc0           sub ax, ax
  F6CB:0403  50             push ax
  F6CB:0404  0e             push cs
  F6CB:0405  e8ac0a         call clear_pressure
  F6CB:0408  44             inc sp
  F6CB:0409  44             inc sp
  F6CB:040A  c70604010100   mov word ptr [0x104], 1                ; accv_field_on
  F6CB:0410  c70648030100   mov word ptr [0x348], 1                ; mag_field_on
  F6CB:0416  c706400c0100   mov word ptr [0xc40], 1                ; number_field_on
  F6CB:041C  c706660c0100   mov word ptr [0xc66], 1                ; title_field_on
  F6CB:0422  c706840c0100   mov word ptr [0xc84], 1                ; second_field_on
  F6CB:0428  c706060d0100   mov word ptr [0xd06], 1                ; wd_field_on
  F6CB:042E  c706120d0100   mov word ptr [0xd12], 1                ; spot_field_on
  F6CB:0434  c706b20e0100   mov word ptr [0xeb2], 1                ; signal_field_on
  F6CB:043A  c7066e0f0100   mov word ptr [0xf6e], 1                ; pressure_field_on
  F6CB:0440  0e             push cs
  F6CB:0441  e86000         call photo_text_draw_all
  F6CB:0444  1f             pop ds
  F6CB:0445  5d             pop bp
  F6CB:0446  cb             retf 

; ---------------- photo_text_clear_values   linear F70F7
; empties all values, does not draw
; called from F6CB:0072
photo_text_clear_values:
  F6CB:0447  55             push bp
  F6CB:0448  8bec           mov bp, sp
  F6CB:044A  1e             push ds
  F6CB:044B  b84000         mov ax, 0x40
  F6CB:044E  8ed8           mov ds, ax
  F6CB:0450  c706fe000100   mov word ptr [0xfe], 1                 ; mode_reset
  F6CB:0456  b80100         mov ax, 1
  F6CB:0459  50             push ax
  F6CB:045A  0e             push cs
  F6CB:045B  e84201         call clear_accv
  F6CB:045E  b80100         mov ax, 1
  F6CB:0461  50             push ax
  F6CB:0462  0e             push cs
  F6CB:0463  e81002         call clear_magnification
  F6CB:0466  b80100         mov ax, 1
  F6CB:0469  50             push ax
  F6CB:046A  0e             push cs
  F6CB:046B  e82204         call clear_photo_number
  F6CB:046E  b80100         mov ax, 1
  F6CB:0471  50             push ax
  F6CB:0472  0e             push cs
  F6CB:0473  e85f05         call clear_title
  F6CB:0476  b80100         mov ax, 1
  F6CB:0479  50             push ax
  F6CB:047A  0e             push cs
  F6CB:047B  e8f105         call clear_second_text
  F6CB:047E  b80100         mov ax, 1
  F6CB:0481  50             push ax
  F6CB:0482  0e             push cs
  F6CB:0483  e8e906         call clear_wd
  F6CB:0486  b80100         mov ax, 1
  F6CB:0489  50             push ax
  F6CB:048A  0e             push cs
  F6CB:048B  e8e007         call clear_spot_size
  F6CB:048E  b80100         mov ax, 1
  F6CB:0491  50             push ax
  F6CB:0492  0e             push cs
  F6CB:0493  e81209         call clear_signal
  F6CB:0496  b80100         mov ax, 1
  F6CB:0499  50             push ax
  F6CB:049A  0e             push cs
  F6CB:049B  e8160a         call clear_pressure
  F6CB:049E  83c412         add sp, 0x12
  F6CB:04A1  1f             pop ds
  F6CB:04A2  5d             pop bp
  F6CB:04A3  cb             retf 

; ---------------- photo_text_draw_all   linear F7154
; called from F6CB:0154, F6CB:035B, F6CB:0441, F6CB:0FE0
photo_text_draw_all:
  F6CB:04A4  55             push bp
  F6CB:04A5  8bec           mov bp, sp
  F6CB:04A7  1e             push ds
  F6CB:04A8  b84000         mov ax, 0x40
  F6CB:04AB  8ed8           mov ds, ax
  F6CB:04AD  833e060100     cmp word ptr [0x106], 0                ; accv_shown
  F6CB:04B2  7404           je loc_F6CB_04B8
  F6CB:04B4  0e             push cs
  F6CB:04B5  e83300         call draw_accv
loc_F6CB_04B8:
  F6CB:04B8  833e4a0300     cmp word ptr [0x34a], 0                ; mag_shown
  F6CB:04BD  7404           je loc_F6CB_04C3
  F6CB:04BF  0e             push cs
  F6CB:04C0  e8fd00         call draw_magnification
loc_F6CB_04C3:
  F6CB:04C3  833e4a0b00     cmp word ptr [0xb4a], 0                ; scale_shown
  F6CB:04C8  7408           je loc_F6CB_04D2
  F6CB:04CA  0e             push cs
  F6CB:04CB  e8c801         call draw_scale_value
  F6CB:04CE  0e             push cs
  F6CB:04CF  e86202         call draw_scale_bar
loc_F6CB_04D2:
  F6CB:04D2  833e420c00     cmp word ptr [0xc42], 0                ; number_shown
  F6CB:04D7  7404           je loc_F6CB_04DD
  F6CB:04D9  0e             push cs
  F6CB:04DA  e8f402         call draw_photo_number
loc_F6CB_04DD:
  F6CB:04DD  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:04E2  7404           je loc_F6CB_04E8
  F6CB:04E4  0e             push cs
  F6CB:04E5  e8d603         call draw_last_field
loc_F6CB_04E8:
  F6CB:04E8  1f             pop ds
  F6CB:04E9  5d             pop bp
  F6CB:04EA  cb             retf 

; ---------------- draw_accv   linear F719B
; accelerating voltage from the table of 57 texts
; called from F6CB:0172, F6CB:04B5, F6CB:0571
draw_accv:
  F6CB:04EB  55             push bp
  F6CB:04EC  8bec           mov bp, sp
  F6CB:04EE  1e             push ds
  F6CB:04EF  b84000         mov ax, 0x40
  F6CB:04F2  8ed8           mov ds, ax
  F6CB:04F4  833e040100     cmp word ptr [0x104], 0                ; accv_field_on
  F6CB:04F9  742b           je loc_F6CB_0526
  F6CB:04FB  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:04FF  9a6909d9f5     lcall set_text_attribute
  F6CB:0504  ff360d01       push word ptr [0x10d]                  ; accv_row
  F6CB:0508  ff360c01       push word ptr [0x10c]                  ; accv_column
  F6CB:050C  8a1e0a01       mov bl, byte ptr [0x10a]               ; accv_code
  F6CB:0510  2aff           sub bh, bh
  F6CB:0512  d1e3           shl bx, 1
  F6CB:0514  d1e3           shl bx, 1
  F6CB:0516  ffb71001       push word ptr [bx + 0x110]             ; accv_text_pointers
  F6CB:051A  ffb70e01       push word ptr [bx + 0x10e]             ; accv_labels
  F6CB:051E  9a4908d9f5     lcall put_string
  F6CB:0523  83c40a         add sp, 0xa
loc_F6CB_0526:
  F6CB:0526  1f             pop ds
  F6CB:0527  5d             pop bp
  F6CB:0528  cb             retf 

; ---------------- blank_accv   linear F71D9
; called from F6CB:0576
blank_accv:
  F6CB:0529  55             push bp
  F6CB:052A  8bec           mov bp, sp
  F6CB:052C  1e             push ds
  F6CB:052D  b84000         mov ax, 0x40
  F6CB:0530  8ed8           mov ds, ax
  F6CB:0532  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0536  9a6909d9f5     lcall set_text_attribute
  F6CB:053B  ff360d01       push word ptr [0x10d]                  ; accv_row
  F6CB:053F  ff360c01       push word ptr [0x10c]                  ; accv_column
  F6CB:0543  b86611         mov ax, 0x1166                         ; blank_accv, '     '
  F6CB:0546  1e             push ds
  F6CB:0547  50             push ax
  F6CB:0548  9a4908d9f5     lcall put_string
  F6CB:054D  83c40a         add sp, 0xa
  F6CB:0550  1f             pop ds
  F6CB:0551  5d             pop bp
  F6CB:0552  cb             retf 

; ---------------- show_accv   linear F7203
; 1 = on, 0 = off
; called from F6CB:00E7
show_accv:
  F6CB:0553  55             push bp
  F6CB:0554  8bec           mov bp, sp
  F6CB:0556  1e             push ds
  F6CB:0557  b84000         mov ax, 0x40
  F6CB:055A  8ed8           mov ds, ax
  F6CB:055C  a10601         mov ax, word ptr [0x106]               ; accv_shown
  F6CB:055F  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:0562  7415           je loc_F6CB_0579
  F6CB:0564  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0567  a30601         mov word ptr [0x106], ax               ; accv_shown
  F6CB:056A  837e0600       cmp word ptr [bp + 6], 0
  F6CB:056E  0e             push cs
  F6CB:056F  7405           je loc_F6CB_0576
  F6CB:0571  e877ff         call draw_accv
  F6CB:0574  eb03           jmp loc_F6CB_0579
loc_F6CB_0576:
  F6CB:0576  e8b0ff         call blank_accv
loc_F6CB_0579:
  F6CB:0579  1f             pop ds
  F6CB:057A  5d             pop bp
  F6CB:057B  cb             retf 

; ---------------- set_accv   linear F722C
; called from F6CB:007C
set_accv:
  F6CB:057C  55             push bp
  F6CB:057D  8bec           mov bp, sp
  F6CB:057F  1e             push ds
  F6CB:0580  b84000         mov ax, 0x40
  F6CB:0583  8ed8           mov ds, ax
  F6CB:0585  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:058A  8a4606         mov al, byte ptr [bp + 6]
  F6CB:058D  750b           jne loc_F6CB_059A
  F6CB:058F  a20a01         mov byte ptr [0x10a], al               ; accv_code
  F6CB:0592  c70608010100   mov word ptr [0x108], 1                ; accv_new
  F6CB:0598  eb03           jmp loc_F6CB_059D
loc_F6CB_059A:
  F6CB:059A  a20b01         mov byte ptr [0x10b], al               ; accv_code_high
loc_F6CB_059D:
  F6CB:059D  1f             pop ds
  F6CB:059E  5d             pop bp
  F6CB:059F  cb             retf 

; ---------------- clear_accv   linear F7250
; called from F6CB:03CA, F6CB:045B
clear_accv:
  F6CB:05A0  55             push bp
  F6CB:05A1  8bec           mov bp, sp
  F6CB:05A3  1e             push ds
  F6CB:05A4  b84000         mov ax, 0x40
  F6CB:05A7  8ed8           mov ds, ax
  F6CB:05A9  837e0600       cmp word ptr [bp + 6], 0
  F6CB:05AD  7508           jne loc_F6CB_05B7
  F6CB:05AF  a00b01         mov al, byte ptr [0x10b]               ; accv_code_high
  F6CB:05B2  a20a01         mov byte ptr [0x10a], al               ; accv_code
  F6CB:05B5  eb06           jmp loc_F6CB_05BD
loc_F6CB_05B7:
  F6CB:05B7  a00a01         mov al, byte ptr [0x10a]               ; accv_code
  F6CB:05BA  a20b01         mov byte ptr [0x10b], al               ; accv_code_high
loc_F6CB_05BD:
  F6CB:05BD  1f             pop ds
  F6CB:05BE  5d             pop bp
  F6CB:05BF  cb             retf 

; ---------------- draw_magnification   linear F7270
; called from F6CB:018A, F6CB:04C0, F6CB:0647
draw_magnification:
  F6CB:05C0  55             push bp
  F6CB:05C1  8bec           mov bp, sp
  F6CB:05C3  1e             push ds
  F6CB:05C4  b84000         mov ax, 0x40
  F6CB:05C7  8ed8           mov ds, ax
  F6CB:05C9  833e480300     cmp word ptr [0x348], 0                ; mag_field_on
  F6CB:05CE  742c           je loc_F6CB_05FC
  F6CB:05D0  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:05D4  9a6909d9f5     lcall set_text_attribute
  F6CB:05D9  ff365103       push word ptr [0x351]                  ; mag_row
  F6CB:05DD  ff365003       push word ptr [0x350]                  ; mag_column
  F6CB:05E1  a04e03         mov al, byte ptr [0x34e]               ; mag_code
  F6CB:05E4  2ae4           sub ah, ah
  F6CB:05E6  b90600         mov cx, 6
  F6CB:05E9  f7e1           mul cx
  F6CB:05EB  93             xchg bx, ax
  F6CB:05EC  ffb75403       push word ptr [bx + 0x354]             ; mag_text_pointers
  F6CB:05F0  ffb75203       push word ptr [bx + 0x352]             ; mag_table
  F6CB:05F4  9a4908d9f5     lcall put_string
  F6CB:05F9  83c40a         add sp, 0xa
loc_F6CB_05FC:
  F6CB:05FC  1f             pop ds
  F6CB:05FD  5d             pop bp
  F6CB:05FE  cb             retf 

; ---------------- blank_magnification   linear F72AF
; called from F6CB:064C
blank_magnification:
  F6CB:05FF  55             push bp
  F6CB:0600  8bec           mov bp, sp
  F6CB:0602  1e             push ds
  F6CB:0603  b84000         mov ax, 0x40
  F6CB:0606  8ed8           mov ds, ax
  F6CB:0608  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:060C  9a6909d9f5     lcall set_text_attribute
  F6CB:0611  ff365103       push word ptr [0x351]                  ; mag_row
  F6CB:0615  ff365003       push word ptr [0x350]                  ; mag_column
  F6CB:0619  b86c11         mov ax, 0x116c                         ; blank_mag, '        '
  F6CB:061C  1e             push ds
  F6CB:061D  50             push ax
  F6CB:061E  9a4908d9f5     lcall put_string
  F6CB:0623  83c40a         add sp, 0xa
  F6CB:0626  1f             pop ds
  F6CB:0627  5d             pop bp
  F6CB:0628  cb             retf 

; ---------------- show_magnification   linear F72D9
; called from F6CB:00F0
show_magnification:
  F6CB:0629  55             push bp
  F6CB:062A  8bec           mov bp, sp
  F6CB:062C  1e             push ds
  F6CB:062D  b84000         mov ax, 0x40
  F6CB:0630  8ed8           mov ds, ax
  F6CB:0632  a14a03         mov ax, word ptr [0x34a]               ; mag_shown
  F6CB:0635  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:0638  7415           je loc_F6CB_064F
  F6CB:063A  8b4606         mov ax, word ptr [bp + 6]
  F6CB:063D  a34a03         mov word ptr [0x34a], ax               ; mag_shown
  F6CB:0640  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0644  0e             push cs
  F6CB:0645  7405           je loc_F6CB_064C
  F6CB:0647  e876ff         call draw_magnification
  F6CB:064A  eb03           jmp loc_F6CB_064F
loc_F6CB_064C:
  F6CB:064C  e8b0ff         call blank_magnification
loc_F6CB_064F:
  F6CB:064F  1f             pop ds
  F6CB:0650  5d             pop bp
  F6CB:0651  cb             retf 

; ---------------- set_magnification   linear F7302
; called from F6CB:0086
set_magnification:
  F6CB:0652  55             push bp
  F6CB:0653  8bec           mov bp, sp
  F6CB:0655  1e             push ds
  F6CB:0656  b84000         mov ax, 0x40
  F6CB:0659  8ed8           mov ds, ax
  F6CB:065B  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0660  8a4606         mov al, byte ptr [bp + 6]
  F6CB:0663  750b           jne loc_F6CB_0670
  F6CB:0665  a24e03         mov byte ptr [0x34e], al               ; mag_code
  F6CB:0668  c7064c030100   mov word ptr [0x34c], 1                ; mag_new
  F6CB:066E  eb03           jmp loc_F6CB_0673
loc_F6CB_0670:
  F6CB:0670  a24f03         mov byte ptr [0x34f], al               ; mag_code_high
loc_F6CB_0673:
  F6CB:0673  1f             pop ds
  F6CB:0674  5d             pop bp
  F6CB:0675  cb             retf 

; ---------------- clear_magnification   linear F7326
; called from F6CB:03D1, F6CB:0463
clear_magnification:
  F6CB:0676  55             push bp
  F6CB:0677  8bec           mov bp, sp
  F6CB:0679  1e             push ds
  F6CB:067A  b84000         mov ax, 0x40
  F6CB:067D  8ed8           mov ds, ax
  F6CB:067F  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0683  7508           jne loc_F6CB_068D
  F6CB:0685  a04f03         mov al, byte ptr [0x34f]               ; mag_code_high
  F6CB:0688  a24e03         mov byte ptr [0x34e], al               ; mag_code
  F6CB:068B  eb06           jmp loc_F6CB_0693
loc_F6CB_068D:
  F6CB:068D  a04e03         mov al, byte ptr [0x34e]               ; mag_code
  F6CB:0690  a24f03         mov byte ptr [0x34f], al               ; mag_code_high
loc_F6CB_0693:
  F6CB:0693  1f             pop ds
  F6CB:0694  5d             pop bp
  F6CB:0695  cb             retf 

; ---------------- draw_scale_value   linear F7346
; for example 10um
; called from F6CB:0195, F6CB:04CB, F6CB:0729
draw_scale_value:
  F6CB:0696  55             push bp
  F6CB:0697  8bec           mov bp, sp
  F6CB:0699  1e             push ds
  F6CB:069A  b84000         mov ax, 0x40
  F6CB:069D  8ed8           mov ds, ax
  F6CB:069F  833e480300     cmp word ptr [0x348], 0                ; mag_field_on
  F6CB:06A4  7438           je loc_F6CB_06DE
  F6CB:06A6  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:06AA  9a6909d9f5     lcall set_text_attribute
  F6CB:06AF  ff36500b       push word ptr [0xb50]                  ; scale_text_row
  F6CB:06B3  ff364f0b       push word ptr [0xb4f]                  ; scale_text_column
  F6CB:06B7  a04e03         mov al, byte ptr [0x34e]               ; mag_code
  F6CB:06BA  2ae4           sub ah, ah
  F6CB:06BC  b90600         mov cx, 6
  F6CB:06BF  f7e1           mul cx
  F6CB:06C1  93             xchg bx, ax
  F6CB:06C2  8a875603       mov al, byte ptr [bx + 0x356]          ; mag_scale_number
  F6CB:06C6  2ae4           sub ah, ah
  F6CB:06C8  b90500         mov cx, 5
  F6CB:06CB  f7e1           mul cx
  F6CB:06CD  05520b         add ax, 0xb52
  F6CB:06D0  1e             push ds
  F6CB:06D1  50             push ax
  F6CB:06D2  b80500         mov ax, 5
  F6CB:06D5  50             push ax
  F6CB:06D6  9adc08d9f5     lcall put_chars
  F6CB:06DB  83c40c         add sp, 0xc
loc_F6CB_06DE:
  F6CB:06DE  1f             pop ds
  F6CB:06DF  5d             pop bp
  F6CB:06E0  cb             retf 

; ---------------- blank_scale_value   linear F7391
; called from F6CB:072E
blank_scale_value:
  F6CB:06E1  55             push bp
  F6CB:06E2  8bec           mov bp, sp
  F6CB:06E4  1e             push ds
  F6CB:06E5  b84000         mov ax, 0x40
  F6CB:06E8  8ed8           mov ds, ax
  F6CB:06EA  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:06EE  9a6909d9f5     lcall set_text_attribute
  F6CB:06F3  ff36500b       push word ptr [0xb50]                  ; scale_text_row
  F6CB:06F7  ff364f0b       push word ptr [0xb4f]                  ; scale_text_column
  F6CB:06FB  b87511         mov ax, 0x1175                         ; blank_scale, '     '
  F6CB:06FE  1e             push ds
  F6CB:06FF  50             push ax
  F6CB:0700  9a4908d9f5     lcall put_string
  F6CB:0705  83c40a         add sp, 0xa
  F6CB:0708  1f             pop ds
  F6CB:0709  5d             pop bp
  F6CB:070A  cb             retf 

; ---------------- show_scale_value   linear F73BB
; called from F6CB:00F9
show_scale_value:
  F6CB:070B  55             push bp
  F6CB:070C  8bec           mov bp, sp
  F6CB:070E  1e             push ds
  F6CB:070F  b84000         mov ax, 0x40
  F6CB:0712  8ed8           mov ds, ax
  F6CB:0714  a14a0b         mov ax, word ptr [0xb4a]               ; scale_shown
  F6CB:0717  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:071A  7415           je loc_F6CB_0731
  F6CB:071C  8b4606         mov ax, word ptr [bp + 6]
  F6CB:071F  a34a0b         mov word ptr [0xb4a], ax               ; scale_shown
  F6CB:0722  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0726  0e             push cs
  F6CB:0727  7405           je loc_F6CB_072E
  F6CB:0729  e86aff         call draw_scale_value
  F6CB:072C  eb03           jmp loc_F6CB_0731
loc_F6CB_072E:
  F6CB:072E  e8b0ff         call blank_scale_value
loc_F6CB_0731:
  F6CB:0731  1f             pop ds
  F6CB:0732  5d             pop bp
  F6CB:0733  cb             retf 

; ---------------- draw_scale_bar   linear F73E4
; one of 20 bar graphics of 8 characters
; called from F6CB:0199, F6CB:04CF, F6CB:07C6
draw_scale_bar:
  F6CB:0734  55             push bp
  F6CB:0735  8bec           mov bp, sp
  F6CB:0737  1e             push ds
  F6CB:0738  b84000         mov ax, 0x40
  F6CB:073B  8ed8           mov ds, ax
  F6CB:073D  833e480300     cmp word ptr [0x348], 0                ; mag_field_on
  F6CB:0742  7437           je loc_F6CB_077B
  F6CB:0744  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0748  9a6909d9f5     lcall set_text_attribute
  F6CB:074D  ff369e0b       push word ptr [0xb9e]                  ; scale_bar_row
  F6CB:0751  ff369d0b       push word ptr [0xb9d]                  ; scale_bar_column
  F6CB:0755  a04e03         mov al, byte ptr [0x34e]               ; mag_code
  F6CB:0758  2ae4           sub ah, ah
  F6CB:075A  b90600         mov cx, 6
  F6CB:075D  f7e1           mul cx
  F6CB:075F  93             xchg bx, ax
  F6CB:0760  8a875703       mov al, byte ptr [bx + 0x357]          ; mag_bar_number
  F6CB:0764  2ae4           sub ah, ah
  F6CB:0766  b103           mov cl, 3
  F6CB:0768  d3e0           shl ax, cl
  F6CB:076A  05a00b         add ax, 0xba0
  F6CB:076D  1e             push ds
  F6CB:076E  50             push ax
  F6CB:076F  b80800         mov ax, 8
  F6CB:0772  50             push ax
  F6CB:0773  9adc08d9f5     lcall put_chars
  F6CB:0778  83c40c         add sp, 0xc
loc_F6CB_077B:
  F6CB:077B  1f             pop ds
  F6CB:077C  5d             pop bp
  F6CB:077D  cb             retf 

; ---------------- blank_scale_bar   linear F742E
; called from F6CB:07CB
blank_scale_bar:
  F6CB:077E  55             push bp
  F6CB:077F  8bec           mov bp, sp
  F6CB:0781  1e             push ds
  F6CB:0782  b84000         mov ax, 0x40
  F6CB:0785  8ed8           mov ds, ax
  F6CB:0787  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:078B  9a6909d9f5     lcall set_text_attribute
  F6CB:0790  ff369e0b       push word ptr [0xb9e]                  ; scale_bar_row
  F6CB:0794  ff369d0b       push word ptr [0xb9d]                  ; scale_bar_column
  F6CB:0798  b87b11         mov ax, 0x117b                         ; blank_bar, '        '
  F6CB:079B  1e             push ds
  F6CB:079C  50             push ax
  F6CB:079D  9a4908d9f5     lcall put_string
  F6CB:07A2  83c40a         add sp, 0xa
  F6CB:07A5  1f             pop ds
  F6CB:07A6  5d             pop bp
  F6CB:07A7  cb             retf 

; ---------------- show_scale_bar   linear F7458
; called from F6CB:0102
show_scale_bar:
  F6CB:07A8  55             push bp
  F6CB:07A9  8bec           mov bp, sp
  F6CB:07AB  1e             push ds
  F6CB:07AC  b84000         mov ax, 0x40
  F6CB:07AF  8ed8           mov ds, ax
  F6CB:07B1  a1980b         mov ax, word ptr [0xb98]               ; scale_bar_shown
  F6CB:07B4  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:07B7  7415           je loc_F6CB_07CE
  F6CB:07B9  8b4606         mov ax, word ptr [bp + 6]
  F6CB:07BC  a3980b         mov word ptr [0xb98], ax               ; scale_bar_shown
  F6CB:07BF  837e0600       cmp word ptr [bp + 6], 0
  F6CB:07C3  0e             push cs
  F6CB:07C4  7405           je loc_F6CB_07CB
  F6CB:07C6  e86bff         call draw_scale_bar
  F6CB:07C9  eb03           jmp loc_F6CB_07CE
loc_F6CB_07CB:
  F6CB:07CB  e8b0ff         call blank_scale_bar
loc_F6CB_07CE:
  F6CB:07CE  1f             pop ds
  F6CB:07CF  5d             pop bp
  F6CB:07D0  cb             retf 

; ---------------- draw_photo_number   linear F7481
; called from F6CB:01B1, F6CB:04DA, F6CB:084A
draw_photo_number:
  F6CB:07D1  55             push bp
  F6CB:07D2  8bec           mov bp, sp
  F6CB:07D4  1e             push ds
  F6CB:07D5  b84000         mov ax, 0x40
  F6CB:07D8  8ed8           mov ds, ax
  F6CB:07DA  833e400c00     cmp word ptr [0xc40], 0                ; number_field_on
  F6CB:07DF  741e           je loc_F6CB_07FF
  F6CB:07E1  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:07E5  9a6909d9f5     lcall set_text_attribute
  F6CB:07EA  ff36510c       push word ptr [0xc51]                  ; number_row
  F6CB:07EE  ff36500c       push word ptr [0xc50]                  ; number_column
  F6CB:07F2  b8460c         mov ax, 0xc46                          ; number_text, '0000'
  F6CB:07F5  1e             push ds
  F6CB:07F6  50             push ax
  F6CB:07F7  9a4908d9f5     lcall put_string
  F6CB:07FC  83c40a         add sp, 0xa
loc_F6CB_07FF:
  F6CB:07FF  1f             pop ds
  F6CB:0800  5d             pop bp
  F6CB:0801  cb             retf 

; ---------------- blank_photo_number   linear F74B2
; called from F6CB:084F
blank_photo_number:
  F6CB:0802  55             push bp
  F6CB:0803  8bec           mov bp, sp
  F6CB:0805  1e             push ds
  F6CB:0806  b84000         mov ax, 0x40
  F6CB:0809  8ed8           mov ds, ax
  F6CB:080B  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:080F  9a6909d9f5     lcall set_text_attribute
  F6CB:0814  ff36510c       push word ptr [0xc51]                  ; number_row
  F6CB:0818  ff36500c       push word ptr [0xc50]                  ; number_column
  F6CB:081C  b88411         mov ax, 0x1184                         ; blank_number, '    '
  F6CB:081F  1e             push ds
  F6CB:0820  50             push ax
  F6CB:0821  9a4908d9f5     lcall put_string
  F6CB:0826  83c40a         add sp, 0xa
  F6CB:0829  1f             pop ds
  F6CB:082A  5d             pop bp
  F6CB:082B  cb             retf 

; ---------------- show_photo_number   linear F74DC
; called from F6CB:010B
show_photo_number:
  F6CB:082C  55             push bp
  F6CB:082D  8bec           mov bp, sp
  F6CB:082F  1e             push ds
  F6CB:0830  b84000         mov ax, 0x40
  F6CB:0833  8ed8           mov ds, ax
  F6CB:0835  a1420c         mov ax, word ptr [0xc42]               ; number_shown
  F6CB:0838  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:083B  7415           je loc_F6CB_0852
  F6CB:083D  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0840  a3420c         mov word ptr [0xc42], ax               ; number_shown
  F6CB:0843  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0847  0e             push cs
  F6CB:0848  7405           je loc_F6CB_084F
  F6CB:084A  e884ff         call draw_photo_number
  F6CB:084D  eb03           jmp loc_F6CB_0852
loc_F6CB_084F:
  F6CB:084F  e8b0ff         call blank_photo_number
loc_F6CB_0852:
  F6CB:0852  1f             pop ds
  F6CB:0853  5d             pop bp
  F6CB:0854  cb             retf 

; ---------------- set_photo_number   linear F7505
; called from F6CB:00B7
set_photo_number:
  F6CB:0855  55             push bp
  F6CB:0856  8bec           mov bp, sp
  F6CB:0858  1e             push ds
  F6CB:0859  b84000         mov ax, 0x40
  F6CB:085C  8ed8           mov ds, ax
  F6CB:085E  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0863  ff7608         push word ptr [bp + 8]
  F6CB:0866  ff7606         push word ptr [bp + 6]
  F6CB:0869  7515           jne loc_F6CB_0880
  F6CB:086B  b8460c         mov ax, 0xc46                          ; number_text, '0000'
  F6CB:086E  1e             push ds
  F6CB:086F  50             push ax
  F6CB:0870  9a4800baf8     lcall strcpy
  F6CB:0875  83c408         add sp, 8
  F6CB:0878  c706440c0100   mov word ptr [0xc44], 1                ; number_new
  F6CB:087E  eb0d           jmp loc_F6CB_088D
loc_F6CB_0880:
  F6CB:0880  b84b0c         mov ax, 0xc4b                          ; number_blank, '0000'
  F6CB:0883  1e             push ds
  F6CB:0884  50             push ax
  F6CB:0885  9a4800baf8     lcall strcpy
  F6CB:088A  83c408         add sp, 8
loc_F6CB_088D:
  F6CB:088D  1f             pop ds
  F6CB:088E  5d             pop bp
  F6CB:088F  cb             retf 

; ---------------- clear_photo_number   linear F7540
; called from F6CB:03D8, F6CB:046B
clear_photo_number:
  F6CB:0890  55             push bp
  F6CB:0891  8bec           mov bp, sp
  F6CB:0893  1e             push ds
  F6CB:0894  b84000         mov ax, 0x40
  F6CB:0897  8ed8           mov ds, ax
  F6CB:0899  837e0600       cmp word ptr [bp + 6], 0
  F6CB:089D  750a           jne loc_F6CB_08A9
  F6CB:089F  b84b0c         mov ax, 0xc4b                          ; number_blank, '0000'
  F6CB:08A2  1e             push ds
  F6CB:08A3  50             push ax
  F6CB:08A4  b8460c         mov ax, 0xc46
  F6CB:08A7  eb08           jmp loc_F6CB_08B1
loc_F6CB_08A9:
  F6CB:08A9  b8460c         mov ax, 0xc46                          ; number_text, '0000'
  F6CB:08AC  1e             push ds
  F6CB:08AD  50             push ax
  F6CB:08AE  b84b0c         mov ax, 0xc4b                          ; number_blank, '0000'
loc_F6CB_08B1:
  F6CB:08B1  1e             push ds
  F6CB:08B2  50             push ax
  F6CB:08B3  9a4800baf8     lcall strcpy
  F6CB:08B8  83c408         add sp, 8
  F6CB:08BB  1f             pop ds
  F6CB:08BC  5d             pop bp
  F6CB:08BD  cb             retf 

; ---------------- draw_last_field   linear F756E
; the field at the right: second text, signal or automatic data
; called from F6CB:04E5, F6CB:0935, F6CB:0963
draw_last_field:
  F6CB:08BE  55             push bp
  F6CB:08BF  8bec           mov bp, sp
  F6CB:08C1  1e             push ds
  F6CB:08C2  b84000         mov ax, 0x40
  F6CB:08C5  8ed8           mov ds, ax
  F6CB:08C7  a0640c         mov al, byte ptr [0xc64]               ; last_field_choice
  F6CB:08CA  2ae4           sub ah, ah
  F6CB:08CC  0ac0           or al, al
  F6CB:08CE  740a           je loc_F6CB_08DA
  F6CB:08D0  3c01           cmp al, 1
  F6CB:08D2  740c           je loc_F6CB_08E0
  F6CB:08D4  3c02           cmp al, 2
  F6CB:08D6  740e           je loc_F6CB_08E6
  F6CB:08D8  eb10           jmp loc_F6CB_08EA
loc_F6CB_08DA:
  F6CB:08DA  0e             push cs
  F6CB:08DB  e88b00         call draw_title
  F6CB:08DE  eb0a           jmp loc_F6CB_08EA
loc_F6CB_08E0:
  F6CB:08E0  0e             push cs
  F6CB:08E1  e81f01         call draw_second_text
  F6CB:08E4  eb04           jmp loc_F6CB_08EA
loc_F6CB_08E6:
  F6CB:08E6  0e             push cs
  F6CB:08E7  e8b301         call draw_auto_data
loc_F6CB_08EA:
  F6CB:08EA  1f             pop ds
  F6CB:08EB  5d             pop bp
  F6CB:08EC  cb             retf 

; ---------------- blank_last_field   linear F759D
; called from F6CB:01D0, F6CB:093A, F6CB:0958
blank_last_field:
  F6CB:08ED  55             push bp
  F6CB:08EE  8bec           mov bp, sp
  F6CB:08F0  1e             push ds
  F6CB:08F1  b84000         mov ax, 0x40
  F6CB:08F4  8ed8           mov ds, ax
  F6CB:08F6  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:08FA  9a6909d9f5     lcall set_text_attribute
  F6CB:08FF  ff36630c       push word ptr [0xc63]                  ; last_field_row
  F6CB:0903  ff36620c       push word ptr [0xc62]                  ; last_field_column
  F6CB:0907  b8560c         mov ax, 0xc56                          ; last_field_blank, '           '
  F6CB:090A  1e             push ds
  F6CB:090B  50             push ax
  F6CB:090C  9a4908d9f5     lcall put_string
  F6CB:0911  83c40a         add sp, 0xa
  F6CB:0914  1f             pop ds
  F6CB:0915  5d             pop bp
  F6CB:0916  cb             retf 

; ---------------- show_last_field   linear F75C7
; called from F6CB:0114
show_last_field:
  F6CB:0917  55             push bp
  F6CB:0918  8bec           mov bp, sp
  F6CB:091A  1e             push ds
  F6CB:091B  b84000         mov ax, 0x40
  F6CB:091E  8ed8           mov ds, ax
  F6CB:0920  a1520c         mov ax, word ptr [0xc52]               ; last_field_shown
  F6CB:0923  3b4606         cmp ax, word ptr [bp + 6]
  F6CB:0926  7415           je loc_F6CB_093D
  F6CB:0928  8b4606         mov ax, word ptr [bp + 6]
  F6CB:092B  a3520c         mov word ptr [0xc52], ax               ; last_field_shown
  F6CB:092E  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0932  0e             push cs
  F6CB:0933  7405           je loc_F6CB_093A
  F6CB:0935  e886ff         call draw_last_field
  F6CB:0938  eb03           jmp loc_F6CB_093D
loc_F6CB_093A:
  F6CB:093A  e8b0ff         call blank_last_field
loc_F6CB_093D:
  F6CB:093D  1f             pop ds
  F6CB:093E  5d             pop bp
  F6CB:093F  cb             retf 

; ---------------- choose_last_field   linear F75F0
; 0 title, 1 second text, 2 automatic data
; called from F6CB:011D
choose_last_field:
  F6CB:0940  55             push bp
  F6CB:0941  8bec           mov bp, sp
  F6CB:0943  1e             push ds
  F6CB:0944  b84000         mov ax, 0x40
  F6CB:0947  8ed8           mov ds, ax
  F6CB:0949  a0640c         mov al, byte ptr [0xc64]               ; last_field_choice
  F6CB:094C  3a4606         cmp al, byte ptr [bp + 6]
  F6CB:094F  7415           je loc_F6CB_0966
  F6CB:0951  8a4606         mov al, byte ptr [bp + 6]
  F6CB:0954  a2640c         mov byte ptr [0xc64], al               ; last_field_choice
  F6CB:0957  0e             push cs
  F6CB:0958  e892ff         call blank_last_field
  F6CB:095B  833e520c00     cmp word ptr [0xc52], 0                ; last_field_shown
  F6CB:0960  7404           je loc_F6CB_0966
  F6CB:0962  0e             push cs
  F6CB:0963  e858ff         call draw_last_field
loc_F6CB_0966:
  F6CB:0966  1f             pop ds
  F6CB:0967  5d             pop bp
  F6CB:0968  cb             retf 

; ---------------- draw_title   linear F7619
; called from F6CB:01D4, F6CB:08DB
draw_title:
  F6CB:0969  55             push bp
  F6CB:096A  8bec           mov bp, sp
  F6CB:096C  1e             push ds
  F6CB:096D  b84000         mov ax, 0x40
  F6CB:0970  8ed8           mov ds, ax
  F6CB:0972  833e660c00     cmp word ptr [0xc66], 0                ; title_field_on
  F6CB:0977  741e           je loc_F6CB_0997
  F6CB:0979  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:097D  9a6909d9f5     lcall set_text_attribute
  F6CB:0982  ff36830c       push word ptr [0xc83]                  ; title_row
  F6CB:0986  ff36820c       push word ptr [0xc82]                  ; title_column
  F6CB:098A  b86c0c         mov ax, 0xc6c                          ; title_text, '          '
  F6CB:098D  1e             push ds
  F6CB:098E  50             push ax
  F6CB:098F  9a4908d9f5     lcall put_string
  F6CB:0994  83c40a         add sp, 0xa
loc_F6CB_0997:
  F6CB:0997  1f             pop ds
  F6CB:0998  5d             pop bp
  F6CB:0999  cb             retf 

; ---------------- set_title   linear F764A
; called from F6CB:00A7
set_title:
  F6CB:099A  55             push bp
  F6CB:099B  8bec           mov bp, sp
  F6CB:099D  1e             push ds
  F6CB:099E  b84000         mov ax, 0x40
  F6CB:09A1  8ed8           mov ds, ax
  F6CB:09A3  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:09A8  ff7608         push word ptr [bp + 8]
  F6CB:09AB  ff7606         push word ptr [bp + 6]
  F6CB:09AE  7515           jne loc_F6CB_09C5
  F6CB:09B0  b86c0c         mov ax, 0xc6c                          ; title_text, '          '
  F6CB:09B3  1e             push ds
  F6CB:09B4  50             push ax
  F6CB:09B5  9a4800baf8     lcall strcpy
  F6CB:09BA  83c408         add sp, 8
  F6CB:09BD  c7066a0c0100   mov word ptr [0xc6a], 1                ; title_new
  F6CB:09C3  eb0d           jmp loc_F6CB_09D2
loc_F6CB_09C5:
  F6CB:09C5  b8770c         mov ax, 0xc77                          ; title_blank, '          '
  F6CB:09C8  1e             push ds
  F6CB:09C9  50             push ax
  F6CB:09CA  9a4800baf8     lcall strcpy
  F6CB:09CF  83c408         add sp, 8
loc_F6CB_09D2:
  F6CB:09D2  1f             pop ds
  F6CB:09D3  5d             pop bp
  F6CB:09D4  cb             retf 

; ---------------- clear_title   linear F7685
; called from F6CB:03DF, F6CB:0473
clear_title:
  F6CB:09D5  55             push bp
  F6CB:09D6  8bec           mov bp, sp
  F6CB:09D8  1e             push ds
  F6CB:09D9  b84000         mov ax, 0x40
  F6CB:09DC  8ed8           mov ds, ax
  F6CB:09DE  837e0600       cmp word ptr [bp + 6], 0
  F6CB:09E2  750a           jne loc_F6CB_09EE
  F6CB:09E4  b8770c         mov ax, 0xc77                          ; title_blank, '          '
  F6CB:09E7  1e             push ds
  F6CB:09E8  50             push ax
  F6CB:09E9  b86c0c         mov ax, 0xc6c
  F6CB:09EC  eb08           jmp loc_F6CB_09F6
loc_F6CB_09EE:
  F6CB:09EE  b86c0c         mov ax, 0xc6c                          ; title_text, '          '
  F6CB:09F1  1e             push ds
  F6CB:09F2  50             push ax
  F6CB:09F3  b8770c         mov ax, 0xc77                          ; title_blank, '          '
loc_F6CB_09F6:
  F6CB:09F6  1e             push ds
  F6CB:09F7  50             push ax
  F6CB:09F8  9a4800baf8     lcall strcpy
  F6CB:09FD  83c408         add sp, 8
  F6CB:0A00  1f             pop ds
  F6CB:0A01  5d             pop bp
  F6CB:0A02  cb             retf 

; ---------------- draw_second_text   linear F76B3
; called from F6CB:01F3, F6CB:08E1
draw_second_text:
  F6CB:0A03  55             push bp
  F6CB:0A04  8bec           mov bp, sp
  F6CB:0A06  1e             push ds
  F6CB:0A07  b84000         mov ax, 0x40
  F6CB:0A0A  8ed8           mov ds, ax
  F6CB:0A0C  833e840c00     cmp word ptr [0xc84], 0                ; second_field_on
  F6CB:0A11  741e           je loc_F6CB_0A31
  F6CB:0A13  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0A17  9a6909d9f5     lcall set_text_attribute
  F6CB:0A1C  ff369f0c       push word ptr [0xc9f]                  ; second_row
  F6CB:0A20  ff369e0c       push word ptr [0xc9e]                  ; second_column
  F6CB:0A24  b88a0c         mov ax, 0xc8a                          ; second_text, '         '
  F6CB:0A27  1e             push ds
  F6CB:0A28  50             push ax
  F6CB:0A29  9a4908d9f5     lcall put_string
  F6CB:0A2E  83c40a         add sp, 0xa
loc_F6CB_0A31:
  F6CB:0A31  1f             pop ds
  F6CB:0A32  5d             pop bp
  F6CB:0A33  cb             retf 

; ---------------- set_second_text   linear F76E4
; called from F6CB:00C3
set_second_text:
  F6CB:0A34  55             push bp
  F6CB:0A35  8bec           mov bp, sp
  F6CB:0A37  1e             push ds
  F6CB:0A38  b84000         mov ax, 0x40
  F6CB:0A3B  8ed8           mov ds, ax
  F6CB:0A3D  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0A42  ff7608         push word ptr [bp + 8]
  F6CB:0A45  ff7606         push word ptr [bp + 6]
  F6CB:0A48  7515           jne loc_F6CB_0A5F
  F6CB:0A4A  b88a0c         mov ax, 0xc8a                          ; second_text, '         '
  F6CB:0A4D  1e             push ds
  F6CB:0A4E  50             push ax
  F6CB:0A4F  9a4800baf8     lcall strcpy
  F6CB:0A54  83c408         add sp, 8
  F6CB:0A57  c706880c0100   mov word ptr [0xc88], 1                ; second_new
  F6CB:0A5D  eb0d           jmp loc_F6CB_0A6C
loc_F6CB_0A5F:
  F6CB:0A5F  b8940c         mov ax, 0xc94                          ; second_blank, '         '
  F6CB:0A62  1e             push ds
  F6CB:0A63  50             push ax
  F6CB:0A64  9a4800baf8     lcall strcpy
  F6CB:0A69  83c408         add sp, 8
loc_F6CB_0A6C:
  F6CB:0A6C  1f             pop ds
  F6CB:0A6D  5d             pop bp
  F6CB:0A6E  cb             retf 

; ---------------- clear_second_text   linear F771F
; called from F6CB:03E6, F6CB:047B
clear_second_text:
  F6CB:0A6F  55             push bp
  F6CB:0A70  8bec           mov bp, sp
  F6CB:0A72  1e             push ds
  F6CB:0A73  b84000         mov ax, 0x40
  F6CB:0A76  8ed8           mov ds, ax
  F6CB:0A78  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0A7C  750a           jne loc_F6CB_0A88
  F6CB:0A7E  b8940c         mov ax, 0xc94                          ; second_blank, '         '
  F6CB:0A81  1e             push ds
  F6CB:0A82  50             push ax
  F6CB:0A83  b88a0c         mov ax, 0xc8a
  F6CB:0A86  eb08           jmp loc_F6CB_0A90
loc_F6CB_0A88:
  F6CB:0A88  b88a0c         mov ax, 0xc8a                          ; second_text, '         '
  F6CB:0A8B  1e             push ds
  F6CB:0A8C  50             push ax
  F6CB:0A8D  b8940c         mov ax, 0xc94                          ; second_blank, '         '
loc_F6CB_0A90:
  F6CB:0A90  1e             push ds
  F6CB:0A91  50             push ax
  F6CB:0A92  9a4800baf8     lcall strcpy
  F6CB:0A97  83c408         add sp, 8
  F6CB:0A9A  1f             pop ds
  F6CB:0A9B  5d             pop bp
  F6CB:0A9C  cb             retf 

; ---------------- draw_auto_data   linear F774D
; working distance, spot size, signal or pressure
; called from F6CB:08E7
draw_auto_data:
  F6CB:0A9D  55             push bp
  F6CB:0A9E  8bec           mov bp, sp
  F6CB:0AA0  1e             push ds
  F6CB:0AA1  b84000         mov ax, 0x40
  F6CB:0AA4  8ed8           mov ds, ax
  F6CB:0AA6  0e             push cs
  F6CB:0AA7  e80b00         call draw_wd
  F6CB:0AAA  0e             push cs
  F6CB:0AAB  e8e100         call draw_spot_size
  F6CB:0AAE  0e             push cs
  F6CB:0AAF  e8dc01         call draw_signal_or_pressure
  F6CB:0AB2  1f             pop ds
  F6CB:0AB3  5d             pop bp
  F6CB:0AB4  cb             retf 

; ---------------- draw_wd   linear F7765
; working distance, rounded to mm
; called from F6CB:0212, F6CB:0AA7
draw_wd:
  F6CB:0AB5  55             push bp
  F6CB:0AB6  8bec           mov bp, sp
  F6CB:0AB8  83ec1c         sub sp, 0x1c
  F6CB:0ABB  1e             push ds
  F6CB:0ABC  b84000         mov ax, 0x40
  F6CB:0ABF  8ed8           mov ds, ax
  F6CB:0AC1  833e060d00     cmp word ptr [0xd06], 0                ; wd_field_on
  F6CB:0AC6  747e           je loc_F6CB_0B46
  F6CB:0AC8  a10c0d         mov ax, word ptr [0xd0c]               ; wd_value
  F6CB:0ACB  050500         add ax, 5
  F6CB:0ACE  2bd2           sub dx, dx
  F6CB:0AD0  b90a00         mov cx, 0xa
  F6CB:0AD3  f7f1           div cx
  F6CB:0AD5  8946e4         mov word ptr [bp - 0x1c], ax
  F6CB:0AD8  b88911         mov ax, 0x1189                         ; start_wd
  F6CB:0ADB  1e             push ds
  F6CB:0ADC  50             push ax
  F6CB:0ADD  8d46e8         lea ax, [bp - 0x18]
  F6CB:0AE0  16             push ss
  F6CB:0AE1  50             push ax
  F6CB:0AE2  9a4800baf8     lcall strcpy
  F6CB:0AE7  b80a00         mov ax, 0xa
  F6CB:0AEA  50             push ax
  F6CB:0AEB  8d46ec         lea ax, [bp - 0x14]
  F6CB:0AEE  16             push ss
  F6CB:0AEF  50             push ax
  F6CB:0AF0  ff76e4         push word ptr [bp - 0x1c]
  F6CB:0AF3  9a0d00baf8     lcall itoa
  F6CB:0AF8  8d46ec         lea ax, [bp - 0x14]
  F6CB:0AFB  16             push ss
  F6CB:0AFC  50             push ax
  F6CB:0AFD  9ae802baf8     lcall strlen
  F6CB:0B02  83c414         add sp, 0x14
  F6CB:0B05  8946e6         mov word ptr [bp - 0x1a], ax
  F6CB:0B08  837ee602       cmp word ptr [bp - 0x1a], 2
  F6CB:0B0C  7514           jne loc_F6CB_0B22
  F6CB:0B0E  8d46ec         lea ax, [bp - 0x14]
  F6CB:0B11  16             push ss
  F6CB:0B12  50             push ax
  F6CB:0B13  8d46e8         lea ax, [bp - 0x18]
  F6CB:0B16  16             push ss
  F6CB:0B17  50             push ax
  F6CB:0B18  9a4800baf8     lcall strcpy
  F6CB:0B1D  83c408         add sp, 8
  F6CB:0B20  eb06           jmp loc_F6CB_0B28
loc_F6CB_0B22:
  F6CB:0B22  8a46ec         mov al, byte ptr [bp - 0x14]
  F6CB:0B25  8846e9         mov byte ptr [bp - 0x17], al
loc_F6CB_0B28:
  F6CB:0B28  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0B2C  9a6909d9f5     lcall set_text_attribute
  F6CB:0B31  ff36110d       push word ptr [0xd11]                  ; wd_row
  F6CB:0B35  ff36100d       push word ptr [0xd10]                  ; wd_column
  F6CB:0B39  8d46e8         lea ax, [bp - 0x18]
  F6CB:0B3C  16             push ss
  F6CB:0B3D  50             push ax
  F6CB:0B3E  9a4908d9f5     lcall put_string
  F6CB:0B43  83c40a         add sp, 0xa
loc_F6CB_0B46:
  F6CB:0B46  1f             pop ds
  F6CB:0B47  8be5           mov sp, bp
  F6CB:0B49  5d             pop bp
  F6CB:0B4A  cb             retf 

; ---------------- set_wd   linear F77FB
; called from F6CB:0090
set_wd:
  F6CB:0B4B  55             push bp
  F6CB:0B4C  8bec           mov bp, sp
  F6CB:0B4E  1e             push ds
  F6CB:0B4F  b84000         mov ax, 0x40
  F6CB:0B52  8ed8           mov ds, ax
  F6CB:0B54  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0B59  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0B5C  750b           jne loc_F6CB_0B69
  F6CB:0B5E  a30c0d         mov word ptr [0xd0c], ax               ; wd_value
  F6CB:0B61  c7060a0d0100   mov word ptr [0xd0a], 1                ; wd_new
  F6CB:0B67  eb03           jmp loc_F6CB_0B6C
loc_F6CB_0B69:
  F6CB:0B69  a30e0d         mov word ptr [0xd0e], ax               ; wd_value_high
loc_F6CB_0B6C:
  F6CB:0B6C  1f             pop ds
  F6CB:0B6D  5d             pop bp
  F6CB:0B6E  cb             retf 

; ---------------- clear_wd   linear F781F
; called from F6CB:03ED, F6CB:0483
clear_wd:
  F6CB:0B6F  55             push bp
  F6CB:0B70  8bec           mov bp, sp
  F6CB:0B72  1e             push ds
  F6CB:0B73  b84000         mov ax, 0x40
  F6CB:0B76  8ed8           mov ds, ax
  F6CB:0B78  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0B7C  7508           jne loc_F6CB_0B86
  F6CB:0B7E  a10e0d         mov ax, word ptr [0xd0e]               ; wd_value_high
  F6CB:0B81  a30c0d         mov word ptr [0xd0c], ax               ; wd_value
  F6CB:0B84  eb06           jmp loc_F6CB_0B8C
loc_F6CB_0B86:
  F6CB:0B86  a10c0d         mov ax, word ptr [0xd0c]               ; wd_value
  F6CB:0B89  a30e0d         mov word ptr [0xd0e], ax               ; wd_value_high
loc_F6CB_0B8C:
  F6CB:0B8C  1f             pop ds
  F6CB:0B8D  5d             pop bp
  F6CB:0B8E  cb             retf 

; ---------------- draw_spot_size   linear F783F
; looks register CL up in 100 pairs of limits
; called from F6CB:0231, F6CB:0AAB
draw_spot_size:
  F6CB:0B8F  55             push bp
  F6CB:0B90  8bec           mov bp, sp
  F6CB:0B92  83ec1a         sub sp, 0x1a
  F6CB:0B95  1e             push ds
  F6CB:0B96  b84000         mov ax, 0x40
  F6CB:0B99  8ed8           mov ds, ax
  F6CB:0B9B  833e120d00     cmp word ptr [0xd12], 0                ; spot_field_on
  F6CB:0BA0  7503           jne loc_F6CB_0BA5
  F6CB:0BA2  e9a000         jmp loc_F6CB_0C45
loc_F6CB_0BA5:
  F6CB:0BA5  c746e60000     mov word ptr [bp - 0x1a], 0
  F6CB:0BAA  eb25           jmp loc_F6CB_0BD1
loc_F6CB_0BAC:
  F6CB:0BAC  8b5ee6         mov bx, word ptr [bp - 0x1a]
  F6CB:0BAF  d1e3           shl bx, 1
  F6CB:0BB1  d1e3           shl bx, 1
  F6CB:0BB3  8b871e0d       mov ax, word ptr [bx + 0xd1e]          ; spot_limits
  F6CB:0BB7  3b06180d       cmp ax, word ptr [0xd18]               ; cl_value
  F6CB:0BBB  7211           jb loc_F6CB_0BCE
  F6CB:0BBD  8b5ee6         mov bx, word ptr [bp - 0x1a]
  F6CB:0BC0  d1e3           shl bx, 1
  F6CB:0BC2  d1e3           shl bx, 1
  F6CB:0BC4  8b87200d       mov ax, word ptr [bx + 0xd20]          ; spot_limits_lower
  F6CB:0BC8  3b06180d       cmp ax, word ptr [0xd18]               ; cl_value
  F6CB:0BCC  7609           jbe loc_F6CB_0BD7
loc_F6CB_0BCE:
  F6CB:0BCE  ff46e6         inc word ptr [bp - 0x1a]
loc_F6CB_0BD1:
  F6CB:0BD1  837ee664       cmp word ptr [bp - 0x1a], 0x64
  F6CB:0BD5  7cd5           jl loc_F6CB_0BAC
loc_F6CB_0BD7:
  F6CB:0BD7  b88c11         mov ax, 0x118c                         ; start_spot
  F6CB:0BDA  1e             push ds
  F6CB:0BDB  50             push ax
  F6CB:0BDC  8d46e8         lea ax, [bp - 0x18]
  F6CB:0BDF  16             push ss
  F6CB:0BE0  50             push ax
  F6CB:0BE1  9a4800baf8     lcall strcpy
  F6CB:0BE6  b80a00         mov ax, 0xa
  F6CB:0BE9  50             push ax
  F6CB:0BEA  8d46ec         lea ax, [bp - 0x14]
  F6CB:0BED  16             push ss
  F6CB:0BEE  50             push ax
  F6CB:0BEF  ff76e6         push word ptr [bp - 0x1a]
  F6CB:0BF2  9a0d00baf8     lcall itoa
  F6CB:0BF7  8d46ec         lea ax, [bp - 0x14]
  F6CB:0BFA  16             push ss
  F6CB:0BFB  50             push ax
  F6CB:0BFC  9ae802baf8     lcall strlen
  F6CB:0C01  83c414         add sp, 0x14
  F6CB:0C04  8946e6         mov word ptr [bp - 0x1a], ax
  F6CB:0C07  837ee602       cmp word ptr [bp - 0x1a], 2
  F6CB:0C0B  7514           jne loc_F6CB_0C21
  F6CB:0C0D  8d46ec         lea ax, [bp - 0x14]
  F6CB:0C10  16             push ss
  F6CB:0C11  50             push ax
  F6CB:0C12  8d46e8         lea ax, [bp - 0x18]
  F6CB:0C15  16             push ss
  F6CB:0C16  50             push ax
  F6CB:0C17  9a4800baf8     lcall strcpy
  F6CB:0C1C  83c408         add sp, 8
  F6CB:0C1F  eb06           jmp loc_F6CB_0C27
loc_F6CB_0C21:
  F6CB:0C21  8a46ec         mov al, byte ptr [bp - 0x14]
  F6CB:0C24  8846e9         mov byte ptr [bp - 0x17], al
loc_F6CB_0C27:
  F6CB:0C27  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0C2B  9a6909d9f5     lcall set_text_attribute
  F6CB:0C30  ff361d0d       push word ptr [0xd1d]                  ; spot_row
  F6CB:0C34  ff361c0d       push word ptr [0xd1c]                  ; spot_column
  F6CB:0C38  8d46e8         lea ax, [bp - 0x18]
  F6CB:0C3B  16             push ss
  F6CB:0C3C  50             push ax
  F6CB:0C3D  9a4908d9f5     lcall put_string
  F6CB:0C42  83c40a         add sp, 0xa
loc_F6CB_0C45:
  F6CB:0C45  1f             pop ds
  F6CB:0C46  8be5           mov sp, bp
  F6CB:0C48  5d             pop bp
  F6CB:0C49  cb             retf 

; ---------------- set_cl_for_spot_size   linear F78FA
; called from F6CB:009A
set_cl_for_spot_size:
  F6CB:0C4A  55             push bp
  F6CB:0C4B  8bec           mov bp, sp
  F6CB:0C4D  1e             push ds
  F6CB:0C4E  b84000         mov ax, 0x40
  F6CB:0C51  8ed8           mov ds, ax
  F6CB:0C53  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0C58  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0C5B  750b           jne loc_F6CB_0C68
  F6CB:0C5D  a3180d         mov word ptr [0xd18], ax               ; cl_value
  F6CB:0C60  c706160d0100   mov word ptr [0xd16], 1                ; spot_new
  F6CB:0C66  eb03           jmp loc_F6CB_0C6B
loc_F6CB_0C68:
  F6CB:0C68  a31a0d         mov word ptr [0xd1a], ax               ; cl_value_high
loc_F6CB_0C6B:
  F6CB:0C6B  1f             pop ds
  F6CB:0C6C  5d             pop bp
  F6CB:0C6D  cb             retf 

; ---------------- clear_spot_size   linear F791E
; called from F6CB:03F4, F6CB:048B
clear_spot_size:
  F6CB:0C6E  55             push bp
  F6CB:0C6F  8bec           mov bp, sp
  F6CB:0C71  1e             push ds
  F6CB:0C72  b84000         mov ax, 0x40
  F6CB:0C75  8ed8           mov ds, ax
  F6CB:0C77  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0C7B  7508           jne loc_F6CB_0C85
  F6CB:0C7D  a11a0d         mov ax, word ptr [0xd1a]               ; cl_value_high
  F6CB:0C80  a3180d         mov word ptr [0xd18], ax               ; cl_value
  F6CB:0C83  eb06           jmp loc_F6CB_0C8B
loc_F6CB_0C85:
  F6CB:0C85  a1180d         mov ax, word ptr [0xd18]               ; cl_value
  F6CB:0C88  a31a0d         mov word ptr [0xd1a], ax               ; cl_value_high
loc_F6CB_0C8B:
  F6CB:0C8B  1f             pop ds
  F6CB:0C8C  5d             pop bp
  F6CB:0C8D  cb             retf 

; ---------------- draw_signal_or_pressure   linear F793E
; called from F6CB:0AAF, F6CB:0D22
draw_signal_or_pressure:
  F6CB:0C8E  55             push bp
  F6CB:0C8F  8bec           mov bp, sp
  F6CB:0C91  1e             push ds
  F6CB:0C92  b84000         mov ax, 0x40
  F6CB:0C95  8ed8           mov ds, ax
  F6CB:0C97  833eb20e01     cmp word ptr [0xeb2], 1                ; signal_field_on
  F6CB:0C9C  751c           jne loc_F6CB_0CBA
  F6CB:0C9E  833e6e0f01     cmp word ptr [0xf6e], 1                ; pressure_field_on
  F6CB:0CA3  7515           jne loc_F6CB_0CBA
  F6CB:0CA5  a0b00e         mov al, byte ptr [0xeb0]               ; signal_or_pressure
  F6CB:0CA8  2ae4           sub ah, ah
  F6CB:0CAA  0ac0           or al, al
  F6CB:0CAC  7406           je loc_F6CB_0CB4
  F6CB:0CAE  3c01           cmp al, 1
  F6CB:0CB0  7416           je loc_F6CB_0CC8
  F6CB:0CB2  eb18           jmp loc_F6CB_0CCC
loc_F6CB_0CB4:
  F6CB:0CB4  0e             push cs
  F6CB:0CB5  e87000         call draw_signal_name
  F6CB:0CB8  eb12           jmp loc_F6CB_0CCC
loc_F6CB_0CBA:
  F6CB:0CBA  833eb20e00     cmp word ptr [0xeb2], 0                ; signal_field_on
  F6CB:0CBF  75f3           jne loc_F6CB_0CB4
  F6CB:0CC1  833e6e0f00     cmp word ptr [0xf6e], 0                ; pressure_field_on
  F6CB:0CC6  7404           je loc_F6CB_0CCC
loc_F6CB_0CC8:
  F6CB:0CC8  0e             push cs
  F6CB:0CC9  e8fc00         call draw_pressure
loc_F6CB_0CCC:
  F6CB:0CCC  1f             pop ds
  F6CB:0CCD  5d             pop bp
  F6CB:0CCE  cb             retf 

; ---------------- blank_signal_or_pressure   linear F797F
; called from F6CB:0D1E
blank_signal_or_pressure:
  F6CB:0CCF  55             push bp
  F6CB:0CD0  8bec           mov bp, sp
  F6CB:0CD2  1e             push ds
  F6CB:0CD3  b84000         mov ax, 0x40
  F6CB:0CD6  8ed8           mov ds, ax
  F6CB:0CD8  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0CDC  9a6909d9f5     lcall set_text_attribute
  F6CB:0CE1  ff36af0e       push word ptr [0xeaf]                  ; signal_or_pressure_row
  F6CB:0CE5  ff36ae0e       push word ptr [0xeae]                  ; signal_or_pressure_column
  F6CB:0CE9  b88f11         mov ax, 0x118f                         ; blank_signal, '     '
  F6CB:0CEC  1e             push ds
  F6CB:0CED  50             push ax
  F6CB:0CEE  9a4908d9f5     lcall put_string
  F6CB:0CF3  83c40a         add sp, 0xa
  F6CB:0CF6  1f             pop ds
  F6CB:0CF7  5d             pop bp
  F6CB:0CF8  cb             retf 

; ---------------- choose_signal_or_pressure   linear F79A9
; by vacuum mode
; called from F6CB:0126
choose_signal_or_pressure:
  F6CB:0CF9  55             push bp
  F6CB:0CFA  8bec           mov bp, sp
  F6CB:0CFC  1e             push ds
  F6CB:0CFD  b84000         mov ax, 0x40
  F6CB:0D00  8ed8           mov ds, ax
  F6CB:0D02  8a4606         mov al, byte ptr [bp + 6]
  F6CB:0D05  a2b00e         mov byte ptr [0xeb0], al               ; signal_or_pressure
  F6CB:0D08  803e640c02     cmp byte ptr [0xc64], 2                ; last_field_choice
  F6CB:0D0D  7516           jne loc_F6CB_0D25
  F6CB:0D0F  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0D14  750f           jne loc_F6CB_0D25
  F6CB:0D16  833e520c01     cmp word ptr [0xc52], 1                ; last_field_shown
  F6CB:0D1B  7508           jne loc_F6CB_0D25
  F6CB:0D1D  0e             push cs
  F6CB:0D1E  e8aeff         call blank_signal_or_pressure
  F6CB:0D21  0e             push cs
  F6CB:0D22  e869ff         call draw_signal_or_pressure
loc_F6CB_0D25:
  F6CB:0D25  1f             pop ds
  F6CB:0D26  5d             pop bp
  F6CB:0D27  cb             retf 

; ---------------- draw_signal_name   linear F79D8
; called from F6CB:0257, F6CB:0CB5
draw_signal_name:
  F6CB:0D28  55             push bp
  F6CB:0D29  8bec           mov bp, sp
  F6CB:0D2B  1e             push ds
  F6CB:0D2C  b84000         mov ax, 0x40
  F6CB:0D2F  8ed8           mov ds, ax
  F6CB:0D31  833eb20e00     cmp word ptr [0xeb2], 0                ; signal_field_on
  F6CB:0D36  7437           je loc_F6CB_0D6F
  F6CB:0D38  803eb80e15     cmp byte ptr [0xeb8], 0x15             ; signal_code
  F6CB:0D3D  7605           jbe loc_F6CB_0D44
  F6CB:0D3F  c606b80e15     mov byte ptr [0xeb8], 0x15             ; signal_code
loc_F6CB_0D44:
  F6CB:0D44  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0D48  9a6909d9f5     lcall set_text_attribute
  F6CB:0D4D  ff36bb0e       push word ptr [0xebb]                  ; signal_row
  F6CB:0D51  ff36ba0e       push word ptr [0xeba]                  ; signal_column
  F6CB:0D55  8a1eb80e       mov bl, byte ptr [0xeb8]               ; signal_code
  F6CB:0D59  2aff           sub bh, bh
  F6CB:0D5B  d1e3           shl bx, 1
  F6CB:0D5D  d1e3           shl bx, 1
  F6CB:0D5F  ffb7c00e       push word ptr [bx + 0xec0]             ; signal_names_segment
  F6CB:0D63  ffb7be0e       push word ptr [bx + 0xebe]             ; signal_names
  F6CB:0D67  9a4908d9f5     lcall put_string
  F6CB:0D6C  83c40a         add sp, 0xa
loc_F6CB_0D6F:
  F6CB:0D6F  1f             pop ds
  F6CB:0D70  5d             pop bp
  F6CB:0D71  cb             retf 

; ---------------- set_signal   linear F7A22
; called from F6CB:00CC
set_signal:
  F6CB:0D72  55             push bp
  F6CB:0D73  8bec           mov bp, sp
  F6CB:0D75  1e             push ds
  F6CB:0D76  b84000         mov ax, 0x40
  F6CB:0D79  8ed8           mov ds, ax
  F6CB:0D7B  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0D80  8a4606         mov al, byte ptr [bp + 6]
  F6CB:0D83  750b           jne loc_F6CB_0D90
  F6CB:0D85  a2b80e         mov byte ptr [0xeb8], al               ; signal_code
  F6CB:0D88  c706b60e0100   mov word ptr [0xeb6], 1                ; signal_new
  F6CB:0D8E  eb03           jmp loc_F6CB_0D93
loc_F6CB_0D90:
  F6CB:0D90  a2b90e         mov byte ptr [0xeb9], al               ; signal_code_high
loc_F6CB_0D93:
  F6CB:0D93  1f             pop ds
  F6CB:0D94  5d             pop bp
  F6CB:0D95  cb             retf 

; ---------------- set_gain_filter   linear F7A46
; stored, not shown
; called from F6CB:00D5
set_gain_filter:
  F6CB:0D96  55             push bp
  F6CB:0D97  8bec           mov bp, sp
  F6CB:0D99  1e             push ds
  F6CB:0D9A  b84000         mov ax, 0x40
  F6CB:0D9D  8ed8           mov ds, ax
  F6CB:0D9F  8a4606         mov al, byte ptr [bp + 6]
  F6CB:0DA2  a2bc0e         mov byte ptr [0xebc], al               ; gain_filter_value
  F6CB:0DA5  1f             pop ds
  F6CB:0DA6  5d             pop bp
  F6CB:0DA7  cb             retf 

; ---------------- clear_signal   linear F7A58
; called from F6CB:03FB, F6CB:0493
clear_signal:
  F6CB:0DA8  55             push bp
  F6CB:0DA9  8bec           mov bp, sp
  F6CB:0DAB  1e             push ds
  F6CB:0DAC  b84000         mov ax, 0x40
  F6CB:0DAF  8ed8           mov ds, ax
  F6CB:0DB1  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0DB5  7508           jne loc_F6CB_0DBF
  F6CB:0DB7  a0b90e         mov al, byte ptr [0xeb9]               ; signal_code_high
  F6CB:0DBA  a2b80e         mov byte ptr [0xeb8], al               ; signal_code
  F6CB:0DBD  eb06           jmp loc_F6CB_0DC5
loc_F6CB_0DBF:
  F6CB:0DBF  a0b80e         mov al, byte ptr [0xeb8]               ; signal_code
  F6CB:0DC2  a2b90e         mov byte ptr [0xeb9], al               ; signal_code_high
loc_F6CB_0DC5:
  F6CB:0DC5  1f             pop ds
  F6CB:0DC6  5d             pop bp
  F6CB:0DC7  cb             retf 

; ---------------- draw_pressure   linear F7A78
; in Pa, never more than 999
; pointer to it in data at 0D63
; called from F6CB:027D, F6CB:0CC9
draw_pressure:
  F6CB:0DC8  55             push bp
  F6CB:0DC9  8bec           mov bp, sp
  F6CB:0DCB  83ec1a         sub sp, 0x1a
  F6CB:0DCE  1e             push ds
  F6CB:0DCF  b84000         mov ax, 0x40
  F6CB:0DD2  8ed8           mov ds, ax
  F6CB:0DD4  833e6e0f00     cmp word ptr [0xf6e], 0                ; pressure_field_on
  F6CB:0DD9  7503           jne loc_F6CB_0DDE
  F6CB:0DDB  e9ad00         jmp loc_F6CB_0E8B
loc_F6CB_0DDE:
  F6CB:0DDE  813e740fe703   cmp word ptr [0xf74], 0x3e7            ; pressure_value
  F6CB:0DE4  7606           jbe loc_F6CB_0DEC
  F6CB:0DE6  c706740fe703   mov word ptr [0xf74], 0x3e7            ; pressure_value
loc_F6CB_0DEC:
  F6CB:0DEC  b89511         mov ax, 0x1195                         ; blank_pressure, '   '
  F6CB:0DEF  1e             push ds
  F6CB:0DF0  50             push ax
  F6CB:0DF1  8d46e8         lea ax, [bp - 0x18]
  F6CB:0DF4  16             push ss
  F6CB:0DF5  50             push ax
  F6CB:0DF6  9a4800baf8     lcall strcpy
  F6CB:0DFB  83c408         add sp, 8
  F6CB:0DFE  833e740f00     cmp word ptr [0xf74], 0                ; pressure_value
  F6CB:0E03  744c           je loc_F6CB_0E51
  F6CB:0E05  b80a00         mov ax, 0xa
  F6CB:0E08  50             push ax
  F6CB:0E09  8d46ec         lea ax, [bp - 0x14]
  F6CB:0E0C  16             push ss
  F6CB:0E0D  50             push ax
  F6CB:0E0E  ff36740f       push word ptr [0xf74]                  ; pressure_value
  F6CB:0E12  9a0d00baf8     lcall itoa
  F6CB:0E17  8d46ec         lea ax, [bp - 0x14]
  F6CB:0E1A  16             push ss
  F6CB:0E1B  50             push ax
  F6CB:0E1C  9ae802baf8     lcall strlen
  F6CB:0E21  8946e6         mov word ptr [bp - 0x1a], ax
  F6CB:0E24  837ee601       cmp word ptr [bp - 0x1a], 1
  F6CB:0E28  750a           jne loc_F6CB_0E34
  F6CB:0E2A  8d46ec         lea ax, [bp - 0x14]
  F6CB:0E2D  16             push ss
  F6CB:0E2E  50             push ax
  F6CB:0E2F  8d46ea         lea ax, [bp - 0x16]
  F6CB:0E32  eb13           jmp loc_F6CB_0E47
loc_F6CB_0E34:
  F6CB:0E34  837ee602       cmp word ptr [bp - 0x1a], 2
  F6CB:0E38  8d46ec         lea ax, [bp - 0x14]
  F6CB:0E3B  16             push ss
  F6CB:0E3C  50             push ax
  F6CB:0E3D  7505           jne loc_F6CB_0E44
  F6CB:0E3F  8d46e9         lea ax, [bp - 0x17]
  F6CB:0E42  eb03           jmp loc_F6CB_0E47
loc_F6CB_0E44:
  F6CB:0E44  8d46e8         lea ax, [bp - 0x18]
loc_F6CB_0E47:
  F6CB:0E47  16             push ss
  F6CB:0E48  50             push ax
  F6CB:0E49  9a4800baf8     lcall strcpy
  F6CB:0E4E  83c414         add sp, 0x14
loc_F6CB_0E51:
  F6CB:0E51  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0E55  9a6909d9f5     lcall set_text_attribute
  F6CB:0E5A  ff36790f       push word ptr [0xf79]                  ; pressure_row
  F6CB:0E5E  ff36780f       push word ptr [0xf78]                  ; pressure_column
  F6CB:0E62  8d46e8         lea ax, [bp - 0x18]
  F6CB:0E65  16             push ss
  F6CB:0E66  50             push ax
  F6CB:0E67  9a4908d9f5     lcall put_string
  F6CB:0E6C  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0E70  9a6909d9f5     lcall set_text_attribute
  F6CB:0E75  ff36790f       push word ptr [0xf79]                  ; pressure_row
  F6CB:0E79  a0780f         mov al, byte ptr [0xf78]               ; pressure_column
  F6CB:0E7C  0403           add al, 3
  F6CB:0E7E  50             push ax
  F6CB:0E7F  b81a00         mov ax, 0x1a
  F6CB:0E82  50             push ax
  F6CB:0E83  9af507d9f5     lcall put_char_attr
  F6CB:0E88  83c412         add sp, 0x12
loc_F6CB_0E8B:
  F6CB:0E8B  1f             pop ds
  F6CB:0E8C  8be5           mov sp, bp
  F6CB:0E8E  5d             pop bp
  F6CB:0E8F  cb             retf 

; ---------------- set_pressure   linear F7B40
; called from F6CB:00DE
set_pressure:
  F6CB:0E90  55             push bp
  F6CB:0E91  8bec           mov bp, sp
  F6CB:0E93  1e             push ds
  F6CB:0E94  b84000         mov ax, 0x40
  F6CB:0E97  8ed8           mov ds, ax
  F6CB:0E99  833efe0000     cmp word ptr [0xfe], 0                 ; mode_reset
  F6CB:0E9E  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0EA1  750b           jne loc_F6CB_0EAE
  F6CB:0EA3  a3740f         mov word ptr [0xf74], ax               ; pressure_value
  F6CB:0EA6  c706720f0100   mov word ptr [0xf72], 1                ; pressure_new
  F6CB:0EAC  eb03           jmp loc_F6CB_0EB1
loc_F6CB_0EAE:
  F6CB:0EAE  a3760f         mov word ptr [0xf76], ax               ; pressure_value_high
loc_F6CB_0EB1:
  F6CB:0EB1  1f             pop ds
  F6CB:0EB2  5d             pop bp
  F6CB:0EB3  cb             retf 

; ---------------- clear_pressure   linear F7B64
; called from F6CB:0405, F6CB:049B
clear_pressure:
  F6CB:0EB4  55             push bp
  F6CB:0EB5  8bec           mov bp, sp
  F6CB:0EB7  1e             push ds
  F6CB:0EB8  b84000         mov ax, 0x40
  F6CB:0EBB  8ed8           mov ds, ax
  F6CB:0EBD  837e0600       cmp word ptr [bp + 6], 0
  F6CB:0EC1  7508           jne loc_F6CB_0ECB
  F6CB:0EC3  a1760f         mov ax, word ptr [0xf76]               ; pressure_value_high
  F6CB:0EC6  a3740f         mov word ptr [0xf74], ax               ; pressure_value
  F6CB:0EC9  eb06           jmp loc_F6CB_0ED1
loc_F6CB_0ECB:
  F6CB:0ECB  a1740f         mov ax, word ptr [0xf74]               ; pressure_value
  F6CB:0ECE  a3760f         mov word ptr [0xf76], ax               ; pressure_value_high
loc_F6CB_0ED1:
  F6CB:0ED1  1f             pop ds
  F6CB:0ED2  5d             pop bp
  F6CB:0ED3  cb             retf 

; ---------------- photo_text_show_label   linear F7B84
; shows a stored text in place of the values
; called from F6CB:0138
photo_text_show_label:
  F6CB:0ED4  55             push bp
  F6CB:0ED5  8bec           mov bp, sp
  F6CB:0ED7  1e             push ds
  F6CB:0ED8  b84000         mov ax, 0x40
  F6CB:0EDB  8ed8           mov ds, ax
  F6CB:0EDD  c45e06         les bx, ptr [bp + 6]
  F6CB:0EE0  268a07         mov al, byte ptr es:[bx]
  F6CB:0EE3  a20a01         mov byte ptr [0x10a], al               ; accv_code
  F6CB:0EE6  c45e06         les bx, ptr [bp + 6]
  F6CB:0EE9  268a4701       mov al, byte ptr es:[bx + 1]
  F6CB:0EED  a24e03         mov byte ptr [0x34e], al               ; mag_code
  F6CB:0EF0  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0EF3  8b5608         mov dx, word ptr [bp + 8]
  F6CB:0EF6  40             inc ax
  F6CB:0EF7  40             inc ax
  F6CB:0EF8  52             push dx
  F6CB:0EF9  50             push ax
  F6CB:0EFA  b8460c         mov ax, 0xc46                          ; number_text, '0000'
  F6CB:0EFD  1e             push ds
  F6CB:0EFE  50             push ax
  F6CB:0EFF  9a4800baf8     lcall strcpy
  F6CB:0F04  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0F07  8b5608         mov dx, word ptr [bp + 8]
  F6CB:0F0A  050700         add ax, 7
  F6CB:0F0D  52             push dx
  F6CB:0F0E  50             push ax
  F6CB:0F0F  b86c0c         mov ax, 0xc6c                          ; title_text, '          '
  F6CB:0F12  1e             push ds
  F6CB:0F13  50             push ax
  F6CB:0F14  9a4800baf8     lcall strcpy
  F6CB:0F19  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0F1C  8b5608         mov dx, word ptr [bp + 8]
  F6CB:0F1F  051200         add ax, 0x12
  F6CB:0F22  52             push dx
  F6CB:0F23  50             push ax
  F6CB:0F24  b88a0c         mov ax, 0xc8a                          ; second_text, '         '
  F6CB:0F27  1e             push ds
  F6CB:0F28  50             push ax
  F6CB:0F29  9a4800baf8     lcall strcpy
  F6CB:0F2E  c45e06         les bx, ptr [bp + 6]
  F6CB:0F31  268a471c       mov al, byte ptr es:[bx + 0x1c]
  F6CB:0F35  8ae0           mov ah, al
  F6CB:0F37  2ac0           sub al, al
  F6CB:0F39  c45e06         les bx, ptr [bp + 6]
  F6CB:0F3C  268a4f1d       mov cl, byte ptr es:[bx + 0x1d]
  F6CB:0F40  2aed           sub ch, ch
  F6CB:0F42  0bc1           or ax, cx
  F6CB:0F44  a30c0d         mov word ptr [0xd0c], ax               ; wd_value
  F6CB:0F47  c45e06         les bx, ptr [bp + 6]
  F6CB:0F4A  268a471e       mov al, byte ptr es:[bx + 0x1e]
  F6CB:0F4E  8ae0           mov ah, al
  F6CB:0F50  2ac0           sub al, al
  F6CB:0F52  c45e06         les bx, ptr [bp + 6]
  F6CB:0F55  268a4f1f       mov cl, byte ptr es:[bx + 0x1f]
  F6CB:0F59  2aed           sub ch, ch
  F6CB:0F5B  0bc1           or ax, cx
  F6CB:0F5D  a3180d         mov word ptr [0xd18], ax               ; cl_value
  F6CB:0F60  c45e06         les bx, ptr [bp + 6]
  F6CB:0F63  268a4720       mov al, byte ptr es:[bx + 0x20]
  F6CB:0F67  a2b80e         mov byte ptr [0xeb8], al               ; signal_code
  F6CB:0F6A  c45e06         les bx, ptr [bp + 6]
  F6CB:0F6D  268a4721       mov al, byte ptr es:[bx + 0x21]
  F6CB:0F71  8ae0           mov ah, al
  F6CB:0F73  2ac0           sub al, al
  F6CB:0F75  c45e06         les bx, ptr [bp + 6]
  F6CB:0F78  268a4f22       mov cl, byte ptr es:[bx + 0x22]
  F6CB:0F7C  2aed           sub ch, ch
  F6CB:0F7E  0bc1           or ax, cx
  F6CB:0F80  a3740f         mov word ptr [0xf74], ax               ; pressure_value
  F6CB:0F83  ff36fc00       push word ptr [0xfc]                   ; field_attribute
  F6CB:0F87  9a6909d9f5     lcall set_text_attribute
  F6CB:0F8C  ff360201       push word ptr [0x102]                  ; text_start_rows
  F6CB:0F90  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0F94  b89911         mov ax, 0x1199                         ; blank_lines_4, '                                        '
  F6CB:0F97  1e             push ds
  F6CB:0F98  50             push ax
  F6CB:0F99  9a4908d9f5     lcall put_string
  F6CB:0F9E  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:0FA1  40             inc ax
  F6CB:0FA2  50             push ax
  F6CB:0FA3  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0FA7  b8c211         mov ax, 0x11c2                         ; label_line_2, '                                        '
  F6CB:0FAA  1e             push ds
  F6CB:0FAB  50             push ax
  F6CB:0FAC  9a4908d9f5     lcall put_string
  F6CB:0FB1  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:0FB4  40             inc ax
  F6CB:0FB5  40             inc ax
  F6CB:0FB6  50             push ax
  F6CB:0FB7  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0FBB  b8eb11         mov ax, 0x11eb                         ; label_line_3, '                                        '
  F6CB:0FBE  1e             push ds
  F6CB:0FBF  50             push ax
  F6CB:0FC0  9a4908d9f5     lcall put_string
  F6CB:0FC5  83c432         add sp, 0x32
  F6CB:0FC8  a00201         mov al, byte ptr [0x102]               ; text_start_rows
  F6CB:0FCB  0403           add al, 3
  F6CB:0FCD  50             push ax
  F6CB:0FCE  ff360001       push word ptr [0x100]                  ; text_start_columns
  F6CB:0FD2  b81412         mov ax, 0x1214                         ; label_line_4, '                                        '
  F6CB:0FD5  1e             push ds
  F6CB:0FD6  50             push ax
  F6CB:0FD7  9a4908d9f5     lcall put_string
  F6CB:0FDC  83c408         add sp, 8
  F6CB:0FDF  0e             push cs
  F6CB:0FE0  e8c1f4         call photo_text_draw_all
  F6CB:0FE3  1f             pop ds
  F6CB:0FE4  5d             pop bp
  F6CB:0FE5  cb             retf 

; ---------------- photo_text_field_mask   linear F7C96
; which fields are drawn
; called from F6CB:0142
photo_text_field_mask:
  F6CB:0FE6  55             push bp
  F6CB:0FE7  8bec           mov bp, sp
  F6CB:0FE9  1e             push ds
  F6CB:0FEA  b84000         mov ax, 0x40
  F6CB:0FED  8ed8           mov ds, ax
  F6CB:0FEF  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0FF2  250080         and ax, 0x8000
  F6CB:0FF5  a30401         mov word ptr [0x104], ax               ; accv_field_on
  F6CB:0FF8  8b4606         mov ax, word ptr [bp + 6]
  F6CB:0FFB  250040         and ax, 0x4000
  F6CB:0FFE  a34803         mov word ptr [0x348], ax               ; mag_field_on
  F6CB:1001  8b4606         mov ax, word ptr [bp + 6]
  F6CB:1004  250020         and ax, 0x2000
  F6CB:1007  a3400c         mov word ptr [0xc40], ax               ; number_field_on
  F6CB:100A  8b4606         mov ax, word ptr [bp + 6]
  F6CB:100D  250010         and ax, 0x1000
  F6CB:1010  a3660c         mov word ptr [0xc66], ax               ; title_field_on
  F6CB:1013  8b4606         mov ax, word ptr [bp + 6]
  F6CB:1016  250008         and ax, 0x800
  F6CB:1019  a3840c         mov word ptr [0xc84], ax               ; second_field_on
  F6CB:101C  8b4606         mov ax, word ptr [bp + 6]
  F6CB:101F  250004         and ax, 0x400
  F6CB:1022  a3060d         mov word ptr [0xd06], ax               ; wd_field_on
  F6CB:1025  8b4606         mov ax, word ptr [bp + 6]
  F6CB:1028  250002         and ax, 0x200
  F6CB:102B  a3120d         mov word ptr [0xd12], ax               ; spot_field_on
  F6CB:102E  8b4606         mov ax, word ptr [bp + 6]
  F6CB:1031  250001         and ax, 0x100
  F6CB:1034  a3b20e         mov word ptr [0xeb2], ax               ; signal_field_on
  F6CB:1037  8b4606         mov ax, word ptr [bp + 6]
  F6CB:103A  258000         and ax, 0x80
  F6CB:103D  a36e0f         mov word ptr [0xf6e], ax               ; pressure_field_on
  F6CB:1040  833e6e0f01     cmp word ptr [0xf6e], 1                ; pressure_field_on
  F6CB:1045  7506           jne loc_F6CB_104D
  F6CB:1047  c706b20e0000   mov word ptr [0xeb2], 0                ; signal_field_on
loc_F6CB_104D:
  F6CB:104D  1f             pop ds
  F6CB:104E  5d             pop bp
  F6CB:104F  cb             retf 

; ---------------- meter_show   linear F7D00
; shows the exposure meter on lines 16 and 17 hex
; called from F2B8:0E41, F7D0:0093
meter_show:
  F7D0:0000  55             push bp
  F7D0:0001  8bec           mov bp, sp
  F7D0:0003  1e             push ds
  F7D0:0004  b84000         mov ax, 0x40
  F7D0:0007  8ed8           mov ds, ax
  F7D0:0009  0e             push cs
  F7D0:000A  e88f01         call meter_save_text
  F7D0:000D  c70640120100   mov word ptr [0x1240], 1               ; meter_on
  F7D0:0013  b80100         mov ax, 1
  F7D0:0016  50             push ax
  F7D0:0017  9a6909d9f5     lcall set_text_attribute
  F7D0:001C  b81600         mov ax, 0x16
  F7D0:001F  50             push ax
  F7D0:0020  b00a           mov al, 0xa
  F7D0:0022  50             push ax
  F7D0:0023  ff364a12       push word ptr [0x124a]
  F7D0:0027  ff364812       push word ptr [0x1248]                 ; meter_text_1_ptr
  F7D0:002B  9a4908d9f5     lcall put_string
  F7D0:0030  b81700         mov ax, 0x17
  F7D0:0033  50             push ax
  F7D0:0034  b00a           mov al, 0xa
  F7D0:0036  50             push ax
  F7D0:0037  ff364e12       push word ptr [0x124e]
  F7D0:003B  ff364c12       push word ptr [0x124c]                 ; meter_text_2_ptr
  F7D0:003F  9a4908d9f5     lcall put_string
  F7D0:0044  83c412         add sp, 0x12
  F7D0:0047  1f             pop ds
  F7D0:0048  5d             pop bp
  F7D0:0049  cb             retf 

; ---------------- meter_hide   linear F7D4A
; removes it and puts the old text back
; called from F2B8:0E5C, F7D0:00A0
meter_hide:
  F7D0:004A  55             push bp
  F7D0:004B  8bec           mov bp, sp
  F7D0:004D  1e             push ds
  F7D0:004E  b84000         mov ax, 0x40
  F7D0:0051  8ed8           mov ds, ax
  F7D0:0053  0e             push cs
  F7D0:0054  e89c01         call meter_restore_text
  F7D0:0057  c70640120000   mov word ptr [0x1240], 0               ; meter_on
  F7D0:005D  1f             pop ds
  F7D0:005E  5d             pop bp
  F7D0:005F  cb             retf 

; ---------------- is_meter_on   linear F7D60
; 1 while the exposure meter is on
; called from F000:03F6, F2B8:0E2E, F2B8:0E52
is_meter_on:
  F7D0:0060  55             push bp
  F7D0:0061  8bec           mov bp, sp
  F7D0:0063  1e             push ds
  F7D0:0064  b84000         mov ax, 0x40
  F7D0:0067  8ed8           mov ds, ax
  F7D0:0069  a14012         mov ax, word ptr [0x1240]              ; meter_on
  F7D0:006C  1f             pop ds
  F7D0:006D  5d             pop bp
  F7D0:006E  cb             retf 

; ---------------- meter_select   linear F7D6F
; C2 02: exposure meter on or off
; called from F2B8:0F07
meter_select:
  F7D0:006F  55             push bp
  F7D0:0070  8bec           mov bp, sp
  F7D0:0072  1e             push ds
  F7D0:0073  b84000         mov ax, 0x40
  F7D0:0076  8ed8           mov ds, ax
  F7D0:0078  8b4606         mov ax, word ptr [bp + 6]
  F7D0:007B  a33e12         mov word ptr [0x123e], ax              ; meter_choice
  F7D0:007E  837e0601       cmp word ptr [bp + 6], 1
  F7D0:0082  7514           jne loc_F7D0_0098
  F7D0:0084  833e401200     cmp word ptr [0x1240], 0               ; meter_on
  F7D0:0089  7518           jne loc_F7D0_00A3
  F7D0:008B  833e421201     cmp word ptr [0x1242], 1               ; meter_allowed
  F7D0:0090  7511           jne loc_F7D0_00A3
  F7D0:0092  0e             push cs
  F7D0:0093  e86aff         call meter_show
  F7D0:0096  eb0b           jmp loc_F7D0_00A3
loc_F7D0_0098:
  F7D0:0098  833e401201     cmp word ptr [0x1240], 1               ; meter_on
  F7D0:009D  7504           jne loc_F7D0_00A3
  F7D0:009F  0e             push cs
  F7D0:00A0  e8a7ff         call meter_hide
loc_F7D0_00A3:
  F7D0:00A3  1f             pop ds
  F7D0:00A4  5d             pop bp
  F7D0:00A5  cb             retf 

; ---------------- get_meter_choice   linear F7DA6
; 1 = the PC wants the exposure meter
; called from F2B8:0E37, F2B8:1C55, F2B8:1C61
get_meter_choice:
  F7D0:00A6  55             push bp
  F7D0:00A7  8bec           mov bp, sp
  F7D0:00A9  1e             push ds
  F7D0:00AA  b84000         mov ax, 0x40
  F7D0:00AD  8ed8           mov ds, ax
  F7D0:00AF  a13e12         mov ax, word ptr [0x123e]              ; meter_choice
  F7D0:00B2  1f             pop ds
  F7D0:00B3  5d             pop bp
  F7D0:00B4  cb             retf 

; ---------------- set_meter_wanted   linear F7DB5
; Stores the meter choice of the PC
; called from F2B8:0E27, F2B8:0E4B
set_meter_wanted:
  F7D0:00B5  55             push bp
  F7D0:00B6  8bec           mov bp, sp
  F7D0:00B8  1e             push ds
  F7D0:00B9  b84000         mov ax, 0x40
  F7D0:00BC  8ed8           mov ds, ax
  F7D0:00BE  8b4606         mov ax, word ptr [bp + 6]
  F7D0:00C1  a34212         mov word ptr [0x1242], ax              ; meter_allowed
  F7D0:00C4  1f             pop ds
  F7D0:00C5  5d             pop bp
  F7D0:00C6  cb             retf 

; ---------------- get_meter_wanted_unused   linear F7DC7
; Never called
; called from nowhere directly
get_meter_wanted_unused:
  F7D0:00C7  55             push bp
  F7D0:00C8  8bec           mov bp, sp
  F7D0:00CA  1e             push ds
  F7D0:00CB  b84000         mov ax, 0x40
  F7D0:00CE  8ed8           mov ds, ax
  F7D0:00D0  a14212         mov ax, word ptr [0x1242]              ; meter_allowed
  F7D0:00D3  1f             pop ds
  F7D0:00D4  5d             pop bp
  F7D0:00D5  cb             retf 

; ---------------- msg_61_meter_bars   linear F7DD6
; two marks, -8 to +8
; called from F000:040C
msg_61_meter_bars:
  F7D0:00D6  55             push bp
  F7D0:00D7  8bec           mov bp, sp
  F7D0:00D9  4c             dec sp
  F7D0:00DA  4c             dec sp
  F7D0:00DB  1e             push ds
  F7D0:00DC  b84000         mov ax, 0x40
  F7D0:00DF  8ed8           mov ds, ax
  F7D0:00E1  8a4606         mov al, byte ptr [bp + 6]
  F7D0:00E4  98             cwde 
  F7D0:00E5  3df8ff         cmp ax, 0xfff8
  F7D0:00E8  7d03           jge loc_F7D0_00ED
  F7D0:00EA  e9aa00         jmp loc_F7D0_0197
loc_F7D0_00ED:
  F7D0:00ED  807e0608       cmp byte ptr [bp + 6], 8
  F7D0:00F1  7e03           jle loc_F7D0_00F6
  F7D0:00F3  e9a100         jmp loc_F7D0_0197
loc_F7D0_00F6:
  F7D0:00F6  8a4608         mov al, byte ptr [bp + 8]
  F7D0:00F9  98             cwde 
  F7D0:00FA  3df8ff         cmp ax, 0xfff8
  F7D0:00FD  7d03           jge loc_F7D0_0102
  F7D0:00FF  e99500         jmp loc_F7D0_0197
loc_F7D0_0102:
  F7D0:0102  807e0808       cmp byte ptr [bp + 8], 8
  F7D0:0106  7e03           jle loc_F7D0_010B
  F7D0:0108  e98c00         jmp loc_F7D0_0197
loc_F7D0_010B:
  F7D0:010B  b80100         mov ax, 1
  F7D0:010E  50             push ax
  F7D0:010F  9a6909d9f5     lcall set_text_attribute
  F7D0:0114  8a4606         mov al, byte ptr [bp + 6]
  F7D0:0117  a24412         mov byte ptr [0x1244], al              ; meter_contrast
  F7D0:011A  8a4608         mov al, byte ptr [bp + 8]
  F7D0:011D  a24512         mov byte ptr [0x1245], al              ; meter_brightness
  F7D0:0120  803e461215     cmp byte ptr [0x1246], 0x15            ; meter_mark_column_1
  F7D0:0125  7506           jne loc_F7D0_012D
  F7D0:0127  c646ff2b       mov byte ptr [bp - 1], 0x2b
  F7D0:012B  eb04           jmp loc_F7D0_0131
loc_F7D0_012D:
  F7D0:012D  c646ff2d       mov byte ptr [bp - 1], 0x2d
loc_F7D0_0131:
  F7D0:0131  b81600         mov ax, 0x16
  F7D0:0134  50             push ax
  F7D0:0135  ff364612       push word ptr [0x1246]                 ; meter_mark_column_1
  F7D0:0139  ff76ff         push word ptr [bp - 1]
  F7D0:013C  9af507d9f5     lcall put_char_attr
  F7D0:0141  803e471215     cmp byte ptr [0x1247], 0x15            ; meter_mark_column_2
  F7D0:0146  7506           jne loc_F7D0_014E
  F7D0:0148  c646ff2b       mov byte ptr [bp - 1], 0x2b
  F7D0:014C  eb04           jmp loc_F7D0_0152
loc_F7D0_014E:
  F7D0:014E  c646ff2d       mov byte ptr [bp - 1], 0x2d
loc_F7D0_0152:
  F7D0:0152  b81700         mov ax, 0x17
  F7D0:0155  50             push ax
  F7D0:0156  ff364712       push word ptr [0x1247]                 ; meter_mark_column_2
  F7D0:015A  ff76ff         push word ptr [bp - 1]
  F7D0:015D  9af507d9f5     lcall put_char_attr
  F7D0:0162  a04412         mov al, byte ptr [0x1244]              ; meter_contrast
  F7D0:0165  0415           add al, 0x15
  F7D0:0167  a24612         mov byte ptr [0x1246], al              ; meter_mark_column_1
  F7D0:016A  b81600         mov ax, 0x16
  F7D0:016D  50             push ax
  F7D0:016E  ff364612       push word ptr [0x1246]                 ; meter_mark_column_1
  F7D0:0172  b81b00         mov ax, 0x1b
  F7D0:0175  50             push ax
  F7D0:0176  9af507d9f5     lcall put_char_attr
  F7D0:017B  a04512         mov al, byte ptr [0x1245]              ; meter_brightness
  F7D0:017E  0415           add al, 0x15
  F7D0:0180  a24712         mov byte ptr [0x1247], al              ; meter_mark_column_2
  F7D0:0183  b81700         mov ax, 0x17
  F7D0:0186  50             push ax
  F7D0:0187  ff364712       push word ptr [0x1247]                 ; meter_mark_column_2
  F7D0:018B  b81b00         mov ax, 0x1b
  F7D0:018E  50             push ax
  F7D0:018F  9af507d9f5     lcall put_char_attr
  F7D0:0194  83c41a         add sp, 0x1a
loc_F7D0_0197:
  F7D0:0197  1f             pop ds
  F7D0:0198  8be5           mov sp, bp
  F7D0:019A  5d             pop bp
  F7D0:019B  cb             retf 

; ---------------- meter_save_text   linear F7E9C
; characters under the meter into memory
; called from F7D0:000A
meter_save_text:
  F7D0:019C  55             push bp
  F7D0:019D  8bec           mov bp, sp
  F7D0:019F  83ec06         sub sp, 6
  F7D0:01A2  1e             push ds
  F7D0:01A3  b84000         mov ax, 0x40
  F7D0:01A6  8ed8           mov ds, ax
  F7D0:01A8  c746fa0000     mov word ptr [bp - 6], 0
  F7D0:01AD  c746fc0080     mov word ptr [bp - 4], 0x8000
  F7D0:01B2  b89d00         mov ax, 0x9d
  F7D0:01B5  50             push ax
  F7D0:01B6  9a480ad9f5     lcall select_bank
  F7D0:01BB  c746fe0000     mov word ptr [bp - 2], 0
  F7D0:01C0  eb19           jmp loc_F7D0_01DB
loc_F7D0_01C2:
  F7D0:01C2  c45efa         les bx, ptr [bp - 6]
  F7D0:01C5  8bcb           mov cx, bx
  F7D0:01C7  8cc3           mov bx, es
  F7D0:01C9  034efe         add cx, word ptr [bp - 2]
  F7D0:01CC  8bd9           mov bx, cx
  F7D0:01CE  268a07         mov al, byte ptr es:[bx]
  F7D0:01D1  8b5efe         mov bx, word ptr [bp - 2]
  F7D0:01D4  8887d222       mov byte ptr [bx + 0x22d2], al         ; meter_saved_text
  F7D0:01D8  ff46fe         inc word ptr [bp - 2]
loc_F7D0_01DB:
  F7D0:01DB  817efe8006     cmp word ptr [bp - 2], 0x680
  F7D0:01E0  7ce0           jl loc_F7D0_01C2
  F7D0:01E2  b88000         mov ax, 0x80
  F7D0:01E5  50             push ax
  F7D0:01E6  9a480ad9f5     lcall select_bank
  F7D0:01EB  83c404         add sp, 4
  F7D0:01EE  1f             pop ds
  F7D0:01EF  8be5           mov sp, bp
  F7D0:01F1  5d             pop bp
  F7D0:01F2  cb             retf 

; ---------------- meter_restore_text   linear F7EF3
; and back
; called from F7D0:0054
meter_restore_text:
  F7D0:01F3  55             push bp
  F7D0:01F4  8bec           mov bp, sp
  F7D0:01F6  83ec06         sub sp, 6
  F7D0:01F9  1e             push ds
  F7D0:01FA  b84000         mov ax, 0x40
  F7D0:01FD  8ed8           mov ds, ax
  F7D0:01FF  c746fa0000     mov word ptr [bp - 6], 0
  F7D0:0204  c746fc0080     mov word ptr [bp - 4], 0x8000
  F7D0:0209  b89d00         mov ax, 0x9d
  F7D0:020C  50             push ax
  F7D0:020D  9a480ad9f5     lcall select_bank
  F7D0:0212  c746fe0000     mov word ptr [bp - 2], 0
  F7D0:0217  eb19           jmp loc_F7D0_0232
loc_F7D0_0219:
  F7D0:0219  8b5efe         mov bx, word ptr [bp - 2]
  F7D0:021C  8a87d222       mov al, byte ptr [bx + 0x22d2]         ; meter_saved_text
  F7D0:0220  c45efa         les bx, ptr [bp - 6]
  F7D0:0223  8bcb           mov cx, bx
  F7D0:0225  8cc3           mov bx, es
  F7D0:0227  034efe         add cx, word ptr [bp - 2]
  F7D0:022A  8bd9           mov bx, cx
  F7D0:022C  268807         mov byte ptr es:[bx], al
  F7D0:022F  ff46fe         inc word ptr [bp - 2]
loc_F7D0_0232:
  F7D0:0232  817efe8006     cmp word ptr [bp - 2], 0x680
  F7D0:0237  7ce0           jl loc_F7D0_0219
  F7D0:0239  b88000         mov ax, 0x80
  F7D0:023C  50             push ax
  F7D0:023D  9a480ad9f5     lcall select_bank
  F7D0:0242  83c404         add sp, 4
  F7D0:0245  1f             pop ds
  F7D0:0246  8be5           mov sp, bp
  F7D0:0248  5d             pop bp
  F7D0:0249  cb             retf 

; ---------------- bus_queue   linear F7F4A
; into the send ring. Not 0 = no room
; called from F2B8:0DE3, F88E:004D, F893:003A, F897:002B
bus_queue:
  F7F4:000A  55             push bp
  F7F4:000B  8bec           mov bp, sp
  F7F4:000D  83ec04         sub sp, 4
  F7F4:0010  1e             push ds
  F7F4:0011  b84000         mov ax, 0x40
  F7F4:0014  8ed8           mov ds, ax
  F7F4:0016  c646ffff       mov byte ptr [bp - 1], 0xff
  F7F4:001A  a0fc29         mov al, byte ptr [0x29fc]              ; bus_rx_read
  F7F4:001D  3a06872a       cmp al, byte ptr [0x2a87]              ; bus_rx_end
  F7F4:0021  7606           jbe loc_F7F4_0029
  F7F4:0023  2a06872a       sub al, byte ptr [0x2a87]              ; bus_rx_end
  F7F4:0027  eb0a           jmp loc_F7F4_0033
loc_F7F4_0029:
  F7F4:0029  b080           mov al, 0x80
  F7F4:002B  2a06872a       sub al, byte ptr [0x2a87]              ; bus_rx_end
  F7F4:002F  0206fc29       add al, byte ptr [0x29fc]              ; bus_rx_read
loc_F7F4_0033:
  F7F4:0033  8846fe         mov byte ptr [bp - 2], al
  F7F4:0036  807efe00       cmp byte ptr [bp - 2], 0
  F7F4:003A  7504           jne loc_F7F4_0040
  F7F4:003C  c646fe7f       mov byte ptr [bp - 2], 0x7f
loc_F7F4_0040:
  F7F4:0040  807efe02       cmp byte ptr [bp - 2], 2
  F7F4:0044  766b           jbe loc_F7F4_00B1
  F7F4:0046  9a0d00fff7     lcall bus_queue_room
  F7F4:004B  8846fe         mov byte ptr [bp - 2], al
  F7F4:004E  3a4606         cmp al, byte ptr [bp + 6]
  F7F4:0051  7262           jb loc_F7F4_00B5
  F7F4:0053  a05229         mov al, byte ptr [0x2952]              ; bus_tx_write
  F7F4:0056  8846fe         mov byte ptr [bp - 2], al
  F7F4:0059  8ad8           mov bl, al
  F7F4:005B  2aff           sub bh, bh
  F7F4:005D  8a4606         mov al, byte ptr [bp + 6]
  F7F4:0060  88875429       mov byte ptr [bx + 0x2954], al         ; bus_tx_ring
  F7F4:0064  c646fd00       mov byte ptr [bp - 3], 0
  F7F4:0068  eb26           jmp loc_F7F4_0090
loc_F7F4_006A:
  F7F4:006A  fe46fe         inc byte ptr [bp - 2]
  F7F4:006D  807efe80       cmp byte ptr [bp - 2], 0x80
  F7F4:0071  7504           jne loc_F7F4_0077
  F7F4:0073  c646fe00       mov byte ptr [bp - 2], 0
loc_F7F4_0077:
  F7F4:0077  8a46fd         mov al, byte ptr [bp - 3]
  F7F4:007A  2ae4           sub ah, ah
  F7F4:007C  c45e08         les bx, ptr [bp + 8]
  F7F4:007F  03d8           add bx, ax
  F7F4:0081  268a07         mov al, byte ptr es:[bx]
  F7F4:0084  8a5efe         mov bl, byte ptr [bp - 2]
  F7F4:0087  2aff           sub bh, bh
  F7F4:0089  88875429       mov byte ptr [bx + 0x2954], al         ; bus_tx_ring
  F7F4:008D  fe46fd         inc byte ptr [bp - 3]
loc_F7F4_0090:
  F7F4:0090  8a46fd         mov al, byte ptr [bp - 3]
  F7F4:0093  3a4606         cmp al, byte ptr [bp + 6]
  F7F4:0096  72d2           jb loc_F7F4_006A
  F7F4:0098  fe46fe         inc byte ptr [bp - 2]
  F7F4:009B  807efe80       cmp byte ptr [bp - 2], 0x80
  F7F4:009F  7504           jne loc_F7F4_00A5
  F7F4:00A1  c646fe00       mov byte ptr [bp - 2], 0
loc_F7F4_00A5:
  F7F4:00A5  c646ff00       mov byte ptr [bp - 1], 0
  F7F4:00A9  8a46fe         mov al, byte ptr [bp - 2]
  F7F4:00AC  a25229         mov byte ptr [0x2952], al              ; bus_tx_write
  F7F4:00AF  eb04           jmp loc_F7F4_00B5
loc_F7F4_00B1:
  F7F4:00B1  c646ff80       mov byte ptr [bp - 1], 0x80
loc_F7F4_00B5:
  F7F4:00B5  8a46ff         mov al, byte ptr [bp - 1]
  F7F4:00B8  1f             pop ds
  F7F4:00B9  8be5           mov sp, bp
  F7F4:00BB  5d             pop bp
  F7F4:00BC  cb             retf 

; ---------------- bus_queue_room   linear F7FFD
; free bytes in the send ring
; called from F7F4:0046
bus_queue_room:
  F7FF:000D  55             push bp
  F7FF:000E  8bec           mov bp, sp
  F7FF:0010  4c             dec sp
  F7FF:0011  4c             dec sp
  F7FF:0012  1e             push ds
  F7FF:0013  b84000         mov ax, 0x40
  F7FF:0016  8ed8           mov ds, ax
  F7FF:0018  a0f729         mov al, byte ptr [0x29f7]              ; bus_tx_read
  F7FF:001B  3a065229       cmp al, byte ptr [0x2952]              ; bus_tx_write
  F7FF:001F  7606           jbe loc_F7FF_0027
  F7FF:0021  2a065229       sub al, byte ptr [0x2952]              ; bus_tx_write
  F7FF:0025  eb0a           jmp loc_F7FF_0031
loc_F7FF_0027:
  F7FF:0027  b080           mov al, 0x80
  F7FF:0029  2a065229       sub al, byte ptr [0x2952]              ; bus_tx_write
  F7FF:002D  0206f729       add al, byte ptr [0x29f7]              ; bus_tx_read
loc_F7FF_0031:
  F7FF:0031  8846ff         mov byte ptr [bp - 1], al
  F7FF:0034  807eff00       cmp byte ptr [bp - 1], 0
  F7FF:0038  7504           jne loc_F7FF_003E
  F7FF:003A  c646ff80       mov byte ptr [bp - 1], 0x80
loc_F7FF_003E:
  F7FF:003E  807eff02       cmp byte ptr [bp - 1], 2
  F7FF:0042  7206           jb loc_F7FF_004A
  F7FF:0044  8046fffe       add byte ptr [bp - 1], 0xfe
  F7FF:0048  eb04           jmp loc_F7FF_004E
loc_F7FF_004A:
  F7FF:004A  c646ff00       mov byte ptr [bp - 1], 0
loc_F7FF_004E:
  F7FF:004E  8a46ff         mov al, byte ptr [bp - 1]
  F7FF:0051  1f             pop ds
  F7FF:0052  8be5           mov sp, bp
  F7FF:0054  5d             pop bp
  F7FF:0055  cb             retf 

; ---------------- isr_F9_bus_send   linear F8046
; RS485 byte sent, or its time is over
; called from nowhere directly
isr_F9_bus_send:
  F7FF:0056  55             push bp
  F7FF:0057  8bec           mov bp, sp
  F7FF:0059  4c             dec sp
  F7FF:005A  4c             dec sp
  F7FF:005B  50             push ax
  F7FF:005C  53             push bx
  F7FF:005D  52             push dx
  F7FF:005E  1e             push ds
  F7FF:005F  b84000         mov ax, 0x40
  F7FF:0062  8ed8           mov ds, ax
  F7FF:0064  c646ff00       mov byte ptr [bp - 1], 0
  F7FF:0068  ba16f8         mov dx, 0xf816
  F7FF:006B  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:006C  0c02           or al, 2
  F7FF:006E  ba16f8         mov dx, 0xf816
  F7FF:0071  ee             out dx, al                             ; port F816 v50_serial_mask
  F7FF:0072  803ed42900     cmp byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:0077  7503           jne loc_F7FF_007C
  F7FF:0079  e9c300         jmp loc_F7FF_013F
loc_F7FF_007C:
  F7FF:007C  2bc0           sub ax, ax
  F7FF:007E  ba0202         mov dx, 0x202
  F7FF:0081  ee             out dx, al                             ; port 0202 rs485_driver = 00
  F7FF:0082  b83500         mov ax, 0x35
  F7FF:0085  ba12f8         mov dx, 0xf812
  F7FF:0088  ee             out dx, al                             ; port F812 v50_serial_command = 35
  F7FF:0089  fe0efd29       dec byte ptr [0x29fd]                  ; bus_state_ticks
  F7FF:008D  803efd2900     cmp byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:0092  7403           je loc_F7FF_0097
  F7FF:0094  e93103         jmp loc_F7FF_03C8
loc_F7FF_0097:
  F7FF:0097  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:009C  803e882af0     cmp byte ptr [0x2a88], 0xf0            ; bus_state
  F7FF:00A1  750d           jne loc_F7FF_00B0
  F7FF:00A3  a0f629         mov al, byte ptr [0x29f6]              ; bus_tx_next
  F7FF:00A6  a2f729         mov byte ptr [0x29f7], al              ; bus_tx_read
loc_F7FF_00A9:
  F7FF:00A9  c606882afc     mov byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:00AE  eb7c           jmp loc_F7FF_012C
loc_F7FF_00B0:
  F7FF:00B0  803e882afe     cmp byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:00B5  7507           jne loc_F7FF_00BE
  F7FF:00B7  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:00BC  eb6e           jmp loc_F7FF_012C
loc_F7FF_00BE:
  F7FF:00BE  803e882af3     cmp byte ptr [0x2a88], 0xf3            ; bus_state
  F7FF:00C3  7523           jne loc_F7FF_00E8
  F7FF:00C5  803efe2900     cmp byte ptr [0x29fe], 0               ; bus_repeat_wait
  F7FF:00CA  7460           je loc_F7FF_012C
  F7FF:00CC  fe06802a       inc byte ptr [0x2a80]                  ; bus_retry
  F7FF:00D0  803e802a03     cmp byte ptr [0x2a80], 3               ; bus_retry
  F7FF:00D5  76d2           jbe loc_F7FF_00A9
  F7FF:00D7  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:00DC  c606fe2900     mov byte ptr [0x29fe], 0               ; bus_repeat_wait
  F7FF:00E1  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
  F7FF:00E6  eb44           jmp loc_F7FF_012C
loc_F7FF_00E8:
  F7FF:00E8  803e882afb     cmp byte ptr [0x2a88], 0xfb            ; bus_state
  F7FF:00ED  7524           jne loc_F7FF_0113
  F7FF:00EF  803e852a5f     cmp byte ptr [0x2a85], 0x5f            ; bus_node_now
  F7FF:00F4  7616           jbe loc_F7FF_010C
  F7FF:00F6  c606882afe     mov byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:00FB  c606852a00     mov byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:0100  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
  F7FF:0105  c606f82900     mov byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:010A  eb20           jmp loc_F7FF_012C
loc_F7FF_010C:
  F7FF:010C  803e852a00     cmp byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:0111  7519           jne loc_F7FF_012C
loc_F7FF_0113:
  F7FF:0113  c606842aff     mov byte ptr [0x2a84], 0xff            ; bus_node_asked
  F7FF:0118  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:011D  c606852a00     mov byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:0122  c606f82900     mov byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:0127  c606f62900     mov byte ptr [0x29f6], 0               ; bus_tx_next
loc_F7FF_012C:
  F7FF:012C  c606862aff     mov byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:0131  a0872a         mov al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:0134  a2832a         mov byte ptr [0x2a83], al              ; bus_rx_position
  F7FF:0137  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:013C  e98902         jmp loc_F7FF_03C8
loc_F7FF_013F:
  F7FF:013F  803efd2900     cmp byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:0144  7513           jne loc_F7FF_0159
  F7FF:0146  b83100         mov ax, 0x31
  F7FF:0149  ba12f8         mov dx, 0xf812
  F7FF:014C  ee             out dx, al                             ; port F812 v50_serial_command = 31
  F7FF:014D  c606532900     mov byte ptr [0x2953], 0               ; bus_tx_step
loc_F7FF_0152:
  F7FF:0152  fe06fd29       inc byte ptr [0x29fd]                  ; bus_state_ticks
  F7FF:0156  e96f02         jmp loc_F7FF_03C8
loc_F7FF_0159:
  F7FF:0159  803efd2901     cmp byte ptr [0x29fd], 1               ; bus_state_ticks
  F7FF:015E  7703           ja loc_F7FF_0163
  F7FF:0160  e98201         jmp loc_F7FF_02E5
loc_F7FF_0163:
  F7FF:0163  803efd2902     cmp byte ptr [0x29fd], 2               ; bus_state_ticks
  F7FF:0168  7603           jbe loc_F7FF_016D
  F7FF:016A  e97801         jmp loc_F7FF_02E5
loc_F7FF_016D:
  F7FF:016D  b80100         mov ax, 1
  F7FF:0170  ba0202         mov dx, 0x202
  F7FF:0173  ee             out dx, al                             ; port 0202 rs485_driver = 01
  F7FF:0174  803e882afe     cmp byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:0179  7551           jne loc_F7FF_01CC
  F7FF:017B  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:017F  2aff           sub bh, bh
  F7FF:0181  8a87d629       mov al, byte ptr [bx + 0x29d6]         ; bus_nodes
  F7FF:0185  8846ff         mov byte ptr [bp - 1], al
  F7FF:0188  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:018C  2aff           sub bh, bh
  F7FF:018E  8a87d629       mov al, byte ptr [bx + 0x29d6]         ; bus_nodes
  F7FF:0192  a2842a         mov byte ptr [0x2a84], al              ; bus_node_asked
  F7FF:0195  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:0199  2aff           sub bh, bh
  F7FF:019B  80bfd62900     cmp byte ptr [bx + 0x29d6], 0          ; bus_nodes
  F7FF:01A0  7515           jne loc_F7FF_01B7
  F7FF:01A2  c646fffe       mov byte ptr [bp - 1], 0xfe
  F7FF:01A6  c606882afc     mov byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:01AB  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:01B0  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
  F7FF:01B5  eb9b           jmp loc_F7FF_0152
loc_F7FF_01B7:
  F7FF:01B7  803e532900     cmp byte ptr [0x2953], 0               ; bus_tx_step
  F7FF:01BC  7508           jne loc_F7FF_01C6
  F7FF:01BE  fe0efd29       dec byte ptr [0x29fd]                  ; bus_state_ticks
loc_F7FF_01C2:
  F7FF:01C2  fe06f829       inc byte ptr [0x29f8]                  ; bus_tx_length
loc_F7FF_01C6:
  F7FF:01C6  fe065329       inc byte ptr [0x2953]                  ; bus_tx_step
  F7FF:01CA  eb86           jmp loc_F7FF_0152
loc_F7FF_01CC:
  F7FF:01CC  803e882afb     cmp byte ptr [0x2a88], 0xfb            ; bus_state
  F7FF:01D1  7546           jne loc_F7FF_0219
  F7FF:01D3  803e532900     cmp byte ptr [0x2953], 0               ; bus_tx_step
  F7FF:01D8  750a           jne loc_F7FF_01E4
  F7FF:01DA  fe0efd29       dec byte ptr [0x29fd]                  ; bus_state_ticks
  F7FF:01DE  c646fffb       mov byte ptr [bp - 1], 0xfb
  F7FF:01E2  ebe2           jmp loc_F7FF_01C6
loc_F7FF_01E4:
  F7FF:01E4  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:01E8  2aff           sub bh, bh
  F7FF:01EA  80bfd62900     cmp byte ptr [bx + 0x29d6], 0          ; bus_nodes
  F7FF:01EF  7519           jne loc_F7FF_020A
  F7FF:01F1  a0852a         mov al, byte ptr [0x2a85]              ; bus_node_now
  F7FF:01F4  0421           add al, 0x21
  F7FF:01F6  8846ff         mov byte ptr [bp - 1], al
  F7FF:01F9  fe06852a       inc byte ptr [0x2a85]                  ; bus_node_now
  F7FF:01FD  803e852a5f     cmp byte ptr [0x2a85], 0x5f            ; bus_node_now
  F7FF:0202  76c2           jbe loc_F7FF_01C6
  F7FF:0204  c646fffd       mov byte ptr [bp - 1], 0xfd
  F7FF:0208  ebbc           jmp loc_F7FF_01C6
loc_F7FF_020A:
  F7FF:020A  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:020E  2aff           sub bh, bh
  F7FF:0210  8a87d629       mov al, byte ptr [bx + 0x29d6]         ; bus_nodes
  F7FF:0214  8846ff         mov byte ptr [bp - 1], al
  F7FF:0217  eba9           jmp loc_F7FF_01C2
loc_F7FF_0219:
  F7FF:0219  803e882afd     cmp byte ptr [0x2a88], 0xfd            ; bus_state
  F7FF:021E  7407           je loc_F7FF_0227
  F7FF:0220  803e882af5     cmp byte ptr [0x2a88], 0xf5            ; bus_state
  F7FF:0225  7509           jne loc_F7FF_0230
loc_F7FF_0227:
  F7FF:0227  a0822a         mov al, byte ptr [0x2a82]              ; bus_own_address
loc_F7FF_022A:
  F7FF:022A  8846ff         mov byte ptr [bp - 1], al
  F7FF:022D  e922ff         jmp loc_F7FF_0152
loc_F7FF_0230:
  F7FF:0230  803e882afa     cmp byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:0235  7507           jne loc_F7FF_023E
  F7FF:0237  c646fffa       mov byte ptr [bp - 1], 0xfa
  F7FF:023B  e914ff         jmp loc_F7FF_0152
loc_F7FF_023E:
  F7FF:023E  803e882afc     cmp byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:0243  7505           jne loc_F7FF_024A
  F7FF:0245  a0852a         mov al, byte ptr [0x2a85]              ; bus_node_now
  F7FF:0248  ebe0           jmp loc_F7FF_022A
loc_F7FF_024A:
  F7FF:024A  803e882af1     cmp byte ptr [0x2a88], 0xf1            ; bus_state
  F7FF:024F  7403           je loc_F7FF_0254
  F7FF:0251  e98000         jmp loc_F7FF_02D4
loc_F7FF_0254:
  F7FF:0254  fe0efd29       dec byte ptr [0x29fd]                  ; bus_state_ticks
  F7FF:0258  803e532900     cmp byte ptr [0x2953], 0               ; bus_tx_step
  F7FF:025D  7506           jne loc_F7FF_0265
  F7FF:025F  c646fff1       mov byte ptr [bp - 1], 0xf1
  F7FF:0263  eb64           jmp loc_F7FF_02C9
loc_F7FF_0265:
  F7FF:0265  803e532901     cmp byte ptr [0x2953], 1               ; bus_tx_step
  F7FF:026A  751c           jne loc_F7FF_0288
  F7FF:026C  8a1ef729       mov bl, byte ptr [0x29f7]              ; bus_tx_read
  F7FF:0270  2aff           sub bh, bh
  F7FF:0272  8a875429       mov al, byte ptr [bx + 0x2954]         ; bus_tx_ring
  F7FF:0276  40             inc ax
  F7FF:0277  40             inc ax
  F7FF:0278  a2f829         mov byte ptr [0x29f8], al              ; bus_tx_length
  F7FF:027B  a0f729         mov al, byte ptr [0x29f7]              ; bus_tx_read
  F7FF:027E  a2f629         mov byte ptr [0x29f6], al              ; bus_tx_next
  F7FF:0281  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:0286  eb41           jmp loc_F7FF_02C9
loc_F7FF_0288:
  F7FF:0288  803ef82900     cmp byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:028D  742d           je loc_F7FF_02BC
  F7FF:028F  8a1ef629       mov bl, byte ptr [0x29f6]              ; bus_tx_next
  F7FF:0293  2aff           sub bh, bh
  F7FF:0295  8a875429       mov al, byte ptr [bx + 0x2954]         ; bus_tx_ring
  F7FF:0299  0006812a       add byte ptr [0x2a81], al              ; bus_checksum
  F7FF:029D  8a1ef629       mov bl, byte ptr [0x29f6]              ; bus_tx_next
  F7FF:02A1  2aff           sub bh, bh
  F7FF:02A3  8a875429       mov al, byte ptr [bx + 0x2954]         ; bus_tx_ring
  F7FF:02A7  8846ff         mov byte ptr [bp - 1], al
  F7FF:02AA  fe06f629       inc byte ptr [0x29f6]                  ; bus_tx_next
  F7FF:02AE  803ef62980     cmp byte ptr [0x29f6], 0x80            ; bus_tx_next
  F7FF:02B3  7214           jb loc_F7FF_02C9
  F7FF:02B5  c606f62900     mov byte ptr [0x29f6], 0               ; bus_tx_next
  F7FF:02BA  eb0d           jmp loc_F7FF_02C9
loc_F7FF_02BC:
  F7FF:02BC  2ac0           sub al, al
  F7FF:02BE  2a06812a       sub al, byte ptr [0x2a81]              ; bus_checksum
  F7FF:02C2  8846ff         mov byte ptr [bp - 1], al
  F7FF:02C5  fe06fd29       inc byte ptr [0x29fd]                  ; bus_state_ticks
loc_F7FF_02C9:
  F7FF:02C9  fe065329       inc byte ptr [0x2953]                  ; bus_tx_step
  F7FF:02CD  fe0ef829       dec byte ptr [0x29f8]                  ; bus_tx_length
  F7FF:02D1  e97efe         jmp loc_F7FF_0152
loc_F7FF_02D4:
  F7FF:02D4  803e882af9     cmp byte ptr [0x2a88], 0xf9            ; bus_state
  F7FF:02D9  7403           je loc_F7FF_02DE
  F7FF:02DB  e974fe         jmp loc_F7FF_0152
loc_F7FF_02DE:
  F7FF:02DE  c646fff9       mov byte ptr [bp - 1], 0xf9
  F7FF:02E2  e96dfe         jmp loc_F7FF_0152
loc_F7FF_02E5:
  F7FF:02E5  fe06fd29       inc byte ptr [0x29fd]                  ; bus_state_ticks
  F7FF:02E9  803efd2904     cmp byte ptr [0x29fd], 4               ; bus_state_ticks
  F7FF:02EE  7703           ja loc_F7FF_02F3
  F7FF:02F0  e9d500         jmp loc_F7FF_03C8
loc_F7FF_02F3:
  F7FF:02F3  2bc0           sub ax, ax
  F7FF:02F5  ba0202         mov dx, 0x202
  F7FF:02F8  ee             out dx, al                             ; port 0202 rs485_driver = 00
  F7FF:02F9  803e882afa     cmp byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:02FE  755c           jne loc_F7FF_035C
  F7FF:0300  803e822a20     cmp byte ptr [0x2a82], 0x20            ; bus_own_address
  F7FF:0305  753b           jne loc_F7FF_0342
  F7FF:0307  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:030C  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:0311  803e802a00     cmp byte ptr [0x2a80], 0               ; bus_retry
  F7FF:0316  750c           jne loc_F7FF_0324
  F7FF:0318  c606882afb     mov byte ptr [0x2a88], 0xfb            ; bus_state
  F7FF:031D  c606f82901     mov byte ptr [0x29f8], 1               ; bus_tx_length
  F7FF:0322  eb28           jmp loc_F7FF_034C
loc_F7FF_0324:
  F7FF:0324  fe06802a       inc byte ptr [0x2a80]                  ; bus_retry
  F7FF:0328  803e802a0a     cmp byte ptr [0x2a80], 0xa             ; bus_retry
  F7FF:032D  7607           jbe loc_F7FF_0336
  F7FF:032F  c606802a00     mov byte ptr [0x2a80], 0               ; bus_retry
  F7FF:0334  eb16           jmp loc_F7FF_034C
loc_F7FF_0336:
  F7FF:0336  c606882afe     mov byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:033B  c606f82900     mov byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:0340  eb0a           jmp loc_F7FF_034C
loc_F7FF_0342:
  F7FF:0342  c606d42901     mov byte ptr [0x29d4], 1               ; bus_timer_on
  F7FF:0347  c606fd2965     mov byte ptr [0x29fd], 0x65            ; bus_state_ticks
loc_F7FF_034C:
  F7FF:034C  c606852a00     mov byte ptr [0x2a85], 0               ; bus_node_now
loc_F7FF_0351:
  F7FF:0351  ba16f8         mov dx, 0xf816
  F7FF:0354  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:0355  24fd           and al, 0xfd
  F7FF:0357  ba16f8         mov dx, 0xf816
  F7FF:035A  eb63           jmp loc_F7FF_03BF
loc_F7FF_035C:
  F7FF:035C  803e882afb     cmp byte ptr [0x2a88], 0xfb            ; bus_state
  F7FF:0361  750c           jne loc_F7FF_036F
  F7FF:0363  c606fd290b     mov byte ptr [0x29fd], 0xb             ; bus_state_ticks
loc_F7FF_0368:
  F7FF:0368  c606d42901     mov byte ptr [0x29d4], 1               ; bus_timer_on
  F7FF:036D  ebe2           jmp loc_F7FF_0351
loc_F7FF_036F:
  F7FF:036F  803e882afe     cmp byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:0374  7507           jne loc_F7FF_037D
  F7FF:0376  c606fd2933     mov byte ptr [0x29fd], 0x33            ; bus_state_ticks
  F7FF:037B  ebeb           jmp loc_F7FF_0368
loc_F7FF_037D:
  F7FF:037D  803e882afc     cmp byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:0382  7516           jne loc_F7FF_039A
  F7FF:0384  c606882af3     mov byte ptr [0x2a88], 0xf3            ; bus_state
  F7FF:0389  c606d42901     mov byte ptr [0x29d4], 1               ; bus_timer_on
  F7FF:038E  c606fe2901     mov byte ptr [0x29fe], 1               ; bus_repeat_wait
  F7FF:0393  c606fd291f     mov byte ptr [0x29fd], 0x1f            ; bus_state_ticks
  F7FF:0398  ebb7           jmp loc_F7FF_0351
loc_F7FF_039A:
  F7FF:039A  803e882af1     cmp byte ptr [0x2a88], 0xf1            ; bus_state
  F7FF:039F  750c           jne loc_F7FF_03AD
  F7FF:03A1  c606fd290b     mov byte ptr [0x29fd], 0xb             ; bus_state_ticks
  F7FF:03A6  c606882af0     mov byte ptr [0x2a88], 0xf0            ; bus_state
  F7FF:03AB  ebbb           jmp loc_F7FF_0368
loc_F7FF_03AD:
  F7FF:03AD  803e882af9     cmp byte ptr [0x2a88], 0xf9            ; bus_state
  F7FF:03B2  7505           jne loc_F7FF_03B9
  F7FF:03B4  c606882af3     mov byte ptr [0x2a88], 0xf3            ; bus_state
loc_F7FF_03B9:
  F7FF:03B9  b83500         mov ax, 0x35
  F7FF:03BC  ba12f8         mov dx, 0xf812
loc_F7FF_03BF:
  F7FF:03BF  ee             out dx, al                             ; port ?
  F7FF:03C0  8a46ff         mov al, byte ptr [bp - 1]
  F7FF:03C3  ba10f8         mov dx, 0xf810
  F7FF:03C6  eb10           jmp loc_F7FF_03D8
loc_F7FF_03C8:
  F7FF:03C8  8a46ff         mov al, byte ptr [bp - 1]
  F7FF:03CB  ba10f8         mov dx, 0xf810
  F7FF:03CE  ee             out dx, al                             ; port F810 v50_serial_data
  F7FF:03CF  ba16f8         mov dx, 0xf816
  F7FF:03D2  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:03D3  24fd           and al, 0xfd
  F7FF:03D5  ba16f8         mov dx, 0xf816
loc_F7FF_03D8:
  F7FF:03D8  ee             out dx, al                             ; port F816 v50_serial_mask
  F7FF:03D9  fa             cli 
  F7FF:03DA  b82600         mov ax, 0x26
  F7FF:03DD  ba00f8         mov dx, 0xf800
  F7FF:03E0  ee             out dx, al                             ; port F800 v50_interrupt_control = 26
  F7FF:03E1  fb             sti 
  F7FF:03E2  1f             pop ds
  F7FF:03E3  5a             pop dx
  F7FF:03E4  5b             pop bx
  F7FF:03E5  58             pop ax
  F7FF:03E6  8be5           mov sp, bp
  F7FF:03E8  5d             pop bp
  F7FF:03E9  cf             iret 

; ---------------- isr_FE_bus_receive   linear F83DA
; RS485 byte received: token, messages, search for boards
; called from nowhere directly
isr_FE_bus_receive:
  F7FF:03EA  55             push bp
  F7FF:03EB  8bec           mov bp, sp
  F7FF:03ED  50             push ax
  F7FF:03EE  53             push bx
  F7FF:03EF  51             push cx
  F7FF:03F0  52             push dx
  F7FF:03F1  1e             push ds
  F7FF:03F2  b84000         mov ax, 0x40
  F7FF:03F5  8ed8           mov ds, ax
  F7FF:03F7  ba10f8         mov dx, 0xf810
  F7FF:03FA  ec             in al, dx                              ; port F810 v50_serial_data
  F7FF:03FB  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:03FF  2aff           sub bh, bh
  F7FF:0401  8887002a       mov byte ptr [bx + 0x2a00], al         ; bus_rx_ring
  F7FF:0405  ba12f8         mov dx, 0xf812
  F7FF:0408  ec             in al, dx                              ; port F812 v50_serial_command
  F7FF:0409  a838           test al, 0x38
  F7FF:040B  742e           je loc_F7FF_043B
  F7FF:040D  b83500         mov ax, 0x35
  F7FF:0410  ba12f8         mov dx, 0xf812
  F7FF:0413  ee             out dx, al                             ; port F812 v50_serial_command = 35
  F7FF:0414  a0872a         mov al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:0417  a2832a         mov byte ptr [0x2a83], al              ; bus_rx_position
  F7FF:041A  803e882af0     cmp byte ptr [0x2a88], 0xf0            ; bus_state
  F7FF:041F  750f           jne loc_F7FF_0430
  F7FF:0421  c606882af1     mov byte ptr [0x2a88], 0xf1            ; bus_state
  F7FF:0426  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:042B  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
loc_F7FF_0430:
  F7FF:0430  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0434  2aff           sub bh, bh
  F7FF:0436  c687002a00     mov byte ptr [bx + 0x2a00], 0          ; bus_rx_ring
loc_F7FF_043B:
  F7FF:043B  b82600         mov ax, 0x26
  F7FF:043E  ba00f8         mov dx, 0xf800
  F7FF:0441  ee             out dx, al                             ; port F800 v50_interrupt_control = 26
  F7FF:0442  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0446  2aff           sub bh, bh
  F7FF:0448  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:044C  0006812a       add byte ptr [0x2a81], al              ; bus_checksum
  F7FF:0450  803ed42900     cmp byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:0455  7404           je loc_F7FF_045B
  F7FF:0457  fe06fd29       inc byte ptr [0x29fd]                  ; bus_state_ticks
loc_F7FF_045B:
  F7FF:045B  a0832a         mov al, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:045E  3a06872a       cmp al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:0462  7403           je loc_F7FF_0467
  F7FF:0464  e99903         jmp loc_F7FF_0800
loc_F7FF_0467:
  F7FF:0467  803e862aff     cmp byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:046C  7403           je loc_F7FF_0471
  F7FF:046E  e98f03         jmp loc_F7FF_0800
loc_F7FF_0471:
  F7FF:0471  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0475  2aff           sub bh, bh
  F7FF:0477  80bf002a00     cmp byte ptr [bx + 0x2a00], 0          ; bus_rx_ring
  F7FF:047C  7503           jne loc_F7FF_0481
  F7FF:047E  e97f03         jmp loc_F7FF_0800
loc_F7FF_0481:
  F7FF:0481  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:0486  c606fd2933     mov byte ptr [0x29fd], 0x33            ; bus_state_ticks
  F7FF:048B  c606d42901     mov byte ptr [0x29d4], 1               ; bus_timer_on
  F7FF:0490  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0494  2aff           sub bh, bh
  F7FF:0496  80bf002afa     cmp byte ptr [bx + 0x2a00], 0xfa       ; bus_rx_ring
  F7FF:049B  7556           jne loc_F7FF_04F3
  F7FF:049D  803e882af4     cmp byte ptr [0x2a88], 0xf4            ; bus_state
  F7FF:04A2  744f           je loc_F7FF_04F3
  F7FF:04A4  c606852a00     mov byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:04A9  c606f82900     mov byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:04AE  c606f62900     mov byte ptr [0x29f6], 0               ; bus_tx_next
  F7FF:04B3  803e822a20     cmp byte ptr [0x2a82], 0x20            ; bus_own_address
  F7FF:04B8  7522           jne loc_F7FF_04DC
  F7FF:04BA  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:04BF  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:04C4  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
loc_F7FF_04C9:
  F7FF:04C9  2bc0           sub ax, ax
  F7FF:04CB  ba10f8         mov dx, 0xf810
  F7FF:04CE  ee             out dx, al                             ; port F810 v50_serial_data = 00
  F7FF:04CF  ba16f8         mov dx, 0xf816
  F7FF:04D2  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:04D3  24fd           and al, 0xfd
  F7FF:04D5  ba16f8         mov dx, 0xf816
  F7FF:04D8  ee             out dx, al                             ; port F816 v50_serial_mask
  F7FF:04D9  e92403         jmp loc_F7FF_0800
loc_F7FF_04DC:
  F7FF:04DC  803e802a00     cmp byte ptr [0x2a80], 0               ; bus_retry
  F7FF:04E1  7508           jne loc_F7FF_04EB
  F7FF:04E3  c606882af5     mov byte ptr [0x2a88], 0xf5            ; bus_state
  F7FF:04E8  e91503         jmp loc_F7FF_0800
loc_F7FF_04EB:
  F7FF:04EB  c606882afd     mov byte ptr [0x2a88], 0xfd            ; bus_state
  F7FF:04F0  e90d03         jmp loc_F7FF_0800
loc_F7FF_04F3:
  F7FF:04F3  803e882af3     cmp byte ptr [0x2a88], 0xf3            ; bus_state
  F7FF:04F8  7576           jne loc_F7FF_0570
  F7FF:04FA  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:04FE  2aff           sub bh, bh
  F7FF:0500  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:0504  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:0508  752b           jne loc_F7FF_0535
  F7FF:050A  a0f729         mov al, byte ptr [0x29f7]              ; bus_tx_read
  F7FF:050D  3a065229       cmp al, byte ptr [0x2952]              ; bus_tx_write
  F7FF:0511  7507           jne loc_F7FF_051A
  F7FF:0513  c606882afc     mov byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:0518  eb05           jmp loc_F7FF_051F
loc_F7FF_051A:
  F7FF:051A  c606882af1     mov byte ptr [0x2a88], 0xf1            ; bus_state
loc_F7FF_051F:
  F7FF:051F  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:0524  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:0529  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
  F7FF:052E  c606fe2900     mov byte ptr [0x29fe], 0               ; bus_repeat_wait
  F7FF:0533  eb94           jmp loc_F7FF_04C9
loc_F7FF_0535:
  F7FF:0535  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0539  2aff           sub bh, bh
  F7FF:053B  80bf002af1     cmp byte ptr [bx + 0x2a00], 0xf1       ; bus_rx_ring
  F7FF:0540  7512           jne loc_F7FF_0554
  F7FF:0542  c606882af4     mov byte ptr [0x2a88], 0xf4            ; bus_state
  F7FF:0547  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
loc_F7FF_054C:
  F7FF:054C  c606fe2900     mov byte ptr [0x29fe], 0               ; bus_repeat_wait
  F7FF:0551  e9ac02         jmp loc_F7FF_0800
loc_F7FF_0554:
  F7FF:0554  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0558  2aff           sub bh, bh
  F7FF:055A  80bf002a7f     cmp byte ptr [bx + 0x2a00], 0x7f       ; bus_rx_ring
  F7FF:055F  76eb           jbe loc_F7FF_054C
  F7FF:0561  803efe2900     cmp byte ptr [0x29fe], 0               ; bus_repeat_wait
  F7FF:0566  74e4           je loc_F7FF_054C
  F7FF:0568  c606fd2901     mov byte ptr [0x29fd], 1               ; bus_state_ticks
  F7FF:056D  e99002         jmp loc_F7FF_0800
loc_F7FF_0570:
  F7FF:0570  803e882afd     cmp byte ptr [0x2a88], 0xfd            ; bus_state
  F7FF:0575  7560           jne loc_F7FF_05D7
  F7FF:0577  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:057B  2aff           sub bh, bh
  F7FF:057D  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:0581  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:0585  751f           jne loc_F7FF_05A6
  F7FF:0587  a0f629         mov al, byte ptr [0x29f6]              ; bus_tx_next
  F7FF:058A  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:058E  7503           jne loc_F7FF_0593
  F7FF:0590  e96d02         jmp loc_F7FF_0800
loc_F7FF_0593:
  F7FF:0593  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:0598  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:059D  a0822a         mov al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:05A0  a2f629         mov byte ptr [0x29f6], al              ; bus_tx_next
  F7FF:05A3  e923ff         jmp loc_F7FF_04C9
loc_F7FF_05A6:
  F7FF:05A6  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:05AA  2aff           sub bh, bh
  F7FF:05AC  80bf002afe     cmp byte ptr [bx + 0x2a00], 0xfe       ; bus_rx_ring
  F7FF:05B1  7508           jne loc_F7FF_05BB
loc_F7FF_05B3:
  F7FF:05B3  c606882af3     mov byte ptr [0x2a88], 0xf3            ; bus_state
  F7FF:05B8  e94502         jmp loc_F7FF_0800
loc_F7FF_05BB:
  F7FF:05BB  a0f629         mov al, byte ptr [0x29f6]              ; bus_tx_next
  F7FF:05BE  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:05C2  7503           jne loc_F7FF_05C7
  F7FF:05C4  e93902         jmp loc_F7FF_0800
loc_F7FF_05C7:
  F7FF:05C7  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:05CB  2aff           sub bh, bh
  F7FF:05CD  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:05D1  a2852a         mov byte ptr [0x2a85], al              ; bus_node_now
  F7FF:05D4  e92902         jmp loc_F7FF_0800
loc_F7FF_05D7:
  F7FF:05D7  803e882af5     cmp byte ptr [0x2a88], 0xf5            ; bus_state
  F7FF:05DC  7573           jne loc_F7FF_0651
  F7FF:05DE  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:05E2  2aff           sub bh, bh
  F7FF:05E4  80bf002afb     cmp byte ptr [bx + 0x2a00], 0xfb       ; bus_rx_ring
  F7FF:05E9  750e           jne loc_F7FF_05F9
  F7FF:05EB  803ef829fd     cmp byte ptr [0x29f8], 0xfd            ; bus_tx_length
  F7FF:05F0  7407           je loc_F7FF_05F9
  F7FF:05F2  c606f829fb     mov byte ptr [0x29f8], 0xfb            ; bus_tx_length
  F7FF:05F7  eb3b           jmp loc_F7FF_0634
loc_F7FF_05F9:
  F7FF:05F9  803ef829fb     cmp byte ptr [0x29f8], 0xfb            ; bus_tx_length
  F7FF:05FE  7534           jne loc_F7FF_0634
  F7FF:0600  c606f82900     mov byte ptr [0x29f8], 0               ; bus_tx_length
  F7FF:0605  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0609  2aff           sub bh, bh
  F7FF:060B  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:060F  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:0613  751f           jne loc_F7FF_0634
  F7FF:0615  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:061A  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:061F  c606f829fd     mov byte ptr [0x29f8], 0xfd            ; bus_tx_length
  F7FF:0624  2bc0           sub ax, ax
  F7FF:0626  ba10f8         mov dx, 0xf810
  F7FF:0629  ee             out dx, al                             ; port F810 v50_serial_data = 00
  F7FF:062A  ba16f8         mov dx, 0xf816
  F7FF:062D  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:062E  24fd           and al, 0xfd
  F7FF:0630  ba16f8         mov dx, 0xf816
  F7FF:0633  ee             out dx, al                             ; port F816 v50_serial_mask
loc_F7FF_0634:
  F7FF:0634  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0638  2aff           sub bh, bh
  F7FF:063A  80bf002afd     cmp byte ptr [bx + 0x2a00], 0xfd       ; bus_rx_ring
  F7FF:063F  7403           je loc_F7FF_0644
  F7FF:0641  e9bc01         jmp loc_F7FF_0800
loc_F7FF_0644:
  F7FF:0644  c606882afd     mov byte ptr [0x2a88], 0xfd            ; bus_state
  F7FF:0649  c606802a01     mov byte ptr [0x2a80], 1               ; bus_retry
  F7FF:064E  e9af01         jmp loc_F7FF_0800
loc_F7FF_0651:
  F7FF:0651  803e882afb     cmp byte ptr [0x2a88], 0xfb            ; bus_state
  F7FF:0656  756d           jne loc_F7FF_06C5
  F7FF:0658  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:065D  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:0662  803e852a00     cmp byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:0667  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:066B  7443           je loc_F7FF_06B0
  F7FF:066D  2aff           sub bh, bh
  F7FF:066F  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:0673  2ae4           sub ah, ah
  F7FF:0675  8a0e852a       mov cl, byte ptr [0x2a85]              ; bus_node_now
  F7FF:0679  2aed           sub ch, ch
  F7FF:067B  83c120         add cx, 0x20
  F7FF:067E  3bc1           cmp ax, cx
  F7FF:0680  7526           jne loc_F7FF_06A8
  F7FF:0682  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0686  2aff           sub bh, bh
  F7FF:0688  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:068C  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:0690  2aff           sub bh, bh
  F7FF:0692  8887d629       mov byte ptr [bx + 0x29d6], al         ; bus_nodes
  F7FF:0696  fe06f829       inc byte ptr [0x29f8]                  ; bus_tx_length
  F7FF:069A  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:069E  2aff           sub bh, bh
  F7FF:06A0  c687d62900     mov byte ptr [bx + 0x29d6], 0          ; bus_nodes
  F7FF:06A5  e95801         jmp loc_F7FF_0800
loc_F7FF_06A8:
  F7FF:06A8  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:06AD  e95001         jmp loc_F7FF_0800
loc_F7FF_06B0:
  F7FF:06B0  2aff           sub bh, bh
  F7FF:06B2  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:06B6  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:06BA  2aff           sub bh, bh
  F7FF:06BC  3887d529       cmp byte ptr [bx + 0x29d5], al         ; bus_nodes_before
  F7FF:06C0  75e6           jne loc_F7FF_06A8
  F7FF:06C2  e93b01         jmp loc_F7FF_0800
loc_F7FF_06C5:
  F7FF:06C5  803e882af0     cmp byte ptr [0x2a88], 0xf0            ; bus_state
  F7FF:06CA  7512           jne loc_F7FF_06DE
  F7FF:06CC  c606882af1     mov byte ptr [0x2a88], 0xf1            ; bus_state
  F7FF:06D1  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:06D6  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:06DB  e92201         jmp loc_F7FF_0800
loc_F7FF_06DE:
  F7FF:06DE  803e882af4     cmp byte ptr [0x2a88], 0xf4            ; bus_state
  F7FF:06E3  752c           jne loc_F7FF_0711
  F7FF:06E5  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:06E9  2aff           sub bh, bh
  F7FF:06EB  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:06EF  40             inc ax
  F7FF:06F0  a2fa29         mov byte ptr [0x29fa], al              ; bus_rx_left
  F7FF:06F3  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:06F7  2aff           sub bh, bh
  F7FF:06F9  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:06FD  a2862a         mov byte ptr [0x2a86], al              ; bus_rx_length
  F7FF:0700  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0704  2aff           sub bh, bh
  F7FF:0706  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:070A  0006812a       add byte ptr [0x2a81], al              ; bus_checksum
  F7FF:070E  e9ef00         jmp loc_F7FF_0800
loc_F7FF_0711:
  F7FF:0711  803e882af2     cmp byte ptr [0x2a88], 0xf2            ; bus_state
  F7FF:0716  7403           je loc_F7FF_071B
  F7FF:0718  e9a200         jmp loc_F7FF_07BD
loc_F7FF_071B:
  F7FF:071B  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:071F  2aff           sub bh, bh
  F7FF:0721  80bf002af1     cmp byte ptr [bx + 0x2a00], 0xf1       ; bus_rx_ring
  F7FF:0726  750f           jne loc_F7FF_0737
  F7FF:0728  803e5329f4     cmp byte ptr [0x2953], 0xf4            ; bus_tx_step
  F7FF:072D  7408           je loc_F7FF_0737
  F7FF:072F  c6065329f1     mov byte ptr [0x2953], 0xf1            ; bus_tx_step
  F7FF:0734  e9c900         jmp loc_F7FF_0800
loc_F7FF_0737:
  F7FF:0737  803e5329f1     cmp byte ptr [0x2953], 0xf1            ; bus_tx_step
  F7FF:073C  7516           jne loc_F7FF_0754
  F7FF:073E  c6065329f4     mov byte ptr [0x2953], 0xf4            ; bus_tx_step
  F7FF:0743  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0747  2aff           sub bh, bh
  F7FF:0749  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:074D  40             inc ax
  F7FF:074E  a2fa29         mov byte ptr [0x29fa], al              ; bus_rx_left
  F7FF:0751  e9ac00         jmp loc_F7FF_0800
loc_F7FF_0754:
  F7FF:0754  803e5329f4     cmp byte ptr [0x2953], 0xf4            ; bus_tx_step
  F7FF:0759  752d           jne loc_F7FF_0788
  F7FF:075B  803efa2900     cmp byte ptr [0x29fa], 0               ; bus_rx_left
  F7FF:0760  7520           jne loc_F7FF_0782
  F7FF:0762  c606862aff     mov byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:0767  a0872a         mov al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:076A  a2832a         mov byte ptr [0x2a83], al              ; bus_rx_position
  F7FF:076D  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:0772  8a1e872a       mov bl, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:0776  2aff           sub bh, bh
  F7FF:0778  c687002a00     mov byte ptr [bx + 0x2a00], 0          ; bus_rx_ring
  F7FF:077D  c606532900     mov byte ptr [0x2953], 0               ; bus_tx_step
loc_F7FF_0782:
  F7FF:0782  fe0efa29       dec byte ptr [0x29fa]                  ; bus_rx_left
  F7FF:0786  eb78           jmp loc_F7FF_0800
loc_F7FF_0788:
  F7FF:0788  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:078C  2aff           sub bh, bh
  F7FF:078E  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:0792  3a06822a       cmp al, byte ptr [0x2a82]              ; bus_own_address
  F7FF:0796  7403           je loc_F7FF_079B
  F7FF:0798  e918fe         jmp loc_F7FF_05B3
loc_F7FF_079B:
  F7FF:079B  a0f729         mov al, byte ptr [0x29f7]              ; bus_tx_read
  F7FF:079E  3a065229       cmp al, byte ptr [0x2952]              ; bus_tx_write
  F7FF:07A2  7507           jne loc_F7FF_07AB
  F7FF:07A4  c606882afc     mov byte ptr [0x2a88], 0xfc            ; bus_state
  F7FF:07A9  eb05           jmp loc_F7FF_07B0
loc_F7FF_07AB:
  F7FF:07AB  c606882af1     mov byte ptr [0x2a88], 0xf1            ; bus_state
loc_F7FF_07B0:
  F7FF:07B0  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:07B5  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:07BA  e90cfd         jmp loc_F7FF_04C9
loc_F7FF_07BD:
  F7FF:07BD  803e882afe     cmp byte ptr [0x2a88], 0xfe            ; bus_state
  F7FF:07C2  753c           jne loc_F7FF_0800
  F7FF:07C4  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:07C9  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:07CE  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:07D2  2aff           sub bh, bh
  F7FF:07D4  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:07D8  a2852a         mov byte ptr [0x2a85], al              ; bus_node_now
  F7FF:07DB  8a1ef829       mov bl, byte ptr [0x29f8]              ; bus_tx_length
  F7FF:07DF  2aff           sub bh, bh
  F7FF:07E1  8a87d629       mov al, byte ptr [bx + 0x29d6]         ; bus_nodes
  F7FF:07E5  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:07E9  2aff           sub bh, bh
  F7FF:07EB  3887002a       cmp byte ptr [bx + 0x2a00], al         ; bus_rx_ring
  F7FF:07EF  740f           je loc_F7FF_0800
  F7FF:07F1  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F7FF:07F6  c606852a00     mov byte ptr [0x2a85], 0               ; bus_node_now
  F7FF:07FB  c606f62900     mov byte ptr [0x29f6], 0               ; bus_tx_next
loc_F7FF_0800:
  F7FF:0800  803e862a40     cmp byte ptr [0x2a86], 0x40            ; bus_rx_length
  F7FF:0805  7761           ja loc_F7FF_0868
  F7FF:0807  803efa2900     cmp byte ptr [0x29fa], 0               ; bus_rx_left
  F7FF:080C  7403           je loc_F7FF_0811
  F7FF:080E  e98500         jmp loc_F7FF_0896
loc_F7FF_0811:
  F7FF:0811  803e812a00     cmp byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:0816  7514           jne loc_F7FF_082C
  F7FF:0818  803efb2903     cmp byte ptr [0x29fb], 3               ; bus_rx_room
  F7FF:081D  760d           jbe loc_F7FF_082C
  F7FF:081F  a0832a         mov al, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:0822  a2872a         mov byte ptr [0x2a87], al              ; bus_rx_end
  F7FF:0825  c606882af2     mov byte ptr [0x2a88], 0xf2            ; bus_state
  F7FF:082A  eb1f           jmp loc_F7FF_084B
loc_F7FF_082C:
  F7FF:082C  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F7FF:0831  c606882af9     mov byte ptr [0x2a88], 0xf9            ; bus_state
  F7FF:0836  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F7FF:083B  2bc0           sub ax, ax
  F7FF:083D  ba10f8         mov dx, 0xf810
  F7FF:0840  ee             out dx, al                             ; port F810 v50_serial_data = 00
  F7FF:0841  ba16f8         mov dx, 0xf816
  F7FF:0844  ec             in al, dx                              ; port F816 v50_serial_mask
  F7FF:0845  24fd           and al, 0xfd
  F7FF:0847  ba16f8         mov dx, 0xf816
  F7FF:084A  ee             out dx, al                             ; port F816 v50_serial_mask
loc_F7FF_084B:
  F7FF:084B  c606862aff     mov byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:0850  a0872a         mov al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:0853  a2832a         mov byte ptr [0x2a83], al              ; bus_rx_position
  F7FF:0856  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:085B  8a1e872a       mov bl, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:085F  2aff           sub bh, bh
  F7FF:0861  c687002a00     mov byte ptr [bx + 0x2a00], 0          ; bus_rx_ring
  F7FF:0866  eb2e           jmp loc_F7FF_0896
loc_F7FF_0868:
  F7FF:0868  803e862aff     cmp byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:086D  742b           je loc_F7FF_089A
  F7FF:086F  803efa2900     cmp byte ptr [0x29fa], 0               ; bus_rx_left
  F7FF:0874  7520           jne loc_F7FF_0896
  F7FF:0876  c606862aff     mov byte ptr [0x2a86], 0xff            ; bus_rx_length
  F7FF:087B  a0872a         mov al, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:087E  a2832a         mov byte ptr [0x2a83], al              ; bus_rx_position
  F7FF:0881  c606812a00     mov byte ptr [0x2a81], 0               ; bus_checksum
  F7FF:0886  8a1e872a       mov bl, byte ptr [0x2a87]              ; bus_rx_end
  F7FF:088A  2aff           sub bh, bh
  F7FF:088C  c687002a00     mov byte ptr [bx + 0x2a00], 0          ; bus_rx_ring
  F7FF:0891  c606882af2     mov byte ptr [0x2a88], 0xf2            ; bus_state
loc_F7FF_0896:
  F7FF:0896  fe0efa29       dec byte ptr [0x29fa]                  ; bus_rx_left
loc_F7FF_089A:
  F7FF:089A  803e862a40     cmp byte ptr [0x2a86], 0x40            ; bus_rx_length
  F7FF:089F  774f           ja loc_F7FF_08F0
  F7FF:08A1  a0fc29         mov al, byte ptr [0x29fc]              ; bus_rx_read
  F7FF:08A4  3a06832a       cmp al, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:08A8  7606           jbe loc_F7FF_08B0
  F7FF:08AA  2a06832a       sub al, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:08AE  eb0a           jmp loc_F7FF_08BA
loc_F7FF_08B0:
  F7FF:08B0  b080           mov al, 0x80
  F7FF:08B2  2a06832a       sub al, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:08B6  0206fc29       add al, byte ptr [0x29fc]              ; bus_rx_read
loc_F7FF_08BA:
  F7FF:08BA  a2fb29         mov byte ptr [0x29fb], al              ; bus_rx_room
  F7FF:08BD  803efb2900     cmp byte ptr [0x29fb], 0               ; bus_rx_room
  F7FF:08C2  7505           jne loc_F7FF_08C9
  F7FF:08C4  c606fb297f     mov byte ptr [0x29fb], 0x7f            ; bus_rx_room
loc_F7FF_08C9:
  F7FF:08C9  803efb2902     cmp byte ptr [0x29fb], 2               ; bus_rx_room
  F7FF:08CE  7612           jbe loc_F7FF_08E2
  F7FF:08D0  fe06832a       inc byte ptr [0x2a83]                  ; bus_rx_position
  F7FF:08D4  803e832a80     cmp byte ptr [0x2a83], 0x80            ; bus_rx_position
  F7FF:08D9  7515           jne loc_F7FF_08F0
  F7FF:08DB  c606832a00     mov byte ptr [0x2a83], 0               ; bus_rx_position
  F7FF:08E0  eb0e           jmp loc_F7FF_08F0
loc_F7FF_08E2:
  F7FF:08E2  8a1e832a       mov bl, byte ptr [0x2a83]              ; bus_rx_position
  F7FF:08E6  2aff           sub bh, bh
  F7FF:08E8  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F7FF:08EC  2806812a       sub byte ptr [0x2a81], al              ; bus_checksum
loc_F7FF_08F0:
  F7FF:08F0  fb             sti 
  F7FF:08F1  1f             pop ds
  F7FF:08F2  5a             pop dx
  F7FF:08F3  59             pop cx
  F7FF:08F4  5b             pop bx
  F7FF:08F5  58             pop ax
  F7FF:08F6  5d             pop bp
  F7FF:08F7  cf             iret 

; ---------------- bus_send_8   linear F88E8
; 8 bytes to the boards
; called from F2B8:0C7A
bus_send_8:
  F88E:0008  55             push bp
  F88E:0009  8bec           mov bp, sp
  F88E:000B  83ec0a         sub sp, 0xa
  F88E:000E  1e             push ds
  F88E:000F  b84000         mov ax, 0x40
  F88E:0012  8ed8           mov ds, ax
  F88E:0014  8a4607         mov al, byte ptr [bp + 7]
  F88E:0017  8846f8         mov byte ptr [bp - 8], al
  F88E:001A  8a4606         mov al, byte ptr [bp + 6]
  F88E:001D  8846f9         mov byte ptr [bp - 7], al
  F88E:0020  8a4609         mov al, byte ptr [bp + 9]
  F88E:0023  8846fa         mov byte ptr [bp - 6], al
  F88E:0026  8a4608         mov al, byte ptr [bp + 8]
  F88E:0029  8846fb         mov byte ptr [bp - 5], al
  F88E:002C  8a460b         mov al, byte ptr [bp + 0xb]
  F88E:002F  8846fc         mov byte ptr [bp - 4], al
  F88E:0032  8a460a         mov al, byte ptr [bp + 0xa]
  F88E:0035  8846fd         mov byte ptr [bp - 3], al
  F88E:0038  8a460d         mov al, byte ptr [bp + 0xd]
  F88E:003B  8846fe         mov byte ptr [bp - 2], al
  F88E:003E  8a460c         mov al, byte ptr [bp + 0xc]
  F88E:0041  8846ff         mov byte ptr [bp - 1], al
  F88E:0044  8d46f8         lea ax, [bp - 8]
  F88E:0047  16             push ss
  F88E:0048  50             push ax
  F88E:0049  b80800         mov ax, 8
  F88E:004C  50             push ax
  F88E:004D  9a0a00f4f7     lcall bus_queue
  F88E:0052  83c406         add sp, 6
  F88E:0055  8846f7         mov byte ptr [bp - 9], al
  F88E:0058  1f             pop ds
  F88E:0059  8be5           mov sp, bp
  F88E:005B  5d             pop bp
  F88E:005C  cb             retf 

; ---------------- bus_send_4   linear F893D
; 4 bytes to the boards
; called from F2B8:0C4F
bus_send_4:
  F893:000D  55             push bp
  F893:000E  8bec           mov bp, sp
  F893:0010  83ec06         sub sp, 6
  F893:0013  1e             push ds
  F893:0014  b84000         mov ax, 0x40
  F893:0017  8ed8           mov ds, ax
  F893:0019  8a4607         mov al, byte ptr [bp + 7]
  F893:001C  8846fa         mov byte ptr [bp - 6], al
  F893:001F  8a4606         mov al, byte ptr [bp + 6]
  F893:0022  8846fb         mov byte ptr [bp - 5], al
  F893:0025  8a4609         mov al, byte ptr [bp + 9]
  F893:0028  8846fc         mov byte ptr [bp - 4], al
  F893:002B  8a4608         mov al, byte ptr [bp + 8]
  F893:002E  8846fd         mov byte ptr [bp - 3], al
  F893:0031  8d46fa         lea ax, [bp - 6]
  F893:0034  16             push ss
  F893:0035  50             push ax
  F893:0036  b80400         mov ax, 4
  F893:0039  50             push ax
  F893:003A  9a0a00f4f7     lcall bus_queue
  F893:003F  83c406         add sp, 6
  F893:0042  8846ff         mov byte ptr [bp - 1], al
  F893:0045  1f             pop ds
  F893:0046  8be5           mov sp, bp
  F893:0048  5d             pop bp
  F893:0049  cb             retf 

; ---------------- bus_send_2   linear F897A
; 2 bytes to the boards
; called from F2B8:0C2B, F2B8:2F9E, F2B8:30DC
bus_send_2:
  F897:000A  55             push bp
  F897:000B  8bec           mov bp, sp
  F897:000D  83ec04         sub sp, 4
  F897:0010  1e             push ds
  F897:0011  b84000         mov ax, 0x40
  F897:0014  8ed8           mov ds, ax
  F897:0016  8a4607         mov al, byte ptr [bp + 7]
  F897:0019  8846fc         mov byte ptr [bp - 4], al
  F897:001C  8a4606         mov al, byte ptr [bp + 6]
  F897:001F  8846fd         mov byte ptr [bp - 3], al
  F897:0022  8d46fc         lea ax, [bp - 4]
  F897:0025  16             push ss
  F897:0026  50             push ax
  F897:0027  b80200         mov ax, 2
  F897:002A  50             push ax
  F897:002B  9a0a00f4f7     lcall bus_queue
  F897:0030  83c406         add sp, 6
  F897:0033  8846ff         mov byte ptr [bp - 1], al
  F897:0036  1f             pop ds
  F897:0037  8be5           mov sp, bp
  F897:0039  5d             pop bp
  F897:003A  cb             retf 

; ---------------- bus_init   linear F89AB
; own address 20, interrupts on
; called from F000:21BD
bus_init:
  F89A:000B  55             push bp
  F89A:000C  8bec           mov bp, sp
  F89A:000E  1e             push ds
  F89A:000F  b84000         mov ax, 0x40
  F89A:0012  8ed8           mov ds, ax
  F89A:0014  fa             cli 
  F89A:0015  8a4606         mov al, byte ptr [bp + 6]
  F89A:0018  a2822a         mov byte ptr [0x2a82], al              ; bus_own_address
  F89A:001B  c606852a01     mov byte ptr [0x2a85], 1               ; bus_node_now
  F89A:0020  b84000         mov ax, 0x40
  F89A:0023  bae9ff         mov dx, 0xffe9
  F89A:0026  ee             out dx, al                             ; port FFE9 v50h_baud_divider = 40
  F89A:0027  c606832a00     mov byte ptr [0x2a83], 0               ; bus_rx_position
  F89A:002C  c606f62900     mov byte ptr [0x29f6], 0               ; bus_tx_next
  F89A:0031  c606fc2900     mov byte ptr [0x29fc], 0               ; bus_rx_read
  F89A:0036  c606872a00     mov byte ptr [0x2a87], 0               ; bus_rx_end
  F89A:003B  c606f72900     mov byte ptr [0x29f7], 0               ; bus_tx_read
  F89A:0040  c606522900     mov byte ptr [0x2952], 0               ; bus_tx_write
  F89A:0045  c606862aff     mov byte ptr [0x2a86], 0xff            ; bus_rx_length
  F89A:004A  ba10f8         mov dx, 0xf810
  F89A:004D  ec             in al, dx                              ; port F810 v50_serial_data
  F89A:004E  884606         mov byte ptr [bp + 6], al
  F89A:0051  c606882afa     mov byte ptr [0x2a88], 0xfa            ; bus_state
  F89A:0056  803e822a20     cmp byte ptr [0x2a82], 0x20            ; bus_own_address
  F89A:005B  7513           jne loc_F89A_0070
  F89A:005D  b80100         mov ax, 1
  F89A:0060  ba0202         mov dx, 0x202
  F89A:0063  ee             out dx, al                             ; port 0202 rs485_driver = 01
  F89A:0064  c606d42900     mov byte ptr [0x29d4], 0               ; bus_timer_on
  F89A:0069  c606fd2900     mov byte ptr [0x29fd], 0               ; bus_state_ticks
  F89A:006E  eb10           jmp loc_F89A_0080
loc_F89A_0070:
  F89A:0070  2bc0           sub ax, ax
  F89A:0072  ba0202         mov dx, 0x202
  F89A:0075  ee             out dx, al                             ; port 0202 rs485_driver = 00
  F89A:0076  c606d42901     mov byte ptr [0x29d4], 1               ; bus_timer_on
  F89A:007B  c606fd2901     mov byte ptr [0x29fd], 1               ; bus_state_ticks
loc_F89A_0080:
  F89A:0080  b84e00         mov ax, 0x4e
  F89A:0083  ba14f8         mov dx, 0xf814
  F89A:0086  ee             out dx, al                             ; port F814 v50_serial_mode = 4E
  F89A:0087  b83500         mov ax, 0x35
  F89A:008A  ba12f8         mov dx, 0xf812
  F89A:008D  ee             out dx, al                             ; port F812 v50_serial_command = 35
  F89A:008E  06             push es
  F89A:008F  2bdb           sub bx, bx
  F89A:0091  8ec3           mov es, bx
  F89A:0093  bbe403         mov bx, 0x3e4
  F89A:0096  26c7070600     mov word ptr es:[bx], 6
  F89A:009B  26c7470204f8   mov word ptr es:[bx + 2], 0xf804
  F89A:00A1  07             pop es
  F89A:00A2  06             push es
  F89A:00A3  2bdb           sub bx, bx
  F89A:00A5  8ec3           mov es, bx
  F89A:00A7  bbf803         mov bx, 0x3f8
  F89A:00AA  26c7070a00     mov word ptr es:[bx], 0xa
  F89A:00AF  26c747023df8   mov word ptr es:[bx + 2], 0xf83d
  F89A:00B5  07             pop es
  F89A:00B6  ba16f8         mov dx, 0xf816
  F89A:00B9  ec             in al, dx                              ; port F816 v50_serial_mask
  F89A:00BA  24fd           and al, 0xfd
  F89A:00BC  ba16f8         mov dx, 0xf816
  F89A:00BF  ee             out dx, al                             ; port F816 v50_serial_mask
  F89A:00C0  ba02f8         mov dx, 0xf802
  F89A:00C3  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F89A:00C4  24bf           and al, 0xbf
  F89A:00C6  ba02f8         mov dx, 0xf802
  F89A:00C9  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F89A:00CA  ba02f8         mov dx, 0xf802
  F89A:00CD  ec             in al, dx                              ; port F802 v50_interrupt_mask
  F89A:00CE  24fd           and al, 0xfd
  F89A:00D0  ba02f8         mov dx, 0xf802
  F89A:00D3  ee             out dx, al                             ; port F802 v50_interrupt_mask
  F89A:00D4  fb             sti 
  F89A:00D5  1f             pop ds
  F89A:00D6  5d             pop bp
  F89A:00D7  cb             retf 

; ---------------- bus_get_message   linear F8A78
; takes one message out of the receive ring
; called from F000:001B
bus_get_message:
  F8A7:0008  55             push bp
  F8A7:0009  8bec           mov bp, sp
  F8A7:000B  83ec04         sub sp, 4
  F8A7:000E  1e             push ds
  F8A7:000F  b84000         mov ax, 0x40
  F8A7:0012  8ed8           mov ds, ax
  F8A7:0014  c646ff00       mov byte ptr [bp - 1], 0
  F8A7:0018  9a0900b8f8     lcall bus_is_empty
  F8A7:001D  8846fe         mov byte ptr [bp - 2], al
  F8A7:0020  807efe00       cmp byte ptr [bp - 2], 0
  F8A7:0024  7403           je loc_F8A7_0029
  F8A7:0026  e9aa00         jmp loc_F8A7_00D3
loc_F8A7_0029:
  F8A7:0029  8a1efc29       mov bl, byte ptr [0x29fc]              ; bus_rx_read
  F8A7:002D  2aff           sub bh, bh
  F8A7:002F  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F8A7:0033  8846fe         mov byte ptr [bp - 2], al
  F8A7:0036  eb2a           jmp loc_F8A7_0062
loc_F8A7_0038:
  F8A7:0038  fe06fc29       inc byte ptr [0x29fc]                  ; bus_rx_read
  F8A7:003C  803efc2980     cmp byte ptr [0x29fc], 0x80            ; bus_rx_read
  F8A7:0041  7505           jne loc_F8A7_0048
  F8A7:0043  c606fc2900     mov byte ptr [0x29fc], 0               ; bus_rx_read
loc_F8A7_0048:
  F8A7:0048  8a1efc29       mov bl, byte ptr [0x29fc]              ; bus_rx_read
  F8A7:004C  2aff           sub bh, bh
  F8A7:004E  8a87002a       mov al, byte ptr [bx + 0x2a00]         ; bus_rx_ring
  F8A7:0052  8a4eff         mov cl, byte ptr [bp - 1]
  F8A7:0055  2aed           sub ch, ch
  F8A7:0057  c45e06         les bx, ptr [bp + 6]
  F8A7:005A  03d9           add bx, cx
  F8A7:005C  268807         mov byte ptr es:[bx], al
  F8A7:005F  fe46ff         inc byte ptr [bp - 1]
loc_F8A7_0062:
  F8A7:0062  8a46ff         mov al, byte ptr [bp - 1]
  F8A7:0065  3a46fe         cmp al, byte ptr [bp - 2]
  F8A7:0068  7309           jae loc_F8A7_0073
  F8A7:006A  a0fc29         mov al, byte ptr [0x29fc]              ; bus_rx_read
  F8A7:006D  3a06872a       cmp al, byte ptr [0x2a87]              ; bus_rx_end
  F8A7:0071  75c5           jne loc_F8A7_0038
loc_F8A7_0073:
  F8A7:0073  fe06fc29       inc byte ptr [0x29fc]                  ; bus_rx_read
  F8A7:0077  803efc2980     cmp byte ptr [0x29fc], 0x80            ; bus_rx_read
  F8A7:007C  7505           jne loc_F8A7_0083
  F8A7:007E  c606fc2900     mov byte ptr [0x29fc], 0               ; bus_rx_read
loc_F8A7_0083:
  F8A7:0083  c646ff01       mov byte ptr [bp - 1], 1
  F8A7:0087  c646fd00       mov byte ptr [bp - 3], 0
  F8A7:008B  eb3c           jmp loc_F8A7_00C9
loc_F8A7_008D:
  F8A7:008D  8a46ff         mov al, byte ptr [bp - 1]
  F8A7:0090  2ae4           sub ah, ah
  F8A7:0092  c45e06         les bx, ptr [bp + 6]
  F8A7:0095  03d8           add bx, ax
  F8A7:0097  268a47ff       mov al, byte ptr es:[bx - 1]
  F8A7:009B  8ae0           mov ah, al
  F8A7:009D  2ac0           sub al, al
  F8A7:009F  8a4eff         mov cl, byte ptr [bp - 1]
  F8A7:00A2  2aed           sub ch, ch
  F8A7:00A4  c45e06         les bx, ptr [bp + 6]
  F8A7:00A7  03d9           add bx, cx
  F8A7:00A9  268a0f         mov cl, byte ptr es:[bx]
  F8A7:00AC  2aed           sub ch, ch
  F8A7:00AE  0bc1           or ax, cx
  F8A7:00B0  8a5efd         mov bl, byte ptr [bp - 3]
  F8A7:00B3  2aff           sub bh, bh
  F8A7:00B5  d1e3           shl bx, 1
  F8A7:00B7  8bcb           mov cx, bx
  F8A7:00B9  c45e06         les bx, ptr [bp + 6]
  F8A7:00BC  03d9           add bx, cx
  F8A7:00BE  26894740       mov word ptr es:[bx + 0x40], ax
  F8A7:00C2  8046ff02       add byte ptr [bp - 1], 2
  F8A7:00C6  fe46fd         inc byte ptr [bp - 3]
loc_F8A7_00C9:
  F8A7:00C9  8a46ff         mov al, byte ptr [bp - 1]
  F8A7:00CC  3a46fe         cmp al, byte ptr [bp - 2]
  F8A7:00CF  76bc           jbe loc_F8A7_008D
  F8A7:00D1  eb3e           jmp loc_F8A7_0111
loc_F8A7_00D3:
  F8A7:00D3  c646ff00       mov byte ptr [bp - 1], 0
  F8A7:00D7  eb11           jmp loc_F8A7_00EA
loc_F8A7_00D9:
  F8A7:00D9  8a46ff         mov al, byte ptr [bp - 1]
  F8A7:00DC  2ae4           sub ah, ah
  F8A7:00DE  c45e06         les bx, ptr [bp + 6]
  F8A7:00E1  03d8           add bx, ax
  F8A7:00E3  26c60700       mov byte ptr es:[bx], 0
  F8A7:00E7  fe46ff         inc byte ptr [bp - 1]
loc_F8A7_00EA:
  F8A7:00EA  807eff40       cmp byte ptr [bp - 1], 0x40
  F8A7:00EE  76e9           jbe loc_F8A7_00D9
  F8A7:00F0  c646ff00       mov byte ptr [bp - 1], 0
  F8A7:00F4  eb15           jmp loc_F8A7_010B
loc_F8A7_00F6:
  F8A7:00F6  8a46ff         mov al, byte ptr [bp - 1]
  F8A7:00F9  2ae4           sub ah, ah
  F8A7:00FB  d1e0           shl ax, 1
  F8A7:00FD  c45e06         les bx, ptr [bp + 6]
  F8A7:0100  03d8           add bx, ax
  F8A7:0102  26c747400000   mov word ptr es:[bx + 0x40], 0
  F8A7:0108  fe46ff         inc byte ptr [bp - 1]
loc_F8A7_010B:
  F8A7:010B  807eff20       cmp byte ptr [bp - 1], 0x20
  F8A7:010F  76e5           jbe loc_F8A7_00F6
loc_F8A7_0111:
  F8A7:0111  8a46fe         mov al, byte ptr [bp - 2]
  F8A7:0114  1f             pop ds
  F8A7:0115  8be5           mov sp, bp
  F8A7:0117  5d             pop bp
  F8A7:0118  cb             retf 

; ---------------- bus_is_empty   linear F8B89
; FF = no message waits
; called from F000:000A, F8A7:0018
bus_is_empty:
  F8B8:0009  55             push bp
  F8B8:000A  8bec           mov bp, sp
  F8B8:000C  4c             dec sp
  F8B8:000D  4c             dec sp
  F8B8:000E  1e             push ds
  F8B8:000F  b84000         mov ax, 0x40
  F8B8:0012  8ed8           mov ds, ax
  F8B8:0014  c646ffff       mov byte ptr [bp - 1], 0xff
  F8B8:0018  a0fc29         mov al, byte ptr [0x29fc]              ; bus_rx_read
  F8B8:001B  3a06872a       cmp al, byte ptr [0x2a87]              ; bus_rx_end
  F8B8:001F  7404           je loc_F8B8_0025
  F8B8:0021  c646ff00       mov byte ptr [bp - 1], 0
loc_F8B8_0025:
  F8B8:0025  8a46ff         mov al, byte ptr [bp - 1]
  F8B8:0028  1f             pop ds
  F8B8:0029  8be5           mov sp, bp
  F8B8:002B  5d             pop bp
  F8B8:002C  cb             retf 

; ---------------- itoa   linear F8BAD
; C library
; called from F6CB:0AF3, F6CB:0BF2, F6CB:0E12
itoa:
  F8BA:000D  55             push bp
  F8BA:000E  8bec           mov bp, sp
  F8BA:0010  57             push di
  F8BA:0011  8b4606         mov ax, word ptr [bp + 6]
  F8BA:0014  c47e08         les di, ptr [bp + 8]
  F8BA:0017  b90100         mov cx, 1
  F8BA:001A  0bc0           or ax, ax
  F8BA:001C  7419           je loc_F8BA_0037
  F8BA:001E  bb0a00         mov bx, 0xa
  F8BA:0021  7907           jns loc_F8BA_002A
  F8BA:0023  f7d8           neg ax
  F8BA:0025  26c6052d       mov byte ptr es:[di], 0x2d
  F8BA:0029  47             inc di
loc_F8BA_002A:
  F8BA:002A  3bc3           cmp ax, bx
  F8BA:002C  7209           jb loc_F8BA_0037
  F8BA:002E  2bd2           sub dx, dx
  F8BA:0030  f7f3           div bx
  F8BA:0032  52             push dx
  F8BA:0033  41             inc cx
  F8BA:0034  ebf4           jmp loc_F8BA_002A
loc_F8BA_0036:
  F8BA:0036  58             pop ax
loc_F8BA_0037:
  F8BA:0037  0430           add al, 0x30
  F8BA:0039  aa             stosb byte ptr es:[di], al
  F8BA:003A  e2fa           loop loc_F8BA_0036
  F8BA:003C  2ac0           sub al, al
  F8BA:003E  aa             stosb byte ptr es:[di], al
  F8BA:003F  8bc7           mov ax, di
  F8BA:0041  48             dec ax
  F8BA:0042  2b4608         sub ax, word ptr [bp + 8]
  F8BA:0045  5f             pop di
  F8BA:0046  5d             pop bp
  F8BA:0047  cb             retf 

; ---------------- strcpy   linear F8BE8
; C library
; called from F6CB:0870, F6CB:0885, F6CB:08B3, F6CB:09B5, F6CB:09CA, F6CB:09F8, F6CB:0A4F, F6CB:0A64, F6CB:0A92, F6CB:0AE2, F6CB:0B18, F6CB:0BE1 and 6 more
strcpy:
  F8BA:0048  55             push bp
  F8BA:0049  8bec           mov bp, sp
  F8BA:004B  1e             push ds
  F8BA:004C  57             push di
  F8BA:004D  56             push si
  F8BA:004E  c47e0a         les di, ptr [bp + 0xa]
  F8BA:0051  32c0           xor al, al
  F8BA:0053  b9ffff         mov cx, 0xffff
  F8BA:0056  f2ae           repne scasb al, byte ptr es:[di]
  F8BA:0058  8bd1           mov dx, cx
  F8BA:005A  c47e06         les di, ptr [bp + 6]
  F8BA:005D  8bc7           mov ax, di
  F8BA:005F  c5760a         lds si, ptr [bp + 0xa]
  F8BA:0062  f7d2           not dx
  F8BA:0064  8bca           mov cx, dx
  F8BA:0066  d1e9           shr cx, 1
  F8BA:0068  f3a5           rep movsw word ptr es:[di], word ptr [si]
  F8BA:006A  7301           jae loc_F8BA_006D
  F8BA:006C  a4             movsb byte ptr es:[di], byte ptr [si]
loc_F8BA_006D:
  F8BA:006D  8cc2           mov dx, es
  F8BA:006F  5e             pop si
  F8BA:0070  5f             pop di
  F8BA:0071  1f             pop ds
  F8BA:0072  5d             pop bp
  F8BA:0073  cb             retf 

; ---------------- lmul   linear F8C14
; C library, only for the averaging table
; called from F5D9:0120, F5D9:0131, F5D9:01C3, F5D9:01D4
lmul:
  F8BA:0074  55             push bp
  F8BA:0075  8bec           mov bp, sp
  F8BA:0077  8bc8           mov cx, ax
  F8BA:0079  8bc2           mov ax, dx
  F8BA:007B  f76606         mul word ptr [bp + 6]
  F8BA:007E  8bd8           mov bx, ax
  F8BA:0080  8bc1           mov ax, cx
  F8BA:0082  f76608         mul word ptr [bp + 8]
  F8BA:0085  03d8           add bx, ax
  F8BA:0087  8bc1           mov ax, cx
  F8BA:0089  f76606         mul word ptr [bp + 6]
  F8BA:008C  03d3           add dx, bx
  F8BA:008E  5d             pop bp
  F8BA:008F  ca0400         retf 4
  F8C32  .data 0e b1 16 b1 1e 07 56 8b c8 8b c2 26 f7 27 8b f0  ......V....&.'..
  F8C42  .data 8b c1 26 f7 67 02 03 f0 8b c1 26 f7 27 03 d6 26  ..&.g.....&.'..&
  F8C52  .data 89 57 02 26 89 07 5e cb                          .W.&..^.

; ---------------- ldiv   linear F8C5A
; C library, only for the averaging table
; called from F5D9:00F6
ldiv:
  F8BA:00BA  55             push bp
  F8BA:00BB  8bec           mov bp, sp
  F8BA:00BD  57             push di
  F8BA:00BE  56             push si
  F8BA:00BF  33db           xor bx, bx
  F8BA:00C1  0bd2           or dx, dx
  F8BA:00C3  7d07           jge loc_F8BA_00CC
  F8BA:00C5  f7da           neg dx
  F8BA:00C7  f7d8           neg ax
  F8BA:00C9  1bd3           sbb dx, bx
  F8BA:00CB  43             inc bx
loc_F8BA_00CC:
  F8BA:00CC  8b7e08         mov di, word ptr [bp + 8]
  F8BA:00CF  8b4e06         mov cx, word ptr [bp + 6]
  F8BA:00D2  0bff           or di, di
  F8BA:00D4  7d08           jge loc_F8BA_00DE
  F8BA:00D6  f7df           neg di
  F8BA:00D8  f7d9           neg cx
  F8BA:00DA  83df00         sbb di, 0
  F8BA:00DD  4b             dec bx
loc_F8BA_00DE:
  F8BA:00DE  53             push bx
  F8BA:00DF  0bd2           or dx, dx
  F8BA:00E1  750e           jne loc_F8BA_00F1
  F8BA:00E3  0bff           or di, di
  F8BA:00E5  7506           jne loc_F8BA_00ED
  F8BA:00E7  f7f1           div cx
  F8BA:00E9  8bd7           mov dx, di
  F8BA:00EB  eb07           jmp loc_F8BA_00F4
loc_F8BA_00ED:
  F8BA:00ED  33c0           xor ax, ax
  F8BA:00EF  eb03           jmp loc_F8BA_00F4
loc_F8BA_00F1:
  F8BA:00F1  e8c001         call udiv32
loc_F8BA_00F4:
  F8BA:00F4  59             pop cx
  F8BA:00F5  e307           jcxz loc_F8BA_00FE
  F8BA:00F7  f7da           neg dx
  F8BA:00F9  f7d8           neg ax
  F8BA:00FB  83da00         sbb dx, 0
loc_F8BA_00FE:
  F8BA:00FE  5e             pop si
  F8BA:00FF  5f             pop di
  F8BA:0100  5d             pop bp
  F8BA:0101  ca0400         retf 4

; ---------------- lrem_unused   linear F8CA4
; C library, never used
; called from nowhere directly
lrem_unused:
  F8BA:0104  55             push bp
  F8BA:0105  8bec           mov bp, sp
  F8BA:0107  57             push di
  F8BA:0108  56             push si
  F8BA:0109  33db           xor bx, bx
  F8BA:010B  0bd2           or dx, dx
  F8BA:010D  7d07           jge loc_F8BA_0116
  F8BA:010F  f7da           neg dx
  F8BA:0111  f7d8           neg ax
  F8BA:0113  1bd3           sbb dx, bx
  F8BA:0115  43             inc bx
loc_F8BA_0116:
  F8BA:0116  8b7e08         mov di, word ptr [bp + 8]
  F8BA:0119  8b4e06         mov cx, word ptr [bp + 6]
  F8BA:011C  0bff           or di, di
  F8BA:011E  7d07           jge loc_F8BA_0127
  F8BA:0120  f7df           neg di
  F8BA:0122  f7d9           neg cx
  F8BA:0124  83df00         sbb di, 0
loc_F8BA_0127:
  F8BA:0127  53             push bx
  F8BA:0128  0bd2           or dx, dx
  F8BA:012A  750c           jne loc_F8BA_0138
  F8BA:012C  0bff           or di, di
  F8BA:012E  750f           jne loc_F8BA_013F
  F8BA:0130  f7f1           div cx
  F8BA:0132  8bc2           mov ax, dx
  F8BA:0134  8bd7           mov dx, di
  F8BA:0136  eb07           jmp loc_F8BA_013F
loc_F8BA_0138:
  F8BA:0138  e87901         call udiv32
  F8BA:013B  8bc7           mov ax, di
  F8BA:013D  8bd6           mov dx, si
loc_F8BA_013F:
  F8BA:013F  59             pop cx
  F8BA:0140  e307           jcxz loc_F8BA_0149
  F8BA:0142  f7da           neg dx
  F8BA:0144  f7d8           neg ax
  F8BA:0146  83da00         sbb dx, 0
loc_F8BA_0149:
  F8BA:0149  5e             pop si
  F8BA:014A  5f             pop di
  F8BA:014B  5d             pop bp
  F8BA:014C  ca0400         retf 4

; ---------------- uldiv_unused   linear F8CEF
; C library, never used
; called from nowhere directly
uldiv_unused:
  F8BA:014F  55             push bp
  F8BA:0150  8bec           mov bp, sp
  F8BA:0152  57             push di
  F8BA:0153  56             push si
  F8BA:0154  8b4e06         mov cx, word ptr [bp + 6]
  F8BA:0157  8b7e08         mov di, word ptr [bp + 8]
  F8BA:015A  0bd2           or dx, dx
  F8BA:015C  750e           jne loc_F8BA_016C
  F8BA:015E  0bff           or di, di
  F8BA:0160  7506           jne loc_F8BA_0168
  F8BA:0162  f7f1           div cx
  F8BA:0164  8bd7           mov dx, di
  F8BA:0166  eb07           jmp loc_F8BA_016F
loc_F8BA_0168:
  F8BA:0168  33c0           xor ax, ax
  F8BA:016A  eb03           jmp loc_F8BA_016F
loc_F8BA_016C:
  F8BA:016C  e84501         call udiv32
loc_F8BA_016F:
  F8BA:016F  5e             pop si
  F8BA:0170  5f             pop di
  F8BA:0171  5d             pop bp
  F8BA:0172  ca0400         retf 4

; ---------------- ulrem_unused   linear F8D15
; C library, never used
; called from nowhere directly
ulrem_unused:
  F8BA:0175  55             push bp
  F8BA:0176  8bec           mov bp, sp
  F8BA:0178  56             push si
  F8BA:0179  57             push di
  F8BA:017A  8b4e06         mov cx, word ptr [bp + 6]
  F8BA:017D  8b7e08         mov di, word ptr [bp + 8]
  F8BA:0180  0bd2           or dx, dx
  F8BA:0182  750a           jne loc_F8BA_018E
  F8BA:0184  0bff           or di, di
  F8BA:0186  750d           jne loc_F8BA_0195
  F8BA:0188  f7f1           div cx
  F8BA:018A  8bc2           mov ax, dx
  F8BA:018C  8bd7           mov dx, di
loc_F8BA_018E:
  F8BA:018E  e82301         call udiv32
  F8BA:0191  8bc7           mov ax, di
  F8BA:0193  8bd6           mov dx, si
loc_F8BA_0195:
  F8BA:0195  5f             pop di
  F8BA:0196  5e             pop si
  F8BA:0197  5d             pop bp
  F8BA:0198  ca0400         retf 4
  F8D3B  .data 0e b1 16 b1 1e 07 56 57 8b c8 8b fa 26 8b 07 26  ......VW....&..&
  F8D4B  .data 8b 57 02 53 33 db 0b d2 7d 07 f7 da f7 d8 1b d3  .W.S3...}.......
  F8D5B  .data 43 0b ff 7d 08 f7 df f7 d9 83 df 00 4b 53 0b d2  C..}........KS..
  F8D6B  .data 75 0e 0b ff 75 06 f7 f1 8b d7 eb 07 33 c0 eb 03  u...u.......3...
  F8D7B  .data e8 d6 00 59 e3 07 f7 da f7 d8 83 da 00 5b 26 89  ...Y.........[&.
  F8D8B  .data 57 02 26 89 07 5f 5e cb 0e b1 16 b1 1e 07 56 57  W.&.._^.......VW
  F8D9B  .data 8b c8 8b fa 26 8b 07 26 8b 57 02 53 33 db 0b d2  ....&..&.W.S3...
  F8DAB  .data 7d 07 f7 da f7 d8 1b d3 43 0b ff 7d 07 f7 df f7  }.......C..}....
  F8DBB  .data d9 83 df 00 53 0b d2 75 0c 0b ff 75 0f f7 f1 8b  ....S..u...u....
  F8DCB  .data c2 8b d7 eb 07 e8 81 00 8b c7 8b d6 59 e3 07 f7  ............Y...
  F8DDB  .data da f7 d8 83 da 00 5b 26 89 57 02 26 89 07 5f 5e  ......[&.W.&.._^
  F8DEB  .data cb 0e b1 16 b1 1e 07 56 57 8b c8 8b fa 26 8b 07  .......VW....&..
  F8DFB  .data 26 8b 57 02 0b d2 75 0e 0b ff 75 06 f7 f1 8b d7  &.W...u...u.....
  F8E0B  .data eb 09 33 c0 eb 05 53 e8 3f 00 5b 26 89 57 02 26  ..3...S.?.[&.W.&
  F8E1B  .data 89 07 5f 5e cb 0e b1 16 b1 1e 07 56 57 8b c8 8b  .._^.......VW...
  F8E2B  .data fa 26 8b 07 26 8b 57 02 0b d2 75 0a 0b ff 75 0f  .&..&.W...u...u.
  F8E3B  .data f7 f1 8b c2 8b d7 53 e8 0f 00 5b 8b c7 8b d6 26  ......S...[....&
  F8E4B  .data 89 57 02 26 89 07 5f 5e cb                       .W.&.._^.

; ---------------- udiv32   linear F8E54
; C library, only used by the unused divide routines
; called from F8BA:00F1, F8BA:0138, F8BA:016C, F8BA:018E
udiv32:
  F8BA:02B4  2bf6           sub si, si
  F8BA:02B6  0bff           or di, di
  F8BA:02B8  7510           jne loc_F8BA_02CA
  F8BA:02BA  8bd8           mov bx, ax
  F8BA:02BC  8bc2           mov ax, dx
  F8BA:02BE  33d2           xor dx, dx
  F8BA:02C0  f7f1           div cx
  F8BA:02C2  93             xchg bx, ax
  F8BA:02C3  f7f1           div cx
  F8BA:02C5  8bfa           mov di, dx
  F8BA:02C7  8bd3           mov dx, bx
  F8BA:02C9  c3             ret 
loc_F8BA_02CA:
  F8BA:02CA  87d7           xchg di, dx
  F8BA:02CC  8bd9           mov bx, cx
  F8BA:02CE  b91000         mov cx, 0x10
loc_F8BA_02D1:
  F8BA:02D1  d1e0           shl ax, 1
  F8BA:02D3  d1d7           rcl di, 1
  F8BA:02D5  d1d6           rcl si, 1
  F8BA:02D7  2bfb           sub di, bx
  F8BA:02D9  1bf2           sbb si, dx
  F8BA:02DB  7305           jae loc_F8BA_02E2
  F8BA:02DD  03fb           add di, bx
  F8BA:02DF  13f2           adc si, dx
  F8BA:02E1  48             dec ax
loc_F8BA_02E2:
  F8BA:02E2  40             inc ax
  F8BA:02E3  e2ec           loop loc_F8BA_02D1
  F8BA:02E5  8bd1           mov dx, cx
  F8BA:02E7  c3             ret 

; ---------------- strlen   linear F8E88
; C library
; called from F5D9:0880, F6CB:0AFD, F6CB:0BFC, F6CB:0E1C
strlen:
  F8BA:02E8  55             push bp
  F8BA:02E9  8bec           mov bp, sp
  F8BA:02EB  57             push di
  F8BA:02EC  c47e06         les di, ptr [bp + 6]
  F8BA:02EF  33c0           xor ax, ax
  F8BA:02F1  b9ffff         mov cx, 0xffff
  F8BA:02F4  f2ae           repne scasb al, byte ptr es:[di]
  F8BA:02F6  2bc1           sub ax, cx
  F8BA:02F8  48             dec ax
  F8BA:02F9  48             dec ax
  F8BA:02FA  5f             pop di
  F8BA:02FB  5d             pop bp
  F8BA:02FC  cb             retf 

; ---------------- memset   linear F8E9D
; C library
; called from F2B8:046D
memset:
  F8BA:02FD  55             push bp
  F8BA:02FE  8bec           mov bp, sp
  F8BA:0300  57             push di
  F8BA:0301  c47e06         les di, ptr [bp + 6]
  F8BA:0304  8a460a         mov al, byte ptr [bp + 0xa]
  F8BA:0307  8ae0           mov ah, al
  F8BA:0309  8b4e0c         mov cx, word ptr [bp + 0xc]
  F8BA:030C  8bdf           mov bx, di
  F8BA:030E  d1e9           shr cx, 1
  F8BA:0310  f3ab           rep stosw word ptr es:[di], ax
  F8BA:0312  7301           jae loc_F8BA_0315
  F8BA:0314  aa             stosb byte ptr es:[di], al
loc_F8BA_0315:
  F8BA:0315  8bc3           mov ax, bx
  F8BA:0317  8cc2           mov dx, es
  F8BA:0319  5f             pop di
  F8BA:031A  5d             pop bp
  F8BA:031B  cb             retf 

; ---------------- abort_message   linear F8EBC
; C library: prints the message and stops
; called from F919:0035, F993:00A7, F993:016D, F993:04B0, F9EA:0028
abort_message:
  F8BA:031C  55             push bp
  F8BA:031D  8bec           mov bp, sp
  F8BA:031F  9a4a04baf8     lcall divide_error
  F8BA:0324  f4             hlt 
  F8EC5  .data 5d cb                                            ].

; ---------------- start   linear F8EC7
; reset: stack, data, then main
; called from FFFF:0000
start:
  F8BA:0327  fa             cli 
  F8BA:0328  b84000         mov ax, 0x40
  F8BA:032B  8ed8           mov ds, ax
  F8BA:032D  8ed0           mov ss, ax
  F8BA:032F  ba803c         mov dx, 0x3c80
  F8BA:0332  8be2           mov sp, dx
  F8BA:0334  9a970123f2     lcall cpu_init
  F8BA:0339  9a09006ef2     lcall scsi_init
  F8BA:033E  50             push ax
  F8BA:033F  52             push dx
  F8BA:0340  ba2402         mov dx, 0x224
  F8BA:0343  b009           mov al, 9
  F8BA:0345  ee             out dx, al                             ; port 0224 dac_pixel_mask = 09
  F8BA:0346  ba0001         mov dx, 0x100
  F8BA:0349  b001           mov al, 1
  F8BA:034B  ee             out dx, al                             ; port 0100 image_bank = 01
  F8BA:034C  5a             pop dx
  F8BA:034D  58             pop ax
  F8BA:034E  9a0e0093f9     lcall copy_initial_data
  F8BA:0353  c7067e120000   mov word ptr [0x127e], 0               ; heap_start
  F8BA:0359  ba803c         mov dx, 0x3c80
  F8BA:035C  89169012       mov word ptr [0x1290], dx              ; stack_size
  F8BA:0360  812e90120010   sub word ptr [0x1290], 0x1000          ; stack_size
  F8BA:0366  c7068e120010   mov word ptr [0x128e], 0x1000          ; stack_top
  F8BA:036C  2bed           sub bp, bp
  F8BA:036E  fc             cld 
  F8BA:036F  ba7201         mov dx, 0x172
  F8BA:0372  8ec2           mov es, dx
  F8BA:0374  bf0200         mov di, 2
  F8BA:0377  b95919         mov cx, 0x1959
  F8BA:037A  41             inc cx
  F8BA:037B  d1e9           shr cx, 1
  F8BA:037D  33c0           xor ax, ax
  F8BA:037F  f3ab           rep stosw word ptr es:[di], ax
  F8BA:0381  e88700         call set_c_vectors
  F8BA:0384  33c9           xor cx, cx
  F8BA:0386  8bc1           mov ax, cx
  F8BA:0388  8b1e8e12       mov bx, word ptr [0x128e]              ; stack_top
  F8BA:038C  2bd8           sub bx, ax
  F8BA:038E  80e3fe         and bl, 0xfe
  F8BA:0391  83fb40         cmp bx, 0x40
  F8BA:0394  90             nop 
  F8BA:0395  7309           jae loc_F8BA_03A0
  F8BA:0397  ba9812         mov dx, 0x1298
  F8BA:039A  b91500         mov cx, 0x15
  F8BA:039D  eb45           jmp loc_F8BA_03E4
  F8F3F  .data 90                                               .
loc_F8BA_03A0:
  F8BA:03A0  51             push cx
  F8BA:03A1  b80804         mov ax, 0x408
  F8BA:03A4  a38212         mov word ptr [0x1282], ax              ; heap_2
  F8BA:03A7  33db           xor bx, bx
  F8BA:03A9  891e8012       mov word ptr [0x1280], bx              ; heap_1
  F8BA:03AD  8b1e9612       mov bx, word ptr [0x1296]              ; c_start_value
  F8BA:03B1  43             inc bx
  F8BA:03B2  2bd8           sub bx, ax
  F8BA:03B4  7709           ja loc_F8BA_03BF
  F8BA:03B6  baad12         mov dx, 0x12ad
  F8BA:03B9  b91600         mov cx, 0x16
  F8BA:03BC  eb26           jmp loc_F8BA_03E4
  F8F5E  .data 90                                               .
loc_F8BA_03BF:
  F8BA:03BF  b104           mov cl, 4
  F8BA:03C1  d3c3           rol bx, cl
  F8BA:03C3  8bc3           mov ax, bx
  F8BA:03C5  250f00         and ax, 0xf
  F8BA:03C8  81e3f0ff       and bx, 0xfff0
  F8BA:03CC  891e8412       mov word ptr [0x1284], bx              ; heap_3
  F8BA:03D0  a38612         mov word ptr [0x1286], ax              ; heap_4
  F8BA:03D3  5a             pop dx
  F8BA:03D4  1e             push ds
  F8BA:03D5  07             pop es
  F8BA:03D6  33ed           xor bp, bp
  F8BA:03D8  fb             sti 
  F8BA:03D9  9a080011f9     lcall call_main
  F8BA:03DE  50             push ax
  F8BA:03DF  9a080019f9     lcall exit
loc_F8BA_03E4:
  F8BA:03E4  b80100         mov ax, 1
  F8BA:03E7  50             push ax
  F8BA:03E8  51             push cx
  F8BA:03E9  1e             push ds
  F8BA:03EA  52             push dx
  F8BA:03EB  9a0600eaf9     lcall dos_exit
  F8BA:03F0  59             pop cx
  F8BA:03F1  5a             pop dx
  F8BA:03F2  8bdc           mov bx, sp
  F8BA:03F4  2bd8           sub bx, ax
  F8BA:03F6  720b           jb loc_F8BA_0403
  F8BA:03F8  3b1e9012       cmp bx, word ptr [0x1290]              ; stack_size
  F8BA:03FC  7205           jb loc_F8BA_0403
  F8BA:03FE  8be3           mov sp, bx
  F8BA:0400  52             push dx
  F8BA:0401  51             push cx
  F8BA:0402  cb             retf 
loc_F8BA_0403:
  F8BA:0403  bac312         mov dx, 0x12c3
  F8BA:0406  b91900         mov cx, 0x19
  F8BA:0409  ebd9           jmp loc_F8BA_03E4

; ---------------- set_c_vectors   linear F8FAB
; C library: takes interrupt 0, divide error
; called from F8BA:0381
set_c_vectors:
  F8BA:040B  b80804         mov ax, 0x408
  F8BA:040E  bb0804         mov bx, 0x408
  F8BA:0411  2bd8           sub bx, ax
  F8BA:0413  7434           je loc_F8BA_0449
  F8BA:0415  8ec0           mov es, ax
  F8BA:0417  2bff           sub di, di
  F8BA:0419  8bc1           mov ax, cx
loc_F8BA_041B:
  F8BA:041B  81fb0010       cmp bx, 0x1000
  F8BA:041F  7609           jbe loc_F8BA_042A
  F8BA:0421  b90080         mov cx, 0x8000
  F8BA:0424  81eb0010       sub bx, 0x1000
  F8BA:0428  eb0a           jmp loc_F8BA_0434
loc_F8BA_042A:
  F8BA:042A  d1e3           shl bx, 1
  F8BA:042C  d1e3           shl bx, 1
  F8BA:042E  d1e3           shl bx, 1
  F8BA:0430  8bcb           mov cx, bx
  F8BA:0432  2bdb           sub bx, bx
loc_F8BA_0434:
  F8BA:0434  2bc0           sub ax, ax
  F8BA:0436  f3ab           rep stosw word ptr es:[di], ax
  F8BA:0438  83fb00         cmp bx, 0
  F8BA:043B  740c           je loc_F8BA_0449
  F8BA:043D  8cc0           mov ax, es
  F8BA:043F  050010         add ax, 0x1000
  F8BA:0442  8ec0           mov es, ax
  F8BA:0444  bf0000         mov di, 0
  F8BA:0447  ebd2           jmp loc_F8BA_041B
loc_F8BA_0449:
  F8BA:0449  c3             ret 

; ---------------- divide_error   linear F8FEA
; C library
; called from F8BA:031F
divide_error:
  F8BA:044A  b90400         mov cx, 4
  F8BA:044D  33c0           xor ax, ax
  F8BA:044F  8bf8           mov di, ax
  F8BA:0451  1e             push ds
  F8BA:0452  07             pop es
  F8BA:0453  f3af           repe scasw ax, word ptr es:[di]
  F8BA:0455  7414           je loc_F8BA_046B
  F8BA:0457  33c0           xor ax, ax
  F8BA:0459  50             push ax
  F8BA:045A  b84300         mov ax, 0x43                           ; text_divide
  F8BA:045D  50             push ax
  F8BA:045E  1e             push ds
  F8BA:045F  b8de12         mov ax, 0x12de
  F8BA:0462  50             push ax
  F8BA:0463  9a0600eaf9     lcall dos_exit
  F8BA:0468  83c408         add sp, 8
loc_F8BA_046B:
  F8BA:046B  cb             retf 

; ---------------- write_message   linear F900C
; C library
; called from F993:038A
write_message:
  F8BA:046C  55             push bp
  F8BA:046D  8bec           mov bp, sp
  F8BA:046F  57             push di
  F8BA:0470  56             push si
  F8BA:0471  1e             push ds
  F8BA:0472  8b4e0e         mov cx, word ptr [bp + 0xe]
  F8BA:0475  8b7e0c         mov di, word ptr [bp + 0xc]
  F8BA:0478  8e460a         mov es, word ptr [bp + 0xa]
  F8BA:047B  8b7608         mov si, word ptr [bp + 8]
  F8BA:047E  8e5e06         mov ds, word ptr [bp + 6]
  F8BA:0481  d1e9           shr cx, 1
  F8BA:0483  f3a5           rep movsw word ptr es:[di], word ptr [si]
  F8BA:0485  7301           jae loc_F8BA_0488
  F8BA:0487  a4             movsb byte ptr es:[di], byte ptr [si]
loc_F8BA_0488:
  F8BA:0488  1f             pop ds
  F8BA:0489  5e             pop si
  F8BA:048A  5f             pop di
  F8BA:048B  5d             pop bp
  F8BA:048C  cb             retf 

; ---------------- c_lib_ret_1   linear F902D
; called from F993:015F, F993:0556
c_lib_ret_1:
  F8BA:048D  55             push bp
  F8BA:048E  8bec           mov bp, sp
  F8BA:0490  b80300         mov ax, 3
  F8BA:0493  5d             pop bp
  F8BA:0494  cb             retf 

; ---------------- c_lib_ret_2   linear F9035
; called from F993:001A
c_lib_ret_2:
  F8BA:0495  55             push bp
  F8BA:0496  8bec           mov bp, sp
  F8BA:0498  b80000         mov ax, 0
  F8BA:049B  baeef9         mov dx, 0xf9ee
  F8BA:049E  5d             pop bp
  F8BA:049F  cb             retf 

; ---------------- c_lib_unused_halt   linear F9040
; Never used. HLT
; called from nowhere directly
c_lib_unused_halt:
  F8BA:04A0  55             push bp
  F8BA:04A1  8bec           mov bp, sp
  F8BA:04A3  f4             hlt 
  F9044  .data 5d cb                                            ].

; ---------------- strncpy   linear F9046
; C library
; called from F000:20A1, F000:20B4, F000:20CA
strncpy:
  F8BA:04A6  55             push bp
  F8BA:04A7  8bec           mov bp, sp
  F8BA:04A9  1e             push ds
  F8BA:04AA  57             push di
  F8BA:04AB  56             push si
  F8BA:04AC  c47e0a         les di, ptr [bp + 0xa]
  F8BA:04AF  33c0           xor ax, ax
  F8BA:04B1  8b560e         mov dx, word ptr [bp + 0xe]
  F8BA:04B4  8bca           mov cx, dx
  F8BA:04B6  f2ae           repne scasb al, byte ptr es:[di]
  F8BA:04B8  2bd1           sub dx, cx
  F8BA:04BA  87ca           xchg dx, cx
  F8BA:04BC  c47e06         les di, ptr [bp + 6]
  F8BA:04BF  8bdf           mov bx, di
  F8BA:04C1  c5760a         lds si, ptr [bp + 0xa]
  F8BA:04C4  d1e9           shr cx, 1
  F8BA:04C6  f3a5           rep movsw word ptr es:[di], word ptr [si]
  F8BA:04C8  7301           jae loc_F8BA_04CB
  F8BA:04CA  a4             movsb byte ptr es:[di], byte ptr [si]
loc_F8BA_04CB:
  F8BA:04CB  8bca           mov cx, dx
  F8BA:04CD  d1e9           shr cx, 1
  F8BA:04CF  f3ab           rep stosw word ptr es:[di], ax
  F8BA:04D1  7301           jae loc_F8BA_04D4
  F8BA:04D3  aa             stosb byte ptr es:[di], al
loc_F8BA_04D4:
  F8BA:04D4  8bc3           mov ax, bx
  F8BA:04D6  8cc2           mov dx, es
  F8BA:04D8  5e             pop si
  F8BA:04D9  5f             pop di
  F8BA:04DA  1f             pop ds
  F8BA:04DB  5d             pop bp
  F8BA:04DC  cb             retf 

; ---------------- memcpy   linear F907D
; C library
; called from F000:189D, F000:18BB, F000:18D9, F000:18F7, F000:1915, F000:1933, F000:1950, F000:196D, F000:198A, F000:19A7, F2B8:04F7, F5D9:06D6 and 2 more
memcpy:
  F8BA:04DD  55             push bp
  F8BA:04DE  8bec           mov bp, sp
  F8BA:04E0  1e             push ds
  F8BA:04E1  57             push di
  F8BA:04E2  56             push si
  F8BA:04E3  c47e06         les di, ptr [bp + 6]
  F8BA:04E6  8bc7           mov ax, di
  F8BA:04E8  8cc2           mov dx, es
  F8BA:04EA  c5760a         lds si, ptr [bp + 0xa]
  F8BA:04ED  8b4e0e         mov cx, word ptr [bp + 0xe]
  F8BA:04F0  d1e9           shr cx, 1
  F8BA:04F2  f3a5           rep movsw word ptr es:[di], word ptr [si]
  F8BA:04F4  7301           jae loc_F8BA_04F7
  F8BA:04F6  a4             movsb byte ptr es:[di], byte ptr [si]
loc_F8BA_04F7:
  F8BA:04F7  5e             pop si
  F8BA:04F8  5f             pop di
  F8BA:04F9  1f             pop ds
  F8BA:04FA  5d             pop bp
  F8BA:04FB  cb             retf 
  F909C  .data 46 6c 6f 61 74 69 6e 67 20 70 6f 69 6e 74 20 6c  Floating point l
  F90AC  .data 69 62 72 61 72 79 20 6e 6f 74 20 6c 6f 61 64 65  ibrary not loade
  F90BC  .data 64 0a 00                                         d..

; ---------------- c_lib_unused_2   linear F90BF
; never used
; called from nowhere directly
c_lib_unused_2:
  F8BA:051F  55             push bp
  F8BA:0520  8bec           mov bp, sp
  F8BA:0522  b80100         mov ax, 1
  F8BA:0525  50             push ax
  F8BA:0526  b022           mov al, 0x22
  F8BA:0528  50             push ax
  F8BA:0529  b80c00         mov ax, 0xc
  F8BA:052C  0e             push cs
  F8BA:052D  50             push ax
  F8BA:052E  9a0600eaf9     lcall dos_exit
  F8BA:0533  9a2f000df9     lcall c_lib_unused_3
  F8BA:0538  8be5           mov sp, bp
  F8BA:053A  5d             pop bp
  F8BA:053B  cb             retf 
  F90DC  .data 46 6c 6f 61 74 69 6e 67 20 70 6f 69 6e 74 20 6c  Floating point l
  F90EC  .data 69 62 72 61 72 79 20 6e 6f 74 20 6c 6f 61 64 65  ibrary not loade
  F90FC  .data 64 0a 00                                         d..

; ---------------- c_lib_unused_3   linear F90FF
; never used
; called from F8BA:0533
c_lib_unused_3:
  F90D:002F  55             push bp
  F90D:0030  8bec           mov bp, sp
  F90D:0032  b80100         mov ax, 1
  F90D:0035  50             push ax
  F90D:0036  b022           mov al, 0x22
  F90D:0038  50             push ax
  F90D:0039  b80c00         mov ax, 0xc
  F90D:003C  0e             push cs
  F90D:003D  50             push ax
  F90D:003E  9a0600eaf9     lcall dos_exit
  F90D:0043  8be5           mov sp, bp
  F90D:0045  5d             pop bp
  F90D:0046  cb             retf 
  F9117  .data ff                                               .

; ---------------- call_main   linear F9118
; C library: heap, arguments, main
; called from F8BA:03D9
call_main:
  F911:0008  55             push bp
  F911:0009  8bec           mov bp, sp
  F911:000B  c706242c0100   mov word ptr [0x2c24], 1
  F911:0011  c706262c0000   mov word ptr [0x2c26], 0
  F911:0017  b8542c         mov ax, 0x2c54
  F911:001A  8cda           mov dx, ds
  F911:001C  a3542c         mov word ptr [0x2c54], ax
  F911:001F  8916562c       mov word ptr [0x2c56], dx
  F911:0023  a35a2c         mov word ptr [0x2c5a], ax              ; c_heap_variables
  F911:0026  89165c2c       mov word ptr [0x2c5c], dx
  F911:002A  c606392b00     mov byte ptr [0x2b39], 0
  F911:002F  c606382b05     mov byte ptr [0x2b38], 5
  F911:0034  c606452b01     mov byte ptr [0x2b45], 1
  F911:0039  c606442b06     mov byte ptr [0x2b44], 6
  F911:003E  c606512b02     mov byte ptr [0x2b51], 2
  F911:0043  c606502b06     mov byte ptr [0x2b50], 6
  F911:0048  c6065d2b03     mov byte ptr [0x2b5d], 3
  F911:004D  c6065c2b07     mov byte ptr [0x2b5c], 7
  F911:0052  c606692b04     mov byte ptr [0x2b69], 4
  F911:0057  c606682b06     mov byte ptr [0x2b68], 6
  F911:005C  2bc0           sub ax, ax
  F911:005E  a38c2a         mov word ptr [0x2a8c], ax
  F911:0061  a38e2a         mov word ptr [0x2a8e], ax
  F911:0064  ff362c2b       push word ptr [0x2b2c]
  F911:0068  ff362a2b       push word ptr [0x2b2a]
  F911:006C  b88c2a         mov ax, 0x2a8c
  F911:006F  1e             push ds
  F911:0070  50             push ax
  F911:0071  ff368a2a       push word ptr [0x2a8a]                 ; c_library_variables
  F911:0075  9a962100f0     lcall main
  F911:007A  83c40a         add sp, 0xa
  F911:007D  50             push ax
  F911:007E  9a080019f9     lcall exit
  F911:0083  8be5           mov sp, bp
  F911:0085  5d             pop bp
  F911:0086  cb             retf 
  F9197  .data ff                                               .

; ---------------- exit   linear F9198
; C library. main never returns
; called from F8BA:03DF, F911:007E
exit:
  F919:0008  55             push bp
  F919:0009  8bec           mov bp, sp
  F919:000B  56             push si
  F919:000C  57             push di
  F919:000D  9a2f008ff9     lcall run_atexit
  F919:0012  2bf6           sub si, si
  F919:0014  bf2e2b         mov di, 0x2b2e
loc_F919_0017:
  F919:0017  f6450a03       test byte ptr [di + 0xa], 3
  F919:001B  740c           je loc_F919_0029
  F919:001D  8bc7           mov ax, di
  F919:001F  1e             push ds
  F919:0020  50             push ax
  F919:0021  9a00001df9     lcall run_exit_list
  F919:0026  83c404         add sp, 4
loc_F919_0029:
  F919:0029  83c70c         add di, 0xc
  F919:002C  46             inc si
  F919:002D  83fe14         cmp si, 0x14
  F919:0030  7ce5           jl loc_F919_0017
  F919:0032  ff7606         push word ptr [bp + 6]
  F919:0035  9a1c03baf8     lcall abort_message
  F919:003A  44             inc sp
  F919:003B  44             inc sp
  F919:003C  5f             pop di
  F919:003D  5e             pop si
  F919:003E  5d             pop bp
  F919:003F  cb             retf 

; ---------------- run_exit_list   linear F91D0
; C library
; called from F919:0021
run_exit_list:
  F91D:0000  55             push bp
  F91D:0001  8bec           mov bp, sp
  F91D:0003  56             push si
  F91D:0004  2bf6           sub si, si
  F91D:0006  c45e06         les bx, ptr [bp + 6]
  F91D:0009  26f6470a03     test byte ptr es:[bx + 0xa], 3
  F91D:000E  7506           jne loc_F91D_0016
  F91D:0010  b8ffff         mov ax, 0xffff
  F91D:0013  e98000         jmp loc_F91D_0096
loc_F91D_0016:
  F91D:0016  c45e06         les bx, ptr [bp + 6]
  F91D:0019  26f6470a02     test byte ptr es:[bx + 0xa], 2
  F91D:001E  7410           je loc_F91D_0030
  F91D:0020  ff7608         push word ptr [bp + 8]
  F91D:0023  ff7606         push word ptr [bp + 6]
  F91D:0026  9a080084f9     lcall flush_all
  F91D:002B  83c404         add sp, 4
  F91D:002E  8bf0           mov si, ax
loc_F91D_0030:
  F91D:0030  c45e06         les bx, ptr [bp + 6]
  F91D:0033  26f6470a08     test byte ptr es:[bx + 0xa], 8
  F91D:0038  7418           je loc_F91D_0052
  F91D:003A  26ff7708       push word ptr es:[bx + 8]
  F91D:003E  26ff7706       push word ptr es:[bx + 6]
  F91D:0042  9af10126f9     lcall free
  F91D:0047  83c404         add sp, 4
  F91D:004A  c45e06         les bx, ptr [bp + 6]
  F91D:004D  2680670af7     and byte ptr es:[bx + 0xa], 0xf7
loc_F91D_0052:
  F91D:0052  c45e06         les bx, ptr [bp + 6]
  F91D:0055  268a470b       mov al, byte ptr es:[bx + 0xb]
  F91D:0059  98             cwde 
  F91D:005A  50             push ax
  F91D:005B  9a0a0026f9     lcall c_lib_ret_3
  F91D:0060  44             inc sp
  F91D:0061  44             inc sp
  F91D:0062  3dffff         cmp ax, 0xffff
  F91D:0065  7503           jne loc_F91D_006A
  F91D:0067  beffff         mov si, 0xffff
loc_F91D_006A:
  F91D:006A  c45e06         les bx, ptr [bp + 6]
  F91D:006D  2bc0           sub ax, ax
  F91D:006F  26894706       mov word ptr es:[bx + 6], ax
  F91D:0073  26894708       mov word ptr es:[bx + 8], ax
  F91D:0077  c45e06         les bx, ptr [bp + 6]
  F91D:007A  26c747040000   mov word ptr es:[bx + 4], 0
  F91D:0080  c45e06         les bx, ptr [bp + 6]
  F91D:0083  2bc0           sub ax, ax
  F91D:0085  268907         mov word ptr es:[bx], ax
  F91D:0088  26894702       mov word ptr es:[bx + 2], ax
  F91D:008C  c45e06         les bx, ptr [bp + 6]
  F91D:008F  26c6470a00     mov byte ptr es:[bx + 0xa], 0
  F91D:0094  8bc6           mov ax, si
loc_F91D_0096:
  F91D:0096  5e             pop si
  F91D:0097  5d             pop bp
  F91D:0098  cb             retf 
  F9269  .data ff                                               .

; ---------------- c_lib_ret_3   linear F926A
; called from F91D:005B
c_lib_ret_3:
  F926:000A  2bc0           sub ax, ax
  F926:000C  cb             retf 
  F926D  .data ff                                               .

; ---------------- heap_lock   linear F926E
; C library
; called from F926:00DE, F926:013D, F926:0159, F926:016A, F926:01B3, F926:0209, F926:0238, F926:024B, F926:0264, F926:0273, F926:0292, F926:02A5 and 24 more
heap_lock:
  F926:000E  55             push bp
  F926:000F  8bec           mov bp, sp
  F926:0011  8b4606         mov ax, word ptr [bp + 6]
  F926:0014  8b5608         mov dx, word ptr [bp + 8]
  F926:0017  b90c00         mov cx, 0xc
loc_F926_001A:
  F926:001A  d1ea           shr dx, 1
  F926:001C  d1d8           rcr ax, 1
  F926:001E  e2fa           loop loc_F926_001A
  F926:0020  24f0           and al, 0xf0
  F926:0022  81e20f00       and dx, 0xf
  F926:0026  034606         add ax, word ptr [bp + 6]
  F926:0029  83d200         adc dx, 0
  F926:002C  5d             pop bp
  F926:002D  cb             retf 

; ---------------- heap_unlock   linear F928E
; C library
; called from F926:00E7, F926:0146, F926:01BC, F926:0218, F926:0342, F926:036C
heap_unlock:
  F926:002E  55             push bp
  F926:002F  8bec           mov bp, sp
  F926:0031  8b4606         mov ax, word ptr [bp + 6]
  F926:0034  250f00         and ax, 0xf
  F926:0037  2bd2           sub dx, dx
  F926:0039  52             push dx
  F926:003A  50             push ax
  F926:003B  8b4606         mov ax, word ptr [bp + 6]
  F926:003E  8b5608         mov dx, word ptr [bp + 8]
  F926:0041  24f0           and al, 0xf0
  F926:0043  81e20f00       and dx, 0xf
  F926:0047  b90c00         mov cx, 0xc
loc_F926_004A:
  F926:004A  d1e0           shl ax, 1
  F926:004C  d1d2           rcl dx, 1
  F926:004E  e2fa           loop loc_F926_004A
  F926:0050  59             pop cx
  F926:0051  0bc1           or ax, cx
  F926:0053  59             pop cx
  F926:0054  0bd1           or dx, cx
  F926:0056  5d             pop bp
  F926:0057  cb             retf 

; ---------------- malloc_unused   linear F92B8
; C library, never used
; called from nowhere directly
malloc_unused:
  F926:0058  55             push bp
  F926:0059  8bec           mov bp, sp
  F926:005B  83ec08         sub sp, 8
  F926:005E  56             push si
  F926:005F  57             push di
  F926:0060  837e0600       cmp word ptr [bp + 6], 0
  F926:0064  7503           jne loc_F926_0069
  F926:0066  e97e01         jmp loc_F926_01E7
loc_F926_0069:
  F926:0069  837e06e9       cmp word ptr [bp + 6], -0x17
  F926:006D  7603           jbe loc_F926_0072
  F926:006F  e97501         jmp loc_F926_01E7
loc_F926_0072:
  F926:0072  8b4606         mov ax, word ptr [bp + 6]
  F926:0075  050500         add ax, 5
  F926:0078  2bd2           sub dx, dx
  F926:007A  b90600         mov cx, 6
  F926:007D  f7f1           div cx
  F926:007F  40             inc ax
  F926:0080  8bf0           mov si, ax
  F926:0082  c41e5a2c       les bx, ptr [0x2c5a]                   ; c_heap_variables
  F926:0086  895ef8         mov word ptr [bp - 8], bx
  F926:0089  8c46fa         mov word ptr [bp - 6], es
  F926:008C  803e5e2c00     cmp byte ptr [0x2c5e], 0
  F926:0091  7403           je loc_F926_0096
  F926:0093  e95101         jmp loc_F926_01E7
loc_F926_0096:
  F926:0096  c45ef8         les bx, ptr [bp - 8]
loc_F926_0099:
  F926:0099  268b07         mov ax, word ptr es:[bx]
  F926:009C  268b5702       mov dx, word ptr es:[bx + 2]
  F926:00A0  8946fc         mov word ptr [bp - 4], ax
  F926:00A3  8956fe         mov word ptr [bp - 2], dx
  F926:00A6  c45efc         les bx, ptr [bp - 4]
  F926:00A9  26397704       cmp word ptr es:[bx + 4], si
  F926:00AD  7303           jae loc_F926_00B2
  F926:00AF  e9a000         jmp loc_F926_0152
loc_F926_00B2:
  F926:00B2  8d4402         lea ax, [si + 2]
  F926:00B5  c45efc         les bx, ptr [bp - 4]
  F926:00B8  26394704       cmp word ptr es:[bx + 4], ax
  F926:00BC  7713           ja loc_F926_00D1
  F926:00BE  268b07         mov ax, word ptr es:[bx]
  F926:00C1  268b5702       mov dx, word ptr es:[bx + 2]
  F926:00C5  c45ef8         les bx, ptr [bp - 8]
  F926:00C8  268907         mov word ptr es:[bx], ax
  F926:00CB  26895702       mov word ptr es:[bx + 2], dx
  F926:00CF  eb5a           jmp loc_F926_012B
loc_F926_00D1:
  F926:00D1  b80600         mov ax, 6
  F926:00D4  f7e6           mul si
  F926:00D6  50             push ax
  F926:00D7  ff76fe         push word ptr [bp - 2]
  F926:00DA  ff76fc         push word ptr [bp - 4]
  F926:00DD  0e             push cs
  F926:00DE  e82dff         call heap_lock
  F926:00E1  83c404         add sp, 4
  F926:00E4  52             push dx
  F926:00E5  50             push ax
  F926:00E6  0e             push cs
  F926:00E7  e844ff         call heap_unlock
  F926:00EA  83c404         add sp, 4
  F926:00ED  59             pop cx
  F926:00EE  03c1           add ax, cx
  F926:00F0  c45ef8         les bx, ptr [bp - 8]
  F926:00F3  268907         mov word ptr es:[bx], ax
  F926:00F6  26895702       mov word ptr es:[bx + 2], dx
  F926:00FA  c45efc         les bx, ptr [bp - 4]
  F926:00FD  268b4704       mov ax, word ptr es:[bx + 4]
  F926:0101  2bc6           sub ax, si
  F926:0103  c45ef8         les bx, ptr [bp - 8]
  F926:0106  26c41f         les bx, ptr es:[bx]
  F926:0109  26894704       mov word ptr es:[bx + 4], ax
  F926:010D  c45efc         les bx, ptr [bp - 4]
  F926:0110  268b07         mov ax, word ptr es:[bx]
  F926:0113  268b5702       mov dx, word ptr es:[bx + 2]
  F926:0117  c45ef8         les bx, ptr [bp - 8]
  F926:011A  26c41f         les bx, ptr es:[bx]
  F926:011D  268907         mov word ptr es:[bx], ax
  F926:0120  26895702       mov word ptr es:[bx + 2], dx
  F926:0124  c45efc         les bx, ptr [bp - 4]
  F926:0127  26897704       mov word ptr es:[bx + 4], si
loc_F926_012B:
  F926:012B  c45ef8         les bx, ptr [bp - 8]
  F926:012E  891e5a2c       mov word ptr [0x2c5a], bx              ; c_heap_variables
  F926:0132  8c065c2c       mov word ptr [0x2c5c], es
  F926:0136  ff76fe         push word ptr [bp - 2]
  F926:0139  ff76fc         push word ptr [bp - 4]
  F926:013C  0e             push cs
  F926:013D  e8cefe         call heap_lock
  F926:0140  83c404         add sp, 4
  F926:0143  52             push dx
  F926:0144  50             push ax
  F926:0145  0e             push cs
  F926:0146  e8e5fe         call heap_unlock
  F926:0149  83c404         add sp, 4
  F926:014C  050600         add ax, 6
  F926:014F  e99900         jmp loc_F926_01EB
loc_F926_0152:
  F926:0152  ff76fe         push word ptr [bp - 2]
  F926:0155  ff76fc         push word ptr [bp - 4]
  F926:0158  0e             push cs
  F926:0159  e8b2fe         call heap_lock
  F926:015C  83c404         add sp, 4
  F926:015F  50             push ax
  F926:0160  52             push dx
  F926:0161  ff365c2c       push word ptr [0x2c5c]
  F926:0165  ff365a2c       push word ptr [0x2c5a]                 ; c_heap_variables
  F926:0169  0e             push cs
  F926:016A  e8a1fe         call heap_lock
  F926:016D  83c404         add sp, 4
  F926:0170  59             pop cx
  F926:0171  3bca           cmp cx, dx
  F926:0173  59             pop cx
  F926:0174  7562           jne loc_F926_01D8
  F926:0176  3bc8           cmp cx, ax
  F926:0178  755e           jne loc_F926_01D8
  F926:017A  81fe8000       cmp si, 0x80
  F926:017E  b88000         mov ax, 0x80
  F926:0181  7202           jb loc_F926_0185
  F926:0183  8bc6           mov ax, si
loc_F926_0185:
  F926:0185  8bf8           mov di, ax
  F926:0187  b80600         mov ax, 6
  F926:018A  f7e7           mul di
  F926:018C  50             push ax
  F926:018D  9a08007cf9     lcall sbrk_unused
  F926:0192  83c402         add sp, 2
  F926:0195  8946fc         mov word ptr [bp - 4], ax
  F926:0198  8956fe         mov word ptr [bp - 2], dx
  F926:019B  83faff         cmp dx, -1
  F926:019E  7505           jne loc_F926_01A5
  F926:01A0  3dffff         cmp ax, 0xffff
  F926:01A3  7442           je loc_F926_01E7
loc_F926_01A5:
  F926:01A5  c45efc         les bx, ptr [bp - 4]
  F926:01A8  26897f04       mov word ptr es:[bx + 4], di
  F926:01AC  ff76fe         push word ptr [bp - 2]
  F926:01AF  ff76fc         push word ptr [bp - 4]
  F926:01B2  0e             push cs
  F926:01B3  e858fe         call heap_lock
  F926:01B6  83c404         add sp, 4
  F926:01B9  52             push dx
  F926:01BA  50             push ax
  F926:01BB  0e             push cs
  F926:01BC  e86ffe         call heap_unlock
  F926:01BF  83c404         add sp, 4
  F926:01C2  050600         add ax, 6
  F926:01C5  52             push dx
  F926:01C6  50             push ax
  F926:01C7  0e             push cs
  F926:01C8  e82600         call free
  F926:01CB  83c404         add sp, 4
  F926:01CE  c41e5a2c       les bx, ptr [0x2c5a]                   ; c_heap_variables
  F926:01D2  895efc         mov word ptr [bp - 4], bx
  F926:01D5  8c46fe         mov word ptr [bp - 2], es
loc_F926_01D8:
  F926:01D8  c45efc         les bx, ptr [bp - 4]
  F926:01DB  895ef8         mov word ptr [bp - 8], bx
  F926:01DE  8c46fa         mov word ptr [bp - 6], es
  F926:01E1  c45efc         les bx, ptr [bp - 4]
  F926:01E4  e9b2fe         jmp loc_F926_0099
loc_F926_01E7:
  F926:01E7  2bc0           sub ax, ax
  F926:01E9  8bd0           mov dx, ax
loc_F926_01EB:
  F926:01EB  5f             pop di
  F926:01EC  5e             pop si
  F926:01ED  8be5           mov sp, bp
  F926:01EF  5d             pop bp
  F926:01F0  cb             retf 

; ---------------- free   linear F9451
; C library, only from exit
; called from F91D:0042, F926:01C8
free:
  F926:01F1  55             push bp
  F926:01F2  8bec           mov bp, sp
  F926:01F4  83ec10         sub sp, 0x10
  F926:01F7  8b4608         mov ax, word ptr [bp + 8]
  F926:01FA  0b4606         or ax, word ptr [bp + 6]
  F926:01FD  7503           jne loc_F926_0202
  F926:01FF  e96103         jmp loc_F926_0563
loc_F926_0202:
  F926:0202  ff7608         push word ptr [bp + 8]
  F926:0205  ff7606         push word ptr [bp + 6]
  F926:0208  0e             push cs
  F926:0209  e802fe         call heap_lock
  F926:020C  83c404         add sp, 4
  F926:020F  2d0600         sub ax, 6
  F926:0212  83da00         sbb dx, 0
  F926:0215  52             push dx
  F926:0216  50             push ax
  F926:0217  0e             push cs
  F926:0218  e813fe         call heap_unlock
  F926:021B  83c404         add sp, 4
  F926:021E  8946fc         mov word ptr [bp - 4], ax
  F926:0221  8956fe         mov word ptr [bp - 2], dx
  F926:0224  c41e5a2c       les bx, ptr [0x2c5a]                   ; c_heap_variables
  F926:0228  895ef8         mov word ptr [bp - 8], bx
  F926:022B  8c46fa         mov word ptr [bp - 6], es
  F926:022E  e99600         jmp loc_F926_02C7
loc_F926_0231:
  F926:0231  ff76fa         push word ptr [bp - 6]
  F926:0234  ff76f8         push word ptr [bp - 8]
  F926:0237  0e             push cs
  F926:0238  e8d3fd         call heap_lock
  F926:023B  83c404         add sp, 4
  F926:023E  50             push ax
  F926:023F  52             push dx
  F926:0240  c45ef8         les bx, ptr [bp - 8]
  F926:0243  26ff7702       push word ptr es:[bx + 2]
  F926:0247  26ff37         push word ptr es:[bx]
  F926:024A  0e             push cs
  F926:024B  e8c0fd         call heap_lock
  F926:024E  83c404         add sp, 4
  F926:0251  59             pop cx
  F926:0252  3bca           cmp cx, dx
  F926:0254  59             pop cx
  F926:0255  7260           jb loc_F926_02B7
  F926:0257  7504           jne loc_F926_025D
  F926:0259  3bc8           cmp cx, ax
  F926:025B  725a           jb loc_F926_02B7
loc_F926_025D:
  F926:025D  ff76fe         push word ptr [bp - 2]
  F926:0260  ff76fc         push word ptr [bp - 4]
  F926:0263  0e             push cs
  F926:0264  e8a7fd         call heap_lock
  F926:0267  83c404         add sp, 4
  F926:026A  50             push ax
  F926:026B  52             push dx
  F926:026C  ff76fa         push word ptr [bp - 6]
  F926:026F  ff76f8         push word ptr [bp - 8]
  F926:0272  0e             push cs
  F926:0273  e898fd         call heap_lock
  F926:0276  83c404         add sp, 4
  F926:0279  59             pop cx
  F926:027A  3bca           cmp cx, dx
  F926:027C  59             pop cx
  F926:027D  7603           jbe loc_F926_0282
  F926:027F  e9a500         jmp loc_F926_0327
loc_F926_0282:
  F926:0282  7507           jne loc_F926_028B
  F926:0284  3bc8           cmp cx, ax
  F926:0286  7203           jb loc_F926_028B
  F926:0288  e99c00         jmp loc_F926_0327
loc_F926_028B:
  F926:028B  ff76fe         push word ptr [bp - 2]
  F926:028E  ff76fc         push word ptr [bp - 4]
  F926:0291  0e             push cs
  F926:0292  e879fd         call heap_lock
  F926:0295  83c404         add sp, 4
  F926:0298  50             push ax
  F926:0299  52             push dx
  F926:029A  c45ef8         les bx, ptr [bp - 8]
  F926:029D  26ff7702       push word ptr es:[bx + 2]
  F926:02A1  26ff37         push word ptr es:[bx]
  F926:02A4  0e             push cs
  F926:02A5  e866fd         call heap_lock
  F926:02A8  83c404         add sp, 4
  F926:02AB  59             pop cx
  F926:02AC  3bca           cmp cx, dx
  F926:02AE  59             pop cx
  F926:02AF  7706           ja loc_F926_02B7
  F926:02B1  7574           jne loc_F926_0327
  F926:02B3  3bc8           cmp cx, ax
  F926:02B5  7670           jbe loc_F926_0327
loc_F926_02B7:
  F926:02B7  c45ef8         les bx, ptr [bp - 8]
  F926:02BA  268b07         mov ax, word ptr es:[bx]
  F926:02BD  268b5702       mov dx, word ptr es:[bx + 2]
  F926:02C1  8946f8         mov word ptr [bp - 8], ax
  F926:02C4  8956fa         mov word ptr [bp - 6], dx
loc_F926_02C7:
  F926:02C7  ff76fe         push word ptr [bp - 2]
  F926:02CA  ff76fc         push word ptr [bp - 4]
  F926:02CD  0e             push cs
  F926:02CE  e83dfd         call heap_lock
  F926:02D1  83c404         add sp, 4
  F926:02D4  50             push ax
  F926:02D5  52             push dx
  F926:02D6  ff76fa         push word ptr [bp - 6]
  F926:02D9  ff76f8         push word ptr [bp - 8]
  F926:02DC  0e             push cs
  F926:02DD  e82efd         call heap_lock
  F926:02E0  83c404         add sp, 4
  F926:02E3  59             pop cx
  F926:02E4  3bca           cmp cx, dx
  F926:02E6  59             pop cx
  F926:02E7  7303           jae loc_F926_02EC
  F926:02E9  e945ff         jmp loc_F926_0231
loc_F926_02EC:
  F926:02EC  7507           jne loc_F926_02F5
  F926:02EE  3bc8           cmp cx, ax
  F926:02F0  7303           jae loc_F926_02F5
  F926:02F2  e93cff         jmp loc_F926_0231
loc_F926_02F5:
  F926:02F5  ff76fe         push word ptr [bp - 2]
  F926:02F8  ff76fc         push word ptr [bp - 4]
  F926:02FB  0e             push cs
  F926:02FC  e80ffd         call heap_lock
  F926:02FF  83c404         add sp, 4
  F926:0302  50             push ax
  F926:0303  52             push dx
  F926:0304  c45ef8         les bx, ptr [bp - 8]
  F926:0307  26ff7702       push word ptr es:[bx + 2]
  F926:030B  26ff37         push word ptr es:[bx]
  F926:030E  0e             push cs
  F926:030F  e8fcfc         call heap_lock
  F926:0312  83c404         add sp, 4
  F926:0315  59             pop cx
  F926:0316  3bca           cmp cx, dx
  F926:0318  59             pop cx
  F926:0319  7603           jbe loc_F926_031E
  F926:031B  e913ff         jmp loc_F926_0231
loc_F926_031E:
  F926:031E  7507           jne loc_F926_0327
  F926:0320  3bc8           cmp cx, ax
  F926:0322  7603           jbe loc_F926_0327
  F926:0324  e90aff         jmp loc_F926_0231
loc_F926_0327:
  F926:0327  c45efc         les bx, ptr [bp - 4]
  F926:032A  b80600         mov ax, 6
  F926:032D  26f76704       mul word ptr es:[bx + 4]
  F926:0331  50             push ax
  F926:0332  ff76fe         push word ptr [bp - 2]
  F926:0335  ff76fc         push word ptr [bp - 4]
  F926:0338  0e             push cs
  F926:0339  e8d2fc         call heap_lock
  F926:033C  83c404         add sp, 4
  F926:033F  52             push dx
  F926:0340  50             push ax
  F926:0341  0e             push cs
  F926:0342  e8e9fc         call heap_unlock
  F926:0345  83c404         add sp, 4
  F926:0348  59             pop cx
  F926:0349  03c1           add ax, cx
  F926:034B  8946f4         mov word ptr [bp - 0xc], ax
  F926:034E  8956f6         mov word ptr [bp - 0xa], dx
  F926:0351  c45ef8         les bx, ptr [bp - 8]
  F926:0354  b80600         mov ax, 6
  F926:0357  26f76704       mul word ptr es:[bx + 4]
  F926:035B  50             push ax
  F926:035C  ff76fa         push word ptr [bp - 6]
  F926:035F  ff76f8         push word ptr [bp - 8]
  F926:0362  0e             push cs
  F926:0363  e8a8fc         call heap_lock
  F926:0366  83c404         add sp, 4
  F926:0369  52             push dx
  F926:036A  50             push ax
  F926:036B  0e             push cs
  F926:036C  e8bffc         call heap_unlock
  F926:036F  83c404         add sp, 4
  F926:0372  59             pop cx
  F926:0373  03c1           add ax, cx
  F926:0375  8946f0         mov word ptr [bp - 0x10], ax
  F926:0378  8956f2         mov word ptr [bp - 0xe], dx
  F926:037B  ff76fe         push word ptr [bp - 2]
  F926:037E  ff76fc         push word ptr [bp - 4]
  F926:0381  0e             push cs
  F926:0382  e889fc         call heap_lock
  F926:0385  83c404         add sp, 4
  F926:0388  50             push ax
  F926:0389  52             push dx
  F926:038A  ff76f2         push word ptr [bp - 0xe]
  F926:038D  ff76f0         push word ptr [bp - 0x10]
  F926:0390  0e             push cs
  F926:0391  e87afc         call heap_lock
  F926:0394  83c404         add sp, 4
  F926:0397  59             pop cx
  F926:0398  3bca           cmp cx, dx
  F926:039A  59             pop cx
  F926:039B  772e           ja loc_F926_03CB
  F926:039D  7504           jne loc_F926_03A3
  F926:039F  3bc8           cmp cx, ax
  F926:03A1  7328           jae loc_F926_03CB
loc_F926_03A3:
  F926:03A3  ff76f6         push word ptr [bp - 0xa]
  F926:03A6  ff76f4         push word ptr [bp - 0xc]
  F926:03A9  0e             push cs
  F926:03AA  e861fc         call heap_lock
  F926:03AD  83c404         add sp, 4
  F926:03B0  50             push ax
  F926:03B1  52             push dx
  F926:03B2  ff76f2         push word ptr [bp - 0xe]
  F926:03B5  ff76f0         push word ptr [bp - 0x10]
  F926:03B8  0e             push cs
  F926:03B9  e852fc         call heap_lock
  F926:03BC  83c404         add sp, 4
  F926:03BF  59             pop cx
  F926:03C0  3bca           cmp cx, dx
  F926:03C2  59             pop cx
  F926:03C3  775e           ja loc_F926_0423
  F926:03C5  7504           jne loc_F926_03CB
  F926:03C7  3bc8           cmp cx, ax
  F926:03C9  7758           ja loc_F926_0423
loc_F926_03CB:
  F926:03CB  ff76fe         push word ptr [bp - 2]
  F926:03CE  ff76fc         push word ptr [bp - 4]
  F926:03D1  0e             push cs
  F926:03D2  e839fc         call heap_lock
  F926:03D5  83c404         add sp, 4
  F926:03D8  50             push ax
  F926:03D9  52             push dx
  F926:03DA  c45ef8         les bx, ptr [bp - 8]
  F926:03DD  26ff7702       push word ptr es:[bx + 2]
  F926:03E1  26ff37         push word ptr es:[bx]
  F926:03E4  0e             push cs
  F926:03E5  e826fc         call heap_lock
  F926:03E8  83c404         add sp, 4
  F926:03EB  59             pop cx
  F926:03EC  3bca           cmp cx, dx
  F926:03EE  59             pop cx
  F926:03EF  773a           ja loc_F926_042B
  F926:03F1  7504           jne loc_F926_03F7
  F926:03F3  3bc8           cmp cx, ax
  F926:03F5  7334           jae loc_F926_042B
loc_F926_03F7:
  F926:03F7  ff76f6         push word ptr [bp - 0xa]
  F926:03FA  ff76f4         push word ptr [bp - 0xc]
  F926:03FD  0e             push cs
  F926:03FE  e80dfc         call heap_lock
  F926:0401  83c404         add sp, 4
  F926:0404  50             push ax
  F926:0405  52             push dx
  F926:0406  c45ef8         les bx, ptr [bp - 8]
  F926:0409  26ff7702       push word ptr es:[bx + 2]
  F926:040D  26ff37         push word ptr es:[bx]
  F926:0410  0e             push cs
  F926:0411  e8fafb         call heap_lock
  F926:0414  83c404         add sp, 4
  F926:0417  59             pop cx
  F926:0418  3bca           cmp cx, dx
  F926:041A  59             pop cx
  F926:041B  720e           jb loc_F926_042B
  F926:041D  7504           jne loc_F926_0423
  F926:041F  3bc8           cmp cx, ax
  F926:0421  7608           jbe loc_F926_042B
loc_F926_0423:
  F926:0423  c6065e2c01     mov byte ptr [0x2c5e], 1
  F926:0428  e93801         jmp loc_F926_0563
loc_F926_042B:
  F926:042B  ff76fe         push word ptr [bp - 2]
  F926:042E  ff76fc         push word ptr [bp - 4]
  F926:0431  0e             push cs
  F926:0432  e8d9fb         call heap_lock
  F926:0435  83c404         add sp, 4
  F926:0438  50             push ax
  F926:0439  52             push dx
  F926:043A  c45ef8         les bx, ptr [bp - 8]
  F926:043D  26ff7702       push word ptr es:[bx + 2]
  F926:0441  26ff37         push word ptr es:[bx]
  F926:0444  0e             push cs
  F926:0445  e8c6fb         call heap_lock
  F926:0448  83c404         add sp, 4
  F926:044B  59             pop cx
  F926:044C  3bca           cmp cx, dx
  F926:044E  59             pop cx
  F926:044F  7507           jne loc_F926_0458
  F926:0451  3bc8           cmp cx, ax
  F926:0453  7503           jne loc_F926_0458
  F926:0455  e90001         jmp loc_F926_0558
loc_F926_0458:
  F926:0458  ff76fe         push word ptr [bp - 2]
  F926:045B  ff76fc         push word ptr [bp - 4]
  F926:045E  0e             push cs
  F926:045F  e8acfb         call heap_lock
  F926:0462  83c404         add sp, 4
  F926:0465  50             push ax
  F926:0466  52             push dx
  F926:0467  ff76fa         push word ptr [bp - 6]
  F926:046A  ff76f8         push word ptr [bp - 8]
  F926:046D  0e             push cs
  F926:046E  e89dfb         call heap_lock
  F926:0471  83c404         add sp, 4
  F926:0474  59             pop cx
  F926:0475  3bca           cmp cx, dx
  F926:0477  59             pop cx
  F926:0478  7234           jb loc_F926_04AE
  F926:047A  7504           jne loc_F926_0480
  F926:047C  3bc8           cmp cx, ax
  F926:047E  722e           jb loc_F926_04AE
loc_F926_0480:
  F926:0480  ff76f6         push word ptr [bp - 0xa]
  F926:0483  ff76f4         push word ptr [bp - 0xc]
  F926:0486  0e             push cs
  F926:0487  e884fb         call heap_lock
  F926:048A  83c404         add sp, 4
  F926:048D  50             push ax
  F926:048E  52             push dx
  F926:048F  ff76f2         push word ptr [bp - 0xe]
  F926:0492  ff76f0         push word ptr [bp - 0x10]
  F926:0495  0e             push cs
  F926:0496  e875fb         call heap_lock
  F926:0499  83c404         add sp, 4
  F926:049C  59             pop cx
  F926:049D  3bca           cmp cx, dx
  F926:049F  59             pop cx
  F926:04A0  770c           ja loc_F926_04AE
  F926:04A2  7403           je loc_F926_04A7
  F926:04A4  e9b100         jmp loc_F926_0558
loc_F926_04A7:
  F926:04A7  3bc8           cmp cx, ax
  F926:04A9  7703           ja loc_F926_04AE
  F926:04AB  e9aa00         jmp loc_F926_0558
loc_F926_04AE:
  F926:04AE  ff76f6         push word ptr [bp - 0xa]
  F926:04B1  ff76f4         push word ptr [bp - 0xc]
  F926:04B4  0e             push cs
  F926:04B5  e856fb         call heap_lock
  F926:04B8  83c404         add sp, 4
  F926:04BB  50             push ax
  F926:04BC  52             push dx
  F926:04BD  c45ef8         les bx, ptr [bp - 8]
  F926:04C0  26ff7702       push word ptr es:[bx + 2]
  F926:04C4  26ff37         push word ptr es:[bx]
  F926:04C7  0e             push cs
  F926:04C8  e843fb         call heap_lock
  F926:04CB  83c404         add sp, 4
  F926:04CE  59             pop cx
  F926:04CF  3bca           cmp cx, dx
  F926:04D1  59             pop cx
  F926:04D2  751d           jne loc_F926_04F1
  F926:04D4  3bc8           cmp cx, ax
  F926:04D6  7519           jne loc_F926_04F1
  F926:04D8  c45ef8         les bx, ptr [bp - 8]
  F926:04DB  26c41f         les bx, ptr es:[bx]
  F926:04DE  268b4704       mov ax, word ptr es:[bx + 4]
  F926:04E2  c45efc         les bx, ptr [bp - 4]
  F926:04E5  26014704       add word ptr es:[bx + 4], ax
  F926:04E9  c45ef8         les bx, ptr [bp - 8]
  F926:04EC  26c41f         les bx, ptr es:[bx]
  F926:04EF  eb03           jmp loc_F926_04F4
loc_F926_04F1:
  F926:04F1  c45ef8         les bx, ptr [bp - 8]
loc_F926_04F4:
  F926:04F4  268b07         mov ax, word ptr es:[bx]
  F926:04F7  268b5702       mov dx, word ptr es:[bx + 2]
  F926:04FB  c45efc         les bx, ptr [bp - 4]
  F926:04FE  268907         mov word ptr es:[bx], ax
  F926:0501  26895702       mov word ptr es:[bx + 2], dx
  F926:0505  ff76f2         push word ptr [bp - 0xe]
  F926:0508  ff76f0         push word ptr [bp - 0x10]
  F926:050B  0e             push cs
  F926:050C  e8fffa         call heap_lock
  F926:050F  83c404         add sp, 4
  F926:0512  50             push ax
  F926:0513  52             push dx
  F926:0514  ff76fe         push word ptr [bp - 2]
  F926:0517  ff76fc         push word ptr [bp - 4]
  F926:051A  0e             push cs
  F926:051B  e8f0fa         call heap_lock
  F926:051E  83c404         add sp, 4
  F926:0521  59             pop cx
  F926:0522  3bca           cmp cx, dx
  F926:0524  59             pop cx
  F926:0525  7521           jne loc_F926_0548
  F926:0527  3bc8           cmp cx, ax
  F926:0529  751d           jne loc_F926_0548
  F926:052B  c45efc         les bx, ptr [bp - 4]
  F926:052E  268b4704       mov ax, word ptr es:[bx + 4]
  F926:0532  c45ef8         les bx, ptr [bp - 8]
  F926:0535  26014704       add word ptr es:[bx + 4], ax
  F926:0539  c45efc         les bx, ptr [bp - 4]
  F926:053C  268b07         mov ax, word ptr es:[bx]
  F926:053F  268b5702       mov dx, word ptr es:[bx + 2]
  F926:0543  c45ef8         les bx, ptr [bp - 8]
  F926:0546  eb09           jmp loc_F926_0551
loc_F926_0548:
  F926:0548  c45ef8         les bx, ptr [bp - 8]
  F926:054B  8b46fc         mov ax, word ptr [bp - 4]
  F926:054E  8b56fe         mov dx, word ptr [bp - 2]
loc_F926_0551:
  F926:0551  268907         mov word ptr es:[bx], ax
  F926:0554  26895702       mov word ptr es:[bx + 2], dx
loc_F926_0558:
  F926:0558  c45ef8         les bx, ptr [bp - 8]
  F926:055B  891e5a2c       mov word ptr [0x2c5a], bx              ; c_heap_variables
  F926:055F  8c065c2c       mov word ptr [0x2c5c], es
loc_F926_0563:
  F926:0563  8be5           mov sp, bp
  F926:0565  5d             pop bp
  F926:0566  cb             retf 
  F97C7  .data ff                                               .

; ---------------- sbrk_unused   linear F97C8
; C library
; called from F926:018D
sbrk_unused:
  F97C:0008  55             push bp
  F97C:0009  8bec           mov bp, sp
  F97C:000B  83ec04         sub sp, 4
  F97C:000E  56             push si
  F97C:000F  8b7606         mov si, word ptr [bp + 6]
  F97C:0012  0bf6           or si, si
  F97C:0014  7509           jne loc_F97C_001F
  F97C:0016  a18012         mov ax, word ptr [0x1280]              ; heap_1
  F97C:0019  8b168212       mov dx, word ptr [0x1282]              ; heap_2
  F97C:001D  eb63           jmp loc_F97C_0082
loc_F97C_001F:
  F97C:001F  a18412         mov ax, word ptr [0x1284]              ; heap_3
  F97C:0022  8b168612       mov dx, word ptr [0x1286]              ; heap_4
  F97C:0026  0bd2           or dx, dx
  F97C:0028  7714           ja loc_F97C_003E
  F97C:002A  7504           jne loc_F97C_0030
  F97C:002C  3bc6           cmp ax, si
  F97C:002E  730e           jae loc_F97C_003E
loc_F97C_0030:
  F97C:0030  c7061e2c0c00   mov word ptr [0x2c1e], 0xc
  F97C:0036  b8ffff         mov ax, 0xffff
  F97C:0039  baffff         mov dx, 0xffff
  F97C:003C  eb44           jmp loc_F97C_0082
loc_F97C_003E:
  F97C:003E  8bc6           mov ax, si
  F97C:0040  2bd2           sub dx, dx
  F97C:0042  29068412       sub word ptr [0x1284], ax              ; heap_3
  F97C:0046  19168612       sbb word ptr [0x1286], dx              ; heap_4
  F97C:004A  c41e8012       les bx, ptr [0x1280]                   ; heap_1
  F97C:004E  895efc         mov word ptr [bp - 4], bx
  F97C:0051  8c46fe         mov word ptr [bp - 2], es
  F97C:0054  8bc6           mov ax, si
  F97C:0056  01068012       add word ptr [0x1280], ax              ; heap_1
  F97C:005A  8b0e8012       mov cx, word ptr [0x1280]              ; heap_1
  F97C:005E  8b1e8212       mov bx, word ptr [0x1282]              ; heap_2
  F97C:0062  3b4efc         cmp cx, word ptr [bp - 4]
  F97C:0065  7315           jae loc_F97C_007C
  F97C:0067  a18012         mov ax, word ptr [0x1280]              ; heap_1
  F97C:006A  8b168212       mov dx, word ptr [0x1282]              ; heap_2
  F97C:006E  050000         add ax, 0
  F97C:0071  81d20010       adc dx, 0x1000
  F97C:0075  a38012         mov word ptr [0x1280], ax              ; heap_1
  F97C:0078  89168212       mov word ptr [0x1282], dx              ; heap_2
loc_F97C_007C:
  F97C:007C  8b46fc         mov ax, word ptr [bp - 4]
  F97C:007F  8b56fe         mov dx, word ptr [bp - 2]
loc_F97C_0082:
  F97C:0082  5e             pop si
  F97C:0083  8be5           mov sp, bp
  F97C:0085  5d             pop bp
  F97C:0086  cb             retf 
  F9847  .data ff                                               .

; ---------------- flush_all   linear F9848
; C library
; called from F91D:0026
flush_all:
  F984:0008  55             push bp
  F984:0009  8bec           mov bp, sp
  F984:000B  56             push si
  F984:000C  c45e06         les bx, ptr [bp + 6]
  F984:000F  268a470a       mov al, byte ptr es:[bx + 0xa]
  F984:0013  250600         and ax, 6
  F984:0016  3d0200         cmp ax, 2
  F984:0019  7568           jne loc_F984_0083
  F984:001B  c45e06         les bx, ptr [bp + 6]
  F984:001E  268b4706       mov ax, word ptr es:[bx + 6]
  F984:0022  260b4708       or ax, word ptr es:[bx + 8]
  F984:0026  745b           je loc_F984_0083
  F984:0028  c45e06         les bx, ptr [bp + 6]
  F984:002B  268b07         mov ax, word ptr es:[bx]
  F984:002E  c45e06         les bx, ptr [bp + 6]
  F984:0031  262b4706       sub ax, word ptr es:[bx + 6]
  F984:0035  8bf0           mov si, ax
  F984:0037  0bf6           or si, si
  F984:0039  7e48           jle loc_F984_0083
  F984:003B  c45e06         les bx, ptr [bp + 6]
  F984:003E  26c747040002   mov word ptr es:[bx + 4], 0x200
  F984:0044  c45e06         les bx, ptr [bp + 6]
  F984:0047  268b4706       mov ax, word ptr es:[bx + 6]
  F984:004B  268b5708       mov dx, word ptr es:[bx + 8]
  F984:004F  c45e06         les bx, ptr [bp + 6]
  F984:0052  268907         mov word ptr es:[bx], ax
  F984:0055  26895702       mov word ptr es:[bx + 2], dx
  F984:0059  56             push si
  F984:005A  c45e06         les bx, ptr [bp + 6]
  F984:005D  26ff7708       push word ptr es:[bx + 8]
  F984:0061  26ff7706       push word ptr es:[bx + 6]
  F984:0065  268a470b       mov al, byte ptr es:[bx + 0xb]
  F984:0069  98             cwde 
  F984:006A  50             push ax
  F984:006B  9a08008cf9     lcall restore_vectors
  F984:0070  83c408         add sp, 8
  F984:0073  3bc6           cmp ax, si
  F984:0075  740c           je loc_F984_0083
  F984:0077  c45e06         les bx, ptr [bp + 6]
  F984:007A  26804f0a20     or byte ptr es:[bx + 0xa], 0x20
  F984:007F  b8ffff         mov ax, 0xffff
  F984:0082  a92bc0         test ax, 0xc02b                        ; loc_F984_0083 is inside: sub ax, ax
  F984:0085  5e             pop si
  F984:0086  5d             pop bp
  F984:0087  cb             retf 

; ---------------- restore_vectors   linear F98C8
; C library
; called from F984:006B, F9EA:0016
restore_vectors:
  F98C:0008  55             push bp
  F98C:0009  8bec           mov bp, sp
  F98C:000B  1e             push ds
  F98C:000C  b84000         mov ax, 0x40
  F98C:000F  8ed8           mov ds, ax
  F98C:0011  56             push si
  F98C:0012  8b760c         mov si, word ptr [bp + 0xc]
  F98C:0015  eb0e           jmp loc_F98C_0025
  F98D7  .data 90                                               .
loc_F98C_0018:
  F98C:0018  c45e08         les bx, ptr [bp + 8]
  F98C:001B  ff4608         inc word ptr [bp + 8]
  F98C:001E  268a07         mov al, byte ptr es:[bx]
  F98C:0021  a20a00         mov byte ptr [0xa], al                 ; c_vector_save
  F98C:0024  4e             dec si
loc_F98C_0025:
  F98C:0025  0bf6           or si, si
  F98C:0027  7402           je loc_F98C_002B
  F98C:0029  ebed           jmp loc_F98C_0018
loc_F98C_002B:
  F98C:002B  8b460c         mov ax, word ptr [bp + 0xc]
  F98C:002E  5e             pop si
  F98C:002F  1f             pop ds
  F98C:0030  5d             pop bp
  F98C:0031  cb             retf 

; ---------------- atexit_unused   linear F98F2
; C library, never used
; called from nowhere directly
atexit_unused:
  F98C:0032  55             push bp
  F98C:0033  8bec           mov bp, sp
  F98C:0035  833e102b20     cmp word ptr [0x2b10], 0x20
  F98C:003A  7505           jne loc_F98C_0041
  F98C:003C  b80100         mov ax, 1
  F98C:003F  5d             pop bp
  F98C:0040  cb             retf 
loc_F98C_0041:
  F98C:0041  8b1e102b       mov bx, word ptr [0x2b10]
  F98C:0045  ff06102b       inc word ptr [0x2b10]
  F98C:0049  d1e3           shl bx, 1
  F98C:004B  d1e3           shl bx, 1
  F98C:004D  8b4606         mov ax, word ptr [bp + 6]
  F98C:0050  8b5608         mov dx, word ptr [bp + 8]
  F98C:0053  8987902a       mov word ptr [bx + 0x2a90], ax
  F98C:0057  8997922a       mov word ptr [bx + 0x2a92], dx
  F98C:005B  2bc0           sub ax, ax
  F98C:005D  5d             pop bp
  F98C:005E  cb             retf 

; ---------------- run_atexit   linear F991F
; C library
; called from F919:000D
run_atexit:
  F98F:002F  55             push bp
  F98F:0030  8bec           mov bp, sp
  F98F:0032  eb10           jmp loc_F98F_0044
loc_F98F_0034:
  F98F:0034  ff0e102b       dec word ptr [0x2b10]
  F98F:0038  8b1e102b       mov bx, word ptr [0x2b10]
  F98F:003C  d1e3           shl bx, 1
  F98F:003E  d1e3           shl bx, 1
  F98F:0040  ff9f902a       lcall [bx + 0x2a90]
loc_F98F_0044:
  F98F:0044  833e102b00     cmp word ptr [0x2b10], 0
  F98F:0049  7fe9           jg loc_F98F_0034
  F98F:004B  5d             pop bp
  F98F:004C  cb             retf 
  F993D  .data ff                                               .

; ---------------- copy_initial_data   linear F993E
; C library: copies the start values of the data segment from ROM
; called from F8BA:034E
copy_initial_data:
  F993:000E  55             push bp
  F993:000F  8bec           mov bp, sp
  F993:0011  83ec12         sub sp, 0x12
  F993:0014  56             push si
  F993:0015  57             push di
  F993:0016  c646ef01       mov byte ptr [bp - 0x11], 1
  F993:001A  9a9504baf8     lcall c_lib_ret_2
  F993:001F  8946f0         mov word ptr [bp - 0x10], ax
  F993:0022  8956f2         mov word ptr [bp - 0xe], dx
  F993:0025  c45ef0         les bx, ptr [bp - 0x10]
  F993:0028  26803fff       cmp byte ptr es:[bx], 0xff
  F993:002C  7503           jne loc_F993_0031
  F993:002E  e98100         jmp loc_F993_00B2
loc_F993_0031:
  F993:0031  be0100         mov si, 1
  F993:0034  c45ef0         les bx, ptr [bp - 0x10]
  F993:0037  895efa         mov word ptr [bp - 6], bx
  F993:003A  8c46fc         mov word ptr [bp - 4], es
  F993:003D  eb6f           jmp loc_F993_00AE
loc_F993_003F:
  F993:003F  8d46f8         lea ax, [bp - 8]
  F993:0042  16             push ss
  F993:0043  50             push ax
  F993:0044  8d46ff         lea ax, [bp - 1]
  F993:0047  16             push ss
  F993:0048  50             push ax
  F993:0049  8d46f4         lea ax, [bp - 0xc]
  F993:004C  16             push ss
  F993:004D  50             push ax
  F993:004E  ff76fc         push word ptr [bp - 4]
  F993:0051  ff76fa         push word ptr [bp - 6]
  F993:0054  e84b03         call stdio_init
  F993:0057  83c410         add sp, 0x10
  F993:005A  8946fa         mov word ptr [bp - 6], ax
  F993:005D  8956fc         mov word ptr [bp - 4], dx
  F993:0060  8a46ff         mov al, byte ptr [bp - 1]
  F993:0063  2ae4           sub ah, ah
  F993:0065  8bf8           mov di, ax
  F993:0067  3d8400         cmp ax, 0x84
  F993:006A  740c           je loc_F993_0078
  F993:006C  3d8600         cmp ax, 0x86
  F993:006F  7418           je loc_F993_0089
  F993:0071  3dff00         cmp ax, 0xff
  F993:0074  7429           je loc_F993_009F
  F993:0076  eb2b           jmp loc_F993_00A3
loc_F993_0078:
  F993:0078  ff76f8         push word ptr [bp - 8]
  F993:007B  ff76f6         push word ptr [bp - 0xa]
  F993:007E  ff76f4         push word ptr [bp - 0xc]
  F993:0081  e83400         call set_arguments
  F993:0084  83c406         add sp, 6
  F993:0087  eb25           jmp loc_F993_00AE
loc_F993_0089:
  F993:0089  8d46ef         lea ax, [bp - 0x11]
  F993:008C  16             push ss
  F993:008D  50             push ax
  F993:008E  ff76f8         push word ptr [bp - 8]
  F993:0091  ff76f6         push word ptr [bp - 0xa]
  F993:0094  ff76f4         push word ptr [bp - 0xc]
  F993:0097  e86b00         call set_environment
  F993:009A  83c40a         add sp, 0xa
  F993:009D  eb0f           jmp loc_F993_00AE
loc_F993_009F:
  F993:009F  2bf6           sub si, si
  F993:00A1  eb0b           jmp loc_F993_00AE
loc_F993_00A3:
  F993:00A3  b80100         mov ax, 1
  F993:00A6  50             push ax
  F993:00A7  9a1c03baf8     lcall abort_message
  F993:00AC  44             inc sp
  F993:00AD  44             inc sp
loc_F993_00AE:
  F993:00AE  0bf6           or si, si
  F993:00B0  758d           jne loc_F993_003F
loc_F993_00B2:
  F993:00B2  5f             pop di
  F993:00B3  5e             pop si
  F993:00B4  8be5           mov sp, bp
  F993:00B6  5d             pop bp
  F993:00B7  cb             retf 

; ---------------- set_arguments   linear F99E8
; C library
; called from F993:0081
set_arguments:
  F993:00B8  55             push bp
  F993:00B9  8bec           mov bp, sp
  F993:00BB  4c             dec sp
  F993:00BC  4c             dec sp
  F993:00BD  56             push si
  F993:00BE  c45e04         les bx, ptr [bp + 4]
  F993:00C1  268a4701       mov al, byte ptr es:[bx + 1]
  F993:00C5  8ae0           mov ah, al
  F993:00C7  2ac0           sub al, al
  F993:00C9  c45e04         les bx, ptr [bp + 4]
  F993:00CC  268a0f         mov cl, byte ptr es:[bx]
  F993:00CF  2aed           sub ch, ch
  F993:00D1  0bc1           or ax, cx
  F993:00D3  8bf0           mov si, ax
  F993:00D5  83460402       add word ptr [bp + 4], 2
  F993:00D9  c45e04         les bx, ptr [bp + 4]
  F993:00DC  ff4604         inc word ptr [bp + 4]
  F993:00DF  268a07         mov al, byte ptr es:[bx]
  F993:00E2  2ae4           sub ah, ah
  F993:00E4  8946fe         mov word ptr [bp - 2], ax
  F993:00E7  8b4608         mov ax, word ptr [bp + 8]
  F993:00EA  2d0300         sub ax, 3
  F993:00ED  50             push ax
  F993:00EE  8d46fe         lea ax, [bp - 2]
  F993:00F1  16             push ss
  F993:00F2  50             push ax
  F993:00F3  56             push si
  F993:00F4  ff7606         push word ptr [bp + 6]
  F993:00F7  ff7604         push word ptr [bp + 4]
  F993:00FA  e85a02         call fatal_error
  F993:00FD  83c40c         add sp, 0xc
  F993:0100  5e             pop si
  F993:0101  8be5           mov sp, bp
  F993:0103  5d             pop bp
  F993:0104  c3             ret 

; ---------------- set_environment   linear F9A35
; C library
; called from F993:0097
set_environment:
  F993:0105  55             push bp
  F993:0106  8bec           mov bp, sp
  F993:0108  83ec06         sub sp, 6
  F993:010B  56             push si
  F993:010C  c45e04         les bx, ptr [bp + 4]
  F993:010F  268a4701       mov al, byte ptr es:[bx + 1]
  F993:0113  8ae0           mov ah, al
  F993:0115  2ac0           sub al, al
  F993:0117  c45e04         les bx, ptr [bp + 4]
  F993:011A  268a0f         mov cl, byte ptr es:[bx]
  F993:011D  2aed           sub ch, ch
  F993:011F  0bc1           or ax, cx
  F993:0121  8bf0           mov si, ax
  F993:0123  83460402       add word ptr [bp + 4], 2
  F993:0127  c45e04         les bx, ptr [bp + 4]
  F993:012A  ff4604         inc word ptr [bp + 4]
  F993:012D  268a07         mov al, byte ptr es:[bx]
  F993:0130  2ae4           sub ah, ah
  F993:0132  8946fe         mov word ptr [bp - 2], ax
  F993:0135  ff760c         push word ptr [bp + 0xc]
  F993:0138  ff760a         push word ptr [bp + 0xa]
  F993:013B  8d46fe         lea ax, [bp - 2]
  F993:013E  16             push ss
  F993:013F  50             push ax
  F993:0140  56             push si
  F993:0141  ff7606         push word ptr [bp + 6]
  F993:0144  ff7604         push word ptr [bp + 4]
  F993:0147  e8ae00         call parse_environment
  F993:014A  83c40e         add sp, 0xe
  F993:014D  8946fa         mov word ptr [bp - 6], ax
  F993:0150  8956fc         mov word ptr [bp - 4], dx
  F993:0153  5e             pop si
  F993:0154  8be5           mov sp, bp
  F993:0156  5d             pop bp
  F993:0157  c3             ret 

; ---------------- null_check   linear F9A88
; C library: warns when address 0 was written
; called from F993:03E6
null_check:
  F993:0158  55             push bp
  F993:0159  8bec           mov bp, sp
  F993:015B  83ec08         sub sp, 8
  F993:015E  56             push si
  F993:015F  9a8d04baf8     lcall c_lib_ret_1
  F993:0164  3d0300         cmp ax, 3
  F993:0167  740b           je loc_F993_0174
  F993:0169  b80100         mov ax, 1
  F993:016C  50             push ax
  F993:016D  9a1c03baf8     lcall abort_message
  F993:0172  44             inc sp
  F993:0173  44             inc sp
loc_F993_0174:
  F993:0174  ff4604         inc word ptr [bp + 4]
  F993:0177  c45e04         les bx, ptr [bp + 4]
  F993:017A  268a4701       mov al, byte ptr es:[bx + 1]
  F993:017E  8ae0           mov ah, al
  F993:0180  2ac0           sub al, al
  F993:0182  c45e04         les bx, ptr [bp + 4]
  F993:0185  268a0f         mov cl, byte ptr es:[bx]
  F993:0188  2aed           sub ch, ch
  F993:018A  0bc1           or ax, cx
  F993:018C  8bf0           mov si, ax
  F993:018E  83460402       add word ptr [bp + 4], 2
  F993:0192  b80100         mov ax, 1
  F993:0195  50             push ax
  F993:0196  8d46fc         lea ax, [bp - 4]
  F993:0199  16             push ss
  F993:019A  50             push ax
  F993:019B  8d46fe         lea ax, [bp - 2]
  F993:019E  16             push ss
  F993:019F  50             push ax
  F993:01A0  ff7606         push word ptr [bp + 6]
  F993:01A3  ff7604         push word ptr [bp + 4]
  F993:01A6  e81203         call find_message
  F993:01A9  8d46f8         lea ax, [bp - 8]
  F993:01AC  16             push ss
  F993:01AD  50             push ax
  F993:01AE  ff76fc         push word ptr [bp - 4]
  F993:01B1  ff76fe         push word ptr [bp - 2]
  F993:01B4  e82803         call c_lib_write
  F993:01B7  8bc6           mov ax, si
  F993:01B9  2bd2           sub dx, dx
  F993:01BB  0146f8         add word ptr [bp - 8], ax
  F993:01BE  1156fa         adc word ptr [bp - 6], dx
  F993:01C1  b80100         mov ax, 1
  F993:01C4  50             push ax
  F993:01C5  8d46fc         lea ax, [bp - 4]
  F993:01C8  16             push ss
  F993:01C9  50             push ax
  F993:01CA  8d46fe         lea ax, [bp - 2]
  F993:01CD  16             push ss
  F993:01CE  50             push ax
  F993:01CF  ff76fa         push word ptr [bp - 6]
  F993:01D2  ff76f8         push word ptr [bp - 8]
  F993:01D5  e82f03         call c_lib_putch
  F993:01D8  b80100         mov ax, 1
  F993:01DB  50             push ax
  F993:01DC  8d4604         lea ax, [bp + 4]
  F993:01DF  16             push ss
  F993:01E0  50             push ax
  F993:01E1  ff76fc         push word ptr [bp - 4]
  F993:01E4  ff76fe         push word ptr [bp - 2]
  F993:01E7  e88202         call print_error
  F993:01EA  83c42e         add sp, 0x2e
  F993:01ED  8b4604         mov ax, word ptr [bp + 4]
  F993:01F0  8b5606         mov dx, word ptr [bp + 6]
  F993:01F3  5e             pop si
  F993:01F4  8be5           mov sp, bp
  F993:01F6  5d             pop bp
  F993:01F7  c3             ret 

; ---------------- parse_environment   linear F9B28
; C library
; called from F993:0147, F993:02FE
parse_environment:
  F993:01F8  55             push bp
  F993:01F9  8bec           mov bp, sp
  F993:01FB  83ec0c         sub sp, 0xc
  F993:01FE  56             push si
  F993:01FF  57             push di
  F993:0200  c45e0e         les bx, ptr [bp + 0xe]
  F993:0203  26803f00       cmp byte ptr es:[bx], 0
  F993:0207  7417           je loc_F993_0220
  F993:0209  c706602c0000   mov word ptr [0x2c60], 0               ; c_environment
  F993:020F  c706762c622c   mov word ptr [0x2c76], 0x2c62
  F993:0215  8c1e782c       mov word ptr [0x2c78], ds
  F993:0219  c45e0e         les bx, ptr [bp + 0xe]
  F993:021C  26c60700       mov byte ptr es:[bx], 0
loc_F993_0220:
  F993:0220  c45e04         les bx, ptr [bp + 4]
  F993:0223  ff4604         inc word ptr [bp + 4]
  F993:0226  268a07         mov al, byte ptr es:[bx]
  F993:0229  2ae4           sub ah, ah
  F993:022B  8bf0           mov si, ax
  F993:022D  c45e04         les bx, ptr [bp + 4]
  F993:0230  ff4604         inc word ptr [bp + 4]
  F993:0233  268a07         mov al, byte ptr es:[bx]
  F993:0236  8ae0           mov ah, al
  F993:0238  2ac0           sub al, al
  F993:023A  0bc6           or ax, si
  F993:023C  8946fa         mov word ptr [bp - 6], ax
  F993:023F  c45e04         les bx, ptr [bp + 4]
  F993:0242  ff4604         inc word ptr [bp + 4]
  F993:0245  268a07         mov al, byte ptr es:[bx]
  F993:0248  2ae4           sub ah, ah
  F993:024A  8bf0           mov si, ax
  F993:024C  c45e04         les bx, ptr [bp + 4]
  F993:024F  ff4604         inc word ptr [bp + 4]
  F993:0252  268a07         mov al, byte ptr es:[bx]
  F993:0255  8ae0           mov ah, al
  F993:0257  2ac0           sub al, al
  F993:0259  0bc6           or ax, si
  F993:025B  8946f8         mov word ptr [bp - 8], ax
  F993:025E  c45e04         les bx, ptr [bp + 4]
  F993:0261  895ef4         mov word ptr [bp - 0xc], bx
  F993:0264  8c46f6         mov word ptr [bp - 0xa], es
  F993:0267  e9a900         jmp loc_F993_0313
loc_F993_026A:
  F993:026A  c45ef4         les bx, ptr [bp - 0xc]
  F993:026D  895e04         mov word ptr [bp + 4], bx
  F993:0270  8c4606         mov word ptr [bp + 6], es
  F993:0273  837ef800       cmp word ptr [bp - 8], 0
  F993:0277  c45e04         les bx, ptr [bp + 4]
  F993:027A  7562           jne loc_F993_02DE
  F993:027C  ff4604         inc word ptr [bp + 4]
  F993:027F  268a07         mov al, byte ptr es:[bx]
  F993:0282  98             cwde 
  F993:0283  8bf8           mov di, ax
  F993:0285  eb48           jmp loc_F993_02CF
loc_F993_0287:
  F993:0287  833e602c14     cmp word ptr [0x2c60], 0x14            ; c_environment
  F993:028C  7528           jne loc_F993_02B6
  F993:028E  b81400         mov ax, 0x14
  F993:0291  50             push ax
  F993:0292  ff760c         push word ptr [bp + 0xc]
  F993:0295  ff760a         push word ptr [bp + 0xa]
  F993:0298  ff7608         push word ptr [bp + 8]
  F993:029B  b8622c         mov ax, 0x2c62
  F993:029E  1e             push ds
  F993:029F  50             push ax
  F993:02A0  e8b400         call fatal_error
  F993:02A3  83c40c         add sp, 0xc
  F993:02A6  c706602c0000   mov word ptr [0x2c60], 0               ; c_environment
  F993:02AC  c706762c622c   mov word ptr [0x2c76], 0x2c62
  F993:02B2  8c1e782c       mov word ptr [0x2c78], ds
loc_F993_02B6:
  F993:02B6  c45e04         les bx, ptr [bp + 4]
  F993:02B9  ff4604         inc word ptr [bp + 4]
  F993:02BC  268a07         mov al, byte ptr es:[bx]
  F993:02BF  c41e762c       les bx, ptr [0x2c76]
  F993:02C3  ff06762c       inc word ptr [0x2c76]
  F993:02C7  268807         mov byte ptr es:[bx], al
  F993:02CA  ff06602c       inc word ptr [0x2c60]                  ; c_environment
  F993:02CE  4f             dec di
loc_F993_02CF:
  F993:02CF  0bff           or di, di
  F993:02D1  7fb4           jg loc_F993_0287
  F993:02D3  c45e04         les bx, ptr [bp + 4]
  F993:02D6  895efc         mov word ptr [bp - 4], bx
  F993:02D9  8c46fe         mov word ptr [bp - 2], es
  F993:02DC  eb32           jmp loc_F993_0310
loc_F993_02DE:
  F993:02DE  895efc         mov word ptr [bp - 4], bx
  F993:02E1  8c46fe         mov word ptr [bp - 2], es
  F993:02E4  be0100         mov si, 1
  F993:02E7  eb22           jmp loc_F993_030B
loc_F993_02E9:
  F993:02E9  ff7610         push word ptr [bp + 0x10]
  F993:02EC  ff760e         push word ptr [bp + 0xe]
  F993:02EF  ff760c         push word ptr [bp + 0xc]
  F993:02F2  ff760a         push word ptr [bp + 0xa]
  F993:02F5  ff7608         push word ptr [bp + 8]
  F993:02F8  ff76fe         push word ptr [bp - 2]
  F993:02FB  ff76fc         push word ptr [bp - 4]
  F993:02FE  e8f7fe         call parse_environment
  F993:0301  83c40e         add sp, 0xe
  F993:0304  8946fc         mov word ptr [bp - 4], ax
  F993:0307  8956fe         mov word ptr [bp - 2], dx
  F993:030A  46             inc si
loc_F993_030B:
  F993:030B  3b76f8         cmp si, word ptr [bp - 8]
  F993:030E  7ed9           jle loc_F993_02E9
loc_F993_0310:
  F993:0310  ff4efa         dec word ptr [bp - 6]
loc_F993_0313:
  F993:0313  837efa00       cmp word ptr [bp - 6], 0
  F993:0317  7e03           jle loc_F993_031C
  F993:0319  e94eff         jmp loc_F993_026A
loc_F993_031C:
  F993:031C  833e602c00     cmp word ptr [0x2c60], 0               ; c_environment
  F993:0321  7e28           jle loc_F993_034B
  F993:0323  ff36602c       push word ptr [0x2c60]                 ; c_environment
  F993:0327  ff760c         push word ptr [bp + 0xc]
  F993:032A  ff760a         push word ptr [bp + 0xa]
  F993:032D  ff7608         push word ptr [bp + 8]
  F993:0330  b8622c         mov ax, 0x2c62
  F993:0333  1e             push ds
  F993:0334  50             push ax
  F993:0335  e81f00         call fatal_error
  F993:0338  83c40c         add sp, 0xc
  F993:033B  c706602c0000   mov word ptr [0x2c60], 0               ; c_environment
  F993:0341  c706762c622c   mov word ptr [0x2c76], 0x2c62
  F993:0347  8c1e782c       mov word ptr [0x2c78], ds
loc_F993_034B:
  F993:034B  8b46fc         mov ax, word ptr [bp - 4]
  F993:034E  8b56fe         mov dx, word ptr [bp - 2]
  F993:0351  5f             pop di
  F993:0352  5e             pop si
  F993:0353  8be5           mov sp, bp
  F993:0355  5d             pop bp
  F993:0356  c3             ret 

; ---------------- fatal_error   linear F9C87
; C library
; called from F993:00FA, F993:02A0, F993:0335
fatal_error:
  F993:0357  55             push bp
  F993:0358  8bec           mov bp, sp
  F993:035A  83ec04         sub sp, 4
  F993:035D  56             push si
  F993:035E  57             push di
  F993:035F  8b7e0e         mov di, word ptr [bp + 0xe]
  F993:0362  c45e0a         les bx, ptr [bp + 0xa]
  F993:0365  268b37         mov si, word ptr es:[bx]
  F993:0368  b80100         mov ax, 1
  F993:036B  50             push ax
  F993:036C  8d46fc         lea ax, [bp - 4]
  F993:036F  16             push ss
  F993:0370  50             push ax
  F993:0371  8d46fe         lea ax, [bp - 2]
  F993:0374  16             push ss
  F993:0375  50             push ax
  F993:0376  ff7606         push word ptr [bp + 6]
  F993:0379  ff7604         push word ptr [bp + 4]
  F993:037C  e83c01         call find_message
  F993:037F  57             push di
  F993:0380  56             push si
  F993:0381  ff7608         push word ptr [bp + 8]
  F993:0384  ff76fc         push word ptr [bp - 4]
  F993:0387  ff76fe         push word ptr [bp - 2]
  F993:038A  9a6c04baf8     lcall write_message
  F993:038F  83c418         add sp, 0x18
  F993:0392  8bc6           mov ax, si
  F993:0394  03c7           add ax, di
  F993:0396  c45e0a         les bx, ptr [bp + 0xa]
  F993:0399  268907         mov word ptr es:[bx], ax
  F993:039C  5f             pop di
  F993:039D  5e             pop si
  F993:039E  8be5           mov sp, bp
  F993:03A0  5d             pop bp
  F993:03A1  c3             ret 

; ---------------- stdio_init   linear F9CD2
; C library
; called from F993:0054
stdio_init:
  F993:03A2  55             push bp
  F993:03A3  8bec           mov bp, sp
  F993:03A5  83ec04         sub sp, 4
  F993:03A8  56             push si
  F993:03A9  57             push di
  F993:03AA  c45e04         les bx, ptr [bp + 4]
  F993:03AD  26803fff       cmp byte ptr es:[bx], 0xff
  F993:03B1  7512           jne loc_F993_03C5
  F993:03B3  c45e0c         les bx, ptr [bp + 0xc]
  F993:03B6  26c607ff       mov byte ptr es:[bx], 0xff
loc_F993_03BA:
  F993:03BA  c45e10         les bx, ptr [bp + 0x10]
  F993:03BD  26c7070000     mov word ptr es:[bx], 0
  F993:03C2  e99b00         jmp loc_F993_0460
loc_F993_03C5:
  F993:03C5  c45e04         les bx, ptr [bp + 4]
  F993:03C8  26803f8a       cmp byte ptr es:[bx], 0x8a
  F993:03CC  7509           jne loc_F993_03D7
  F993:03CE  c45e0c         les bx, ptr [bp + 0xc]
  F993:03D1  26c6078a       mov byte ptr es:[bx], 0x8a
  F993:03D5  ebe3           jmp loc_F993_03BA
loc_F993_03D7:
  F993:03D7  c45e04         les bx, ptr [bp + 4]
  F993:03DA  26803ffe       cmp byte ptr es:[bx], 0xfe
  F993:03DE  7512           jne loc_F993_03F2
  F993:03E0  ff7606         push word ptr [bp + 6]
  F993:03E3  ff7604         push word ptr [bp + 4]
  F993:03E6  e86ffd         call null_check
  F993:03E9  83c404         add sp, 4
  F993:03EC  894604         mov word ptr [bp + 4], ax
  F993:03EF  895606         mov word ptr [bp + 6], dx
loc_F993_03F2:
  F993:03F2  c45e04         les bx, ptr [bp + 4]
  F993:03F5  268a07         mov al, byte ptr es:[bx]
  F993:03F8  c45e0c         les bx, ptr [bp + 0xc]
  F993:03FB  268807         mov byte ptr es:[bx], al
  F993:03FE  c45e04         les bx, ptr [bp + 4]
  F993:0401  ff4604         inc word ptr [bp + 4]
  F993:0404  268a07         mov al, byte ptr es:[bx]
  F993:0407  8846fd         mov byte ptr [bp - 3], al
  F993:040A  c45e04         les bx, ptr [bp + 4]
  F993:040D  268a07         mov al, byte ptr es:[bx]
  F993:0410  2ae4           sub ah, ah
  F993:0412  8bf8           mov di, ax
  F993:0414  c45e04         les bx, ptr [bp + 4]
  F993:0417  ff4604         inc word ptr [bp + 4]
  F993:041A  268a07         mov al, byte ptr es:[bx]
  F993:041D  0046fd         add byte ptr [bp - 3], al
  F993:0420  c45e04         les bx, ptr [bp + 4]
  F993:0423  268a07         mov al, byte ptr es:[bx]
  F993:0426  2ae4           sub ah, ah
  F993:0428  8ae0           mov ah, al
  F993:042A  2ac0           sub al, al
  F993:042C  8946fe         mov word ptr [bp - 2], ax
  F993:042F  c45e04         les bx, ptr [bp + 4]
  F993:0432  ff4604         inc word ptr [bp + 4]
  F993:0435  268a07         mov al, byte ptr es:[bx]
  F993:0438  0046fd         add byte ptr [bp - 3], al
  F993:043B  0b7efe         or di, word ptr [bp - 2]
  F993:043E  c45e08         les bx, ptr [bp + 8]
  F993:0441  8b4604         mov ax, word ptr [bp + 4]
  F993:0444  8b5606         mov dx, word ptr [bp + 6]
  F993:0447  268907         mov word ptr es:[bx], ax
  F993:044A  26895702       mov word ptr es:[bx + 2], dx
  F993:044E  2bf6           sub si, si
  F993:0450  eb04           jmp loc_F993_0456
loc_F993_0452:
  F993:0452  ff4604         inc word ptr [bp + 4]
  F993:0455  46             inc si
loc_F993_0456:
  F993:0456  3bf7           cmp si, di
  F993:0458  7cf8           jl loc_F993_0452
  F993:045A  c45e10         les bx, ptr [bp + 0x10]
  F993:045D  26893f         mov word ptr es:[bx], di
loc_F993_0460:
  F993:0460  8b4604         mov ax, word ptr [bp + 4]
  F993:0463  8b5606         mov dx, word ptr [bp + 6]
  F993:0466  5f             pop di
  F993:0467  5e             pop si
  F993:0468  8be5           mov sp, bp
  F993:046A  5d             pop bp
  F993:046B  c3             ret 

; ---------------- print_error   linear F9D9C
; C library
; called from F993:01E7
print_error:
  F993:046C  55             push bp
  F993:046D  8bec           mov bp, sp
  F993:046F  56             push si
  F993:0470  57             push di
  F993:0471  8b7606         mov si, word ptr [bp + 6]
  F993:0474  8b7e04         mov di, word ptr [bp + 4]
  F993:0477  837e0c00       cmp word ptr [bp + 0xc], 0
  F993:047B  7423           je loc_F993_04A0
  F993:047D  8bc6           mov ax, si
  F993:047F  99             cdq 
  F993:0480  52             push dx
  F993:0481  50             push ax
  F993:0482  8bc7           mov ax, di
  F993:0484  99             cdq 
  F993:0485  b91000         mov cx, 0x10
loc_F993_0488:
  F993:0488  d1e0           shl ax, 1
  F993:048A  d1d2           rcl dx, 1
  F993:048C  e2fa           loop loc_F993_0488
  F993:048E  59             pop cx
  F993:048F  0bc1           or ax, cx
  F993:0491  59             pop cx
  F993:0492  0bd1           or dx, cx
loc_F993_0494:
  F993:0494  c45e08         les bx, ptr [bp + 8]
  F993:0497  268907         mov word ptr es:[bx], ax
  F993:049A  26895702       mov word ptr es:[bx + 2], dx
  F993:049E  eb17           jmp loc_F993_04B7
loc_F993_04A0:
  F993:04A0  8cd8           mov ax, ds
  F993:04A2  3bc7           cmp ax, di
  F993:04A4  7506           jne loc_F993_04AC
  F993:04A6  8bc6           mov ax, si
  F993:04A8  2bd2           sub dx, dx
  F993:04AA  ebe8           jmp loc_F993_0494
loc_F993_04AC:
  F993:04AC  b80100         mov ax, 1
  F993:04AF  50             push ax
  F993:04B0  9a1c03baf8     lcall abort_message
  F993:04B5  44             inc sp
  F993:04B6  44             inc sp
loc_F993_04B7:
  F993:04B7  5f             pop di
  F993:04B8  5e             pop si
  F993:04B9  5d             pop bp
  F993:04BA  c3             ret 

; ---------------- find_message   linear F9DEB
; C library
; called from F993:01A6, F993:037C
find_message:
  F993:04BB  55             push bp
  F993:04BC  8bec           mov bp, sp
  F993:04BE  837e1000       cmp word ptr [bp + 0x10], 0
  F993:04C2  7408           je loc_F993_04CC
  F993:04C4  c45e08         les bx, ptr [bp + 8]
  F993:04C7  8b4606         mov ax, word ptr [bp + 6]
  F993:04CA  eb05           jmp loc_F993_04D1
loc_F993_04CC:
  F993:04CC  8cd8           mov ax, ds
  F993:04CE  c45e08         les bx, ptr [bp + 8]
loc_F993_04D1:
  F993:04D1  268907         mov word ptr es:[bx], ax
  F993:04D4  c45e0c         les bx, ptr [bp + 0xc]
  F993:04D7  8b4604         mov ax, word ptr [bp + 4]
  F993:04DA  268907         mov word ptr es:[bx], ax
  F993:04DD  5d             pop bp
  F993:04DE  c3             ret 

; ---------------- c_lib_write   linear F9E0F
; C library
; called from F993:01B4
c_lib_write:
  F993:04DF  55             push bp
  F993:04E0  8bec           mov bp, sp
  F993:04E2  8b4606         mov ax, word ptr [bp + 6]
  F993:04E5  99             cdq 
  F993:04E6  52             push dx
  F993:04E7  50             push ax
  F993:04E8  8b4604         mov ax, word ptr [bp + 4]
  F993:04EB  99             cdq 
  F993:04EC  b90400         mov cx, 4
loc_F993_04EF:
  F993:04EF  d1e0           shl ax, 1
  F993:04F1  d1d2           rcl dx, 1
  F993:04F3  e2fa           loop loc_F993_04EF
  F993:04F5  59             pop cx
  F993:04F6  03c1           add ax, cx
  F993:04F8  59             pop cx
  F993:04F9  13d1           adc dx, cx
  F993:04FB  c45e08         les bx, ptr [bp + 8]
  F993:04FE  268907         mov word ptr es:[bx], ax
  F993:0501  26895702       mov word ptr es:[bx + 2], dx
  F993:0505  5d             pop bp
  F993:0506  c3             ret 

; ---------------- c_lib_putch   linear F9E37
; C library
; called from F993:01D5
c_lib_putch:
  F993:0507  55             push bp
  F993:0508  8bec           mov bp, sp
  F993:050A  837e1000       cmp word ptr [bp + 0x10], 0
  F993:050E  7423           je loc_F993_0533
  F993:0510  8b4604         mov ax, word ptr [bp + 4]
  F993:0513  8b5606         mov dx, word ptr [bp + 6]
  F993:0516  b90400         mov cx, 4
loc_F993_0519:
  F993:0519  d1ea           shr dx, 1
  F993:051B  d1d8           rcr ax, 1
  F993:051D  e2fa           loop loc_F993_0519
  F993:051F  c45e08         les bx, ptr [bp + 8]
  F993:0522  268907         mov word ptr es:[bx], ax
  F993:0525  8b4604         mov ax, word ptr [bp + 4]
  F993:0528  250f00         and ax, 0xf
  F993:052B  c45e0c         les bx, ptr [bp + 0xc]
  F993:052E  268907         mov word ptr es:[bx], ax
  F993:0531  5d             pop bp
  F993:0532  c3             ret 
loc_F993_0533:
  F993:0533  8cd8           mov ax, ds
  F993:0535  c45e08         les bx, ptr [bp + 8]
  F993:0538  268907         mov word ptr es:[bx], ax
  F993:053B  c45e08         les bx, ptr [bp + 8]
  F993:053E  268b07         mov ax, word ptr es:[bx]
  F993:0541  b104           mov cl, 4
  F993:0543  d3e0           shl ax, cl
  F993:0545  8b4e04         mov cx, word ptr [bp + 4]
  F993:0548  2bc8           sub cx, ax
  F993:054A  c45e0c         les bx, ptr [bp + 0xc]
  F993:054D  26890f         mov word ptr es:[bx], cx
  F993:0550  5d             pop bp
  F993:0551  c3             ret 

; ---------------- c_lib_unused_4   linear F9E82
; never used
; called from nowhere directly
c_lib_unused_4:
  F993:0552  55             push bp
  F993:0553  8bec           mov bp, sp
  F993:0555  56             push si
  F993:0556  9a8d04baf8     lcall c_lib_ret_1
  F993:055B  8bf0           mov si, ax
  F993:055D  83fe01         cmp si, 1
  F993:0560  740a           je loc_F993_056C
  F993:0562  83fe63         cmp si, 0x63
  F993:0565  7405           je loc_F993_056C
  F993:0567  83fe03         cmp si, 3
  F993:056A  7504           jne loc_F993_0570
loc_F993_056C:
  F993:056C  b80100         mov ax, 1
  F993:056F  a92bc0         test ax, 0xc02b                        ; loc_F993_0570 is inside: sub ax, ax
  F993:0572  5e             pop si
  F993:0573  5d             pop bp
  F993:0574  c3             ret 
  F9EA5  .data ff                                               .

; ---------------- dos_exit   linear F9EA6
; C library
; called from F8BA:03EB, F8BA:0463, F8BA:052E, F90D:003E
dos_exit:
  F9EA:0006  55             push bp
  F9EA:0007  8bec           mov bp, sp
  F9EA:0009  ff760a         push word ptr [bp + 0xa]
  F9EA:000C  ff7608         push word ptr [bp + 8]
  F9EA:000F  ff7606         push word ptr [bp + 6]
  F9EA:0012  b80200         mov ax, 2
  F9EA:0015  50             push ax
  F9EA:0016  9a08008cf9     lcall restore_vectors
  F9EA:001B  83c408         add sp, 8
  F9EA:001E  837e0c00       cmp word ptr [bp + 0xc], 0
  F9EA:0022  7409           je loc_F9EA_002D
  F9EA:0024  b80100         mov ax, 1
  F9EA:0027  50             push ax
  F9EA:0028  9a1c03baf8     lcall abort_message
loc_F9EA_002D:
  F9EA:002D  8be5           mov sp, bp
  F9EA:002F  5d             pop bp
  F9EA:0030  cb             retf 
  F9ED1  .data ff ff ff ff ff ff ff ff ff ff ff ff ff ff ff 84  ................
  F9EE1  .data 05 00 40 00 0c 00 00 84 5d 00 40 00 0e 46 49 53  ..@.....].@..FIS
  F9EF1  .data 20 20 20 20 20 00 41 55 54 4f 20 20 20 20 00 45       .AUTO    .E
  F9F01  .data 4f 53 20 20 20 20 20 00 50 41 4e 45 4c 20 20 20  OS     .PANEL   
  F9F11  .data 00 48 54 20 20 20 20 20 20 00 45 56 41 43 20 20  .HT      .EVAC  
  F9F21  .data 20 20 00 50 52 44 20 20 20 20 20 00 4c 56 20 20    .PRD     .LV  
  F9F31  .data 20 20 20 20 00 4f 50 54 49 4f 4e 20 20 00 4c 42      .OPTION  .LB
  F9F41  .data 47 20 20 20 20 20 00 84 1e 00 46 00 08 46 49 53  G     ....F..FIS
  F9F51  .data 20 20 20 20 20 00 56 65 72 31 2e 33 32 20 00 39       .Ver1.32 .9
  F9F61  .data 39 2f 30 37 2f 31 39 00 84 05 00 48 00 04 00 00  9/07/19....H....
  F9F71  .data 84 04 00 48 00 06 00 84 09 00 48 00 08 00 00 00  ...H......H.....
  F9F81  .data 00 00 00 84 15 00 48 00 0e 70 00 00 00 00 00 00  ......H..p......
  F9F91  .data 0a 00 00 00 00 00 00 00 00 00 00 84 4b 00 4a 00  ............K.J.
  F9FA1  .data 00 03 00 00 00 1f 00 00 00 4a 45 4f 4c 20 20 20  .........JEOL   
  F9FB1  .data 20 50 43 53 45 4d 20 20 20 20 20 20 20 20 20 20   PCSEM          
  F9FC1  .data 20 30 2e 30 30 7f 00 00 00 1f 00 00 00 4a 45 4f   0.00........JEO
  F9FD1  .data 4c 20 20 20 20 4a 53 4d 2d 20 20 20 20 20 20 20  L    JSM-       
  F9FE1  .data 20 20 20 20 20 30 2e 30 30 84 13 00 4e 00 08 00       0.00...N...
  F9FF1  .data ff ff ff 00 ff ff ff 00 00 00 00 00 00 00 00 84  ................
  FA001  .data 05 00 4f 00 08 00 00 84 c7 00 4f 00 0a 00 00 00  ..O.......O.....
  FA011  .data 00 00 00 00 28 1a 04 01 00 00 00 00 00 00 00 02  ....(...........
  FA021  .data 1b f2 01 40 00 f8 01 40 00 fe 01 40 00 04 02 40  ...@...@...@...@
  FA031  .data 00 0a 02 40 00 10 02 40 00 16 02 40 00 1c 02 40  ...@...@...@...@
  FA041  .data 00 22 02 40 00 28 02 40 00 2e 02 40 00 34 02 40  .".@.(.@...@.4.@
  FA051  .data 00 3a 02 40 00 40 02 40 00 46 02 40 00 4c 02 40  .:.@.@.@.F.@.L.@
  FA061  .data 00 52 02 40 00 58 02 40 00 5e 02 40 00 64 02 40  .R.@.X.@.^.@.d.@
  FA071  .data 00 6a 02 40 00 70 02 40 00 76 02 40 00 7c 02 40  .j.@.p.@.v.@.|.@
  FA081  .data 00 82 02 40 00 88 02 40 00 8e 02 40 00 94 02 40  ...@...@...@...@
  FA091  .data 00 9a 02 40 00 a0 02 40 00 a6 02 40 00 ac 02 40  ...@...@...@...@
  FA0A1  .data 00 b2 02 40 00 b8 02 40 00 be 02 40 00 c4 02 40  ...@...@...@...@
  FA0B1  .data 00 ca 02 40 00 d0 02 40 00 d6 02 40 00 dc 02 40  ...@...@...@...@
  FA0C1  .data 00 e2 02 40 00 e8 02 40 00 ee 02 40 00 f4 02 40  ...@...@...@...@
  FA0D1  .data 00 84 ea 00 5b 00 0e fa 02 40 00 00 03 40 00 06  ....[....@...@..
  FA0E1  .data 03 40 00 0c 03 40 00 12 03 40 00 18 03 40 00 1e  .@...@...@...@..
  FA0F1  .data 03 40 00 24 03 40 00 2a 03 40 00 30 03 40 00 36  .@.$.@.*.@.0.@.6
  FA101  .data 03 40 00 3c 03 40 00 42 03 40 00 20 33 30 6b 56  .@.<.@.B.@. 30kV
  FA111  .data 00 20 32 39 6b 56 00 20 32 38 6b 56 00 20 32 37  . 29kV. 28kV. 27
  FA121  .data 6b 56 00 20 32 36 6b 56 00 20 32 35 6b 56 00 20  kV. 26kV. 25kV. 
  FA131  .data 32 34 6b 56 00 20 32 33 6b 56 00 20 32 32 6b 56  24kV. 23kV. 22kV
  FA141  .data 00 20 32 31 6b 56 00 20 32 30 6b 56 00 20 31 39  . 21kV. 20kV. 19
  FA151  .data 6b 56 00 20 31 38 6b 56 00 20 31 37 6b 56 00 20  kV. 18kV. 17kV. 
  FA161  .data 31 36 6b 56 00 20 31 35 6b 56 00 20 31 34 6b 56  16kV. 15kV. 14kV
  FA171  .data 00 20 31 33 6b 56 00 20 31 32 6b 56 00 20 31 31  . 13kV. 12kV. 11
  FA181  .data 6b 56 00 20 31 30 6b 56 00 20 20 39 6b 56 00 20  kV. 10kV.  9kV. 
  FA191  .data 20 38 6b 56 00 20 20 37 6b 56 00 20 20 36 6b 56   8kV.  7kV.  6kV
  FA1A1  .data 00 20 20 35 6b 56 00 20 20 34 6b 56 00 33 2e 30  .  5kV.  4kV.3.0
  FA1B1  .data 6b 56 00 32 2e 39 6b 56 00 32 2e 38 6b 56 84 e6  kV.2.9kV.2.8kV..
  FA1C1  .data 00 6a 00 05 00 32 2e 37 6b 56 00 32 2e 36 6b 56  .j...2.7kV.2.6kV
  FA1D1  .data 00 32 2e 35 6b 56 00 32 2e 34 6b 56 00 32 2e 33  .2.5kV.2.4kV.2.3
  FA1E1  .data 6b 56 00 32 2e 32 6b 56 00 32 2e 31 6b 56 00 32  kV.2.2kV.2.1kV.2
  FA1F1  .data 2e 30 6b 56 00 31 2e 39 6b 56 00 31 2e 38 6b 56  .0kV.1.9kV.1.8kV
  FA201  .data 00 31 2e 37 6b 56 00 31 2e 36 6b 56 00 31 2e 35  .1.7kV.1.6kV.1.5
  FA211  .data 6b 56 00 31 2e 34 6b 56 00 31 2e 33 6b 56 00 31  kV.1.4kV.1.3kV.1
  FA221  .data 2e 32 6b 56 00 31 2e 31 6b 56 00 31 2e 30 6b 56  .2kV.1.1kV.1.0kV
  FA231  .data 00 30 2e 39 6b 56 00 30 2e 38 6b 56 00 30 2e 37  .0.9kV.0.8kV.0.7
  FA241  .data 6b 56 00 30 2e 36 6b 56 00 30 2e 35 6b 56 00 30  kV.0.6kV.0.5kV.0
  FA251  .data 2e 34 6b 56 00 30 2e 33 6b 56 00 30 2e 32 6b 56  .4kV.0.3kV.0.2kV
  FA261  .data 00 30 2e 31 6b 56 00 01 00 00 00 00 00 00 00 08  .0.1kV..........
  FA271  .data 1b 82 06 40 00 00 0b 8b 06 40 00 00 0d 94 06 40  ...@.....@.....@
  FA281  .data 00 00 0e 9d 06 40 00 00 10 a6 06 40 00 00 12 af  .....@.....@....
  FA291  .data 06 40 00 00 13 b8 06 40 00 01 04 c1 06 40 00 01  .@.....@.....@..
  FA2A1  .data 06 ca 06 40 00 01 08 84 e7 00 78 00 08 d3 06 40  ...@......x....@
  FA2B1  .data 00 01 0a dc 06 40 00 01 0c e5 06 40 00 01 0e ee  .....@.....@....
  FA2C1  .data 06 40 00 01 0f f7 06 40 00 01 11 00 07 40 00 01  .@.....@.....@..
  FA2D1  .data 13 09 07 40 00 02 01 12 07 40 00 02 02 1b 07 40  ...@.....@.....@
  FA2E1  .data 00 02 03 24 07 40 00 02 05 2d 07 40 00 02 06 36  ...$.@...-.@...6
  FA2F1  .data 07 40 00 02 07 3f 07 40 00 02 09 48 07 40 00 02  .@...?.@...H.@..
  FA301  .data 0b 51 07 40 00 02 0d 5a 07 40 00 03 00 63 07 40  .Q.@...Z.@...c.@
  FA311  .data 00 03 01 6c 07 40 00 03 02 75 07 40 00 03 03 7e  ...l.@...u.@...~
  FA321  .data 07 40 00 03 05 87 07 40 00 03 06 90 07 40 00 03  .@.....@.....@..
  FA331  .data 07 99 07 40 00 03 09 a2 07 40 00 03 0b ab 07 40  ...@.....@.....@
  FA341  .data 00 03 0d b4 07 40 00 03 0e bd 07 40 00 03 10 c6  .....@.....@....
  FA351  .data 07 40 00 03 12 cf 07 40 00 03 13 d8 07 40 00 04  .@.....@.....@..
  FA361  .data 04 e1 07 40 00 04 06 ea 07 40 00 04 08 f3 07 40  ...@.....@.....@
  FA371  .data 00 04 0a fc 07 40 00 04 0c 05 08 40 00 04 0e 0e  .....@.....@....
  FA381  .data 08 40 00 04 0f 17 08 40 00 04 11 20 08 40 00 04  .@.....@... .@..
  FA391  .data 13 84 e7 00 86 00 0c 29 08 40 00 05 01 32 08 40  .......).@...2.@
  FA3A1  .data 00 05 02 3b 08 40 00 05 03 44 08 40 00 05 05 4d  ...;.@...D.@...M
  FA3B1  .data 08 40 00 05 06 56 08 40 00 05 07 5f 08 40 00 05  .@...V.@..._.@..
  FA3C1  .data 09 68 08 40 00 05 0b 71 08 40 00 05 0d 7a 08 40  .h.@...q.@...z.@
  FA3D1  .data 00 06 00 83 08 40 00 06 01 8c 08 40 00 06 02 95  .....@.....@....
  FA3E1  .data 08 40 00 06 03 9e 08 40 00 06 05 a7 08 40 00 06  .@.....@.....@..
  FA3F1  .data 06 b0 08 40 00 06 07 b9 08 40 00 06 09 c2 08 40  ...@.....@.....@
  FA401  .data 00 06 0b cb 08 40 00 06 0d d4 08 40 00 06 0e dd  .....@.....@....
  FA411  .data 08 40 00 06 10 e6 08 40 00 06 12 ef 08 40 00 06  .@.....@.....@..
  FA421  .data 13 f8 08 40 00 07 04 01 09 40 00 07 06 0a 09 40  ...@.....@.....@
  FA431  .data 00 07 08 13 09 40 00 07 0a 1c 09 40 00 07 0c 25  .....@.....@...%
  FA441  .data 09 40 00 07 0e 2e 09 40 00 07 0f 37 09 40 00 07  .@.....@...7.@..
  FA451  .data 11 40 09 40 00 07 13 49 09 40 00 08 01 52 09 40  .@.@...I.@...R.@
  FA461  .data 00 08 02 5b 09 40 00 08 03 64 09 40 00 08 05 6d  ...[.@...d.@...m
  FA471  .data 09 40 00 08 06 76 09 40 00 08 07 84 e7 00 95 00  .@...v.@........
  FA481  .data 00 7f 09 40 00 08 09 88 09 40 00 08 0b 91 09 40  ...@.....@.....@
  FA491  .data 00 08 0d 9a 09 40 00 09 00 a3 09 40 00 09 01 ac  .....@.....@....
  FA4A1  .data 09 40 00 09 02 b5 09 40 00 09 03 be 09 40 00 09  .@.....@.....@..
  FA4B1  .data 05 c7 09 40 00 09 06 d0 09 40 00 09 07 d9 09 40  ...@.....@.....@
  FA4C1  .data 00 09 09 e2 09 40 00 09 0b eb 09 40 00 09 0d f4  .....@.....@....
  FA4D1  .data 09 40 00 09 0e fd 09 40 00 09 10 06 0a 40 00 09  .@.....@.....@..
  FA4E1  .data 12 0f 0a 40 00 09 13 18 0a 40 00 0a 04 21 0a 40  ...@.....@...!.@
  FA4F1  .data 00 0a 06 2a 0a 40 00 0a 08 33 0a 40 00 0a 0a 3c  ...*.@...3.@...<
  FA501  .data 0a 40 00 0a 0c 45 0a 40 00 0a 0e 4e 0a 40 00 0a  .@...E.@...N.@..
  FA511  .data 0f 57 0a 40 00 0a 11 60 0a 40 00 0a 13 69 0a 40  .W.@...`.@...i.@
  FA521  .data 00 0b 01 72 0a 40 00 0b 02 7b 0a 40 00 0b 03 84  ...r.@...{.@....
  FA531  .data 0a 40 00 0b 05 8d 0a 40 00 0b 06 96 0a 40 00 0b  .@.....@.....@..
  FA541  .data 07 9f 0a 40 00 0b 09 a8 0a 40 00 0b 0b b1 0a 40  ...@.....@.....@
  FA551  .data 00 0b 0d ba 0a 40 00 0c 00 c3 0a 40 00 0c 01 cc  .....@.....@....
  FA561  .data 0a 40 00 0c 02 84 e9 00 a3 00 04 d5 0a 40 00 0c  .@...........@..
  FA571  .data 03 de 0a 40 00 0c 05 e7 0a 40 00 0c 06 f0 0a 40  ...@.....@.....@
  FA581  .data 00 0c 07 f9 0a 40 00 0c 09 02 0b 40 00 0c 0b 0b  .....@.....@....
  FA591  .data 0b 40 00 0c 0d 14 0b 40 00 0c 0e 1d 0b 40 00 0c  .@.....@.....@..
  FA5A1  .data 10 26 0b 40 00 0c 12 2f 0b 40 00 0c 13 38 0b 40  .&.@.../.@...8.@
  FA5B1  .data 00 0d 04 41 0b 40 00 0d 06 20 20 20 20 20 78 31  ...A.@...     x1
  FA5C1  .data 38 00 20 20 20 20 20 78 31 39 00 20 20 20 20 20  8.     x19.     
  FA5D1  .data 78 32 30 00 20 20 20 20 20 78 32 32 00 20 20 20  x20.     x22.   
  FA5E1  .data 20 20 78 32 33 00 20 20 20 20 20 78 32 35 00 20    x23.     x25. 
  FA5F1  .data 20 20 20 20 78 32 37 00 20 20 20 20 20 78 33 30      x27.     x30
  FA601  .data 00 20 20 20 20 20 78 33 33 00 20 20 20 20 20 78  .     x33.     x
  FA611  .data 33 35 00 20 20 20 20 20 78 33 37 00 20 20 20 20  35.     x37.    
  FA621  .data 20 78 34 30 00 20 20 20 20 20 78 34 33 00 20 20   x40.     x43.  
  FA631  .data 20 20 20 78 34 35 00 20 20 20 20 20 78 35 30 00     x45.     x50.
  FA641  .data 20 20 20 20 20 78 35 35 00 20 20 20 20 20 78 36       x55.     x6
  FA651  .data 30 84 ed 00 b1 00 0a 00 20 20 20 20 20 78 36 35  0.......     x65
  FA661  .data 00 20 20 20 20 20 78 37 30 00 20 20 20 20 20 78  .     x70.     x
  FA671  .data 37 35 00 20 20 20 20 20 78 38 30 00 20 20 20 20  75.     x80.    
  FA681  .data 20 78 38 35 00 20 20 20 20 20 78 39 30 00 20 20   x85.     x90.  
  FA691  .data 20 20 20 78 39 35 00 20 20 20 20 78 31 30 30 00     x95.    x100.
  FA6A1  .data 20 20 20 20 78 31 31 30 00 20 20 20 20 78 31 32      x110.    x12
  FA6B1  .data 30 00 20 20 20 20 78 31 33 30 00 20 20 20 20 78  0.    x130.    x
  FA6C1  .data 31 34 30 00 20 20 20 20 78 31 35 30 00 20 20 20  140.    x150.   
  FA6D1  .data 20 78 31 36 30 00 20 20 20 20 78 31 37 30 00 20   x160.    x170. 
  FA6E1  .data 20 20 20 78 31 38 30 00 20 20 20 20 78 31 39 30     x180.    x190
  FA6F1  .data 00 20 20 20 20 78 32 30 30 00 20 20 20 20 78 32  .    x200.    x2
  FA701  .data 32 30 00 20 20 20 20 78 32 33 30 00 20 20 20 20  20.    x230.    
  FA711  .data 78 32 35 30 00 20 20 20 20 78 32 37 30 00 20 20  x250.    x270.  
  FA721  .data 20 20 78 33 30 30 00 20 20 20 20 78 33 33 30 00    x300.    x330.
  FA731  .data 20 20 20 20 78 33 35 30 00 20 20 20 20 78 33 37      x350.    x37
  FA741  .data 30 84 ed 00 c0 00 04 00 20 20 20 20 78 34 30 30  0.......    x400
  FA751  .data 00 20 20 20 20 78 34 33 30 00 20 20 20 20 78 34  .    x430.    x4
  FA761  .data 35 30 00 20 20 20 20 78 35 30 30 00 20 20 20 20  50.    x500.    
  FA771  .data 78 35 35 30 00 20 20 20 20 78 36 30 30 00 20 20  x550.    x600.  
  FA781  .data 20 20 78 36 35 30 00 20 20 20 20 78 37 30 30 00    x650.    x700.
  FA791  .data 20 20 20 20 78 37 35 30 00 20 20 20 20 78 38 30      x750.    x80
  FA7A1  .data 30 00 20 20 20 20 78 38 35 30 00 20 20 20 20 78  0.    x850.    x
  FA7B1  .data 39 30 30 00 20 20 20 20 78 39 35 30 00 20 20 78  900.    x950.  x
  FA7C1  .data 31 2c 30 30 30 00 20 20 78 31 2c 31 30 30 00 20  1,000.  x1,100. 
  FA7D1  .data 20 78 31 2c 32 30 30 00 20 20 78 31 2c 33 30 30   x1,200.  x1,300
  FA7E1  .data 00 20 20 78 31 2c 34 30 30 00 20 20 78 31 2c 35  .  x1,400.  x1,5
  FA7F1  .data 30 30 00 20 20 78 31 2c 36 30 30 00 20 20 78 31  00.  x1,600.  x1
  FA801  .data 2c 37 30 30 00 20 20 78 31 2c 38 30 30 00 20 20  ,700.  x1,800.  
  FA811  .data 78 31 2c 39 30 30 00 20 20 78 32 2c 30 30 30 00  x1,900.  x2,000.
  FA821  .data 20 20 78 32 2c 32 30 30 00 20 20 78 32 2c 33 30    x2,200.  x2,30
  FA831  .data 30 84 ed 00 ce 00 0e 00 20 20 78 32 2c 35 30 30  0.......  x2,500
  FA841  .data 00 20 20 78 32 2c 37 30 30 00 20 20 78 33 2c 30  .  x2,700.  x3,0
  FA851  .data 30 30 00 20 20 78 33 2c 33 30 30 00 20 20 78 33  00.  x3,300.  x3
  FA861  .data 2c 35 30 30 00 20 20 78 33 2c 37 30 30 00 20 20  ,500.  x3,700.  
  FA871  .data 78 34 2c 30 30 30 00 20 20 78 34 2c 33 30 30 00  x4,000.  x4,300.
  FA881  .data 20 20 78 34 2c 35 30 30 00 20 20 78 35 2c 30 30    x4,500.  x5,00
  FA891  .data 30 00 20 20 78 35 2c 35 30 30 00 20 20 78 36 2c  0.  x5,500.  x6,
  FA8A1  .data 30 30 30 00 20 20 78 36 2c 35 30 30 00 20 20 78  000.  x6,500.  x
  FA8B1  .data 37 2c 30 30 30 00 20 20 78 37 2c 35 30 30 00 20  7,000.  x7,500. 
  FA8C1  .data 20 78 38 2c 30 30 30 00 20 20 78 38 2c 35 30 30   x8,000.  x8,500
  FA8D1  .data 00 20 20 78 39 2c 30 30 30 00 20 20 78 39 2c 35  .  x9,000.  x9,5
  FA8E1  .data 30 30 00 20 78 31 30 2c 30 30 30 00 20 78 31 31  00. x10,000. x11
  FA8F1  .data 2c 30 30 30 00 20 78 31 32 2c 30 30 30 00 20 78  ,000. x12,000. x
  FA901  .data 31 33 2c 30 30 30 00 20 78 31 34 2c 30 30 30 00  13,000. x14,000.
  FA911  .data 20 78 31 35 2c 30 30 30 00 20 78 31 36 2c 30 30   x15,000. x16,00
  FA921  .data 30 84 ed 00 dd 00 08 00 20 78 31 37 2c 30 30 30  0....... x17,000
  FA931  .data 00 20 78 31 38 2c 30 30 30 00 20 78 31 39 2c 30  . x18,000. x19,0
  FA941  .data 30 30 00 20 78 32 30 2c 30 30 30 00 20 78 32 32  00. x20,000. x22
  FA951  .data 2c 30 30 30 00 20 78 32 33 2c 30 30 30 00 20 78  ,000. x23,000. x
  FA961  .data 32 35 2c 30 30 30 00 20 78 32 37 2c 30 30 30 00  25,000. x27,000.
  FA971  .data 20 78 33 30 2c 30 30 30 00 20 78 33 33 2c 30 30   x30,000. x33,00
  FA981  .data 30 00 20 78 33 35 2c 30 30 30 00 20 78 33 37 2c  0. x35,000. x37,
  FA991  .data 30 30 30 00 20 78 34 30 2c 30 30 30 00 20 78 34  000. x40,000. x4
  FA9A1  .data 33 2c 30 30 30 00 20 78 34 35 2c 30 30 30 00 20  3,000. x45,000. 
  FA9B1  .data 78 35 30 2c 30 30 30 00 20 78 35 35 2c 30 30 30  x50,000. x55,000
  FA9C1  .data 00 20 78 36 30 2c 30 30 30 00 20 78 36 35 2c 30  . x60,000. x65,0
  FA9D1  .data 30 30 00 20 78 37 30 2c 30 30 30 00 20 78 37 35  00. x70,000. x75
  FA9E1  .data 2c 30 30 30 00 20 78 38 30 2c 30 30 30 00 20 78  ,000. x80,000. x
  FA9F1  .data 38 35 2c 30 30 30 00 20 78 39 30 2c 30 30 30 00  85,000. x90,000.
  FAA01  .data 20 78 39 35 2c 30 30 30 00 78 31 30 30 2c 30 30   x95,000.x100,00
  FAA11  .data 30 84 92 00 ec 00 02 00 78 31 31 30 2c 30 30 30  0.......x110,000
  FAA21  .data 00 78 31 32 30 2c 30 30 30 00 78 31 33 30 2c 30  .x120,000.x130,0
  FAA31  .data 30 30 00 78 31 34 30 2c 30 30 30 00 78 31 35 30  00.x140,000.x150
  FAA41  .data 2c 30 30 30 00 78 31 36 30 2c 30 30 30 00 78 31  ,000.x160,000.x1
  FAA51  .data 37 30 2c 30 30 30 00 78 31 38 30 2c 30 30 30 00  70,000.x180,000.
  FAA61  .data 78 31 39 30 2c 30 30 30 00 78 32 30 30 2c 30 30  x190,000.x200,00
  FAA71  .data 30 00 78 32 32 30 2c 30 30 30 00 78 32 33 30 2c  0.x220,000.x230,
  FAA81  .data 30 30 30 00 78 32 35 30 2c 30 30 30 00 78 32 37  000.x250,000.x27
  FAA91  .data 30 2c 30 30 30 00 78 33 30 30 2c 30 30 30 00 00  0,000.x300,000..
  FAAA1  .data 00 00 00 00 11 1b 86 0d 00 f5 00 01 01 00 01 00  ................
  FAAB1  .data 01 00 00 00 01 00 84 50 00 f5 00 02 20 20 31 6d  .......P....  1m
  FAAC1  .data 6d 35 30 30 12 6d 32 30 30 12 6d 31 30 30 12 6d  m500.m200.m100.m
  FAAD1  .data 20 35 30 12 6d 20 32 30 12 6d 20 31 30 12 6d 20   50.m 20.m 10.m 
  FAAE1  .data 20 35 12 6d 20 20 32 12 6d 20 20 31 12 6d 30 2e   5.m  2.m  1.m0.
  FAAF1  .data 35 12 6d 30 2e 32 12 6d 30 2e 31 12 6d 20 35 30  5.m0.2.m0.1.m 50
  FAB01  .data 6e 6d 00 00 00 00 00 0e 1a 86 0d 00 f9 00 0f 01  nm..............
  FAB11  .data 00 01 00 01 00 00 00 01 00 84 c8 00 fa 00 00 20  ............... 
  FAB21  .data 20 20 20 00 07 07 07 20 20 20 20 03 07 07 07 20     ....    .... 
  FAB31  .data 20 20 20 05 07 07 07 20 20 20 00 07 07 07 07 20     ....   ..... 
  FAB41  .data 20 20 01 07 07 07 07 20 20 20 02 07 07 07 07 20    .....   ..... 
  FAB51  .data 20 20 05 07 07 07 07 20 20 20 07 07 07 07 07 20    .....   ..... 
  FAB61  .data 20 00 07 07 07 07 07 20 20 02 07 07 07 07 07 20   ......  ...... 
  FAB71  .data 20 03 07 07 07 07 07 20 20 04 07 07 07 07 07 20   ......  ...... 
  FAB81  .data 20 05 07 07 07 07 07 20 20 07 07 07 07 07 07 20   ......  ...... 
  FAB91  .data 01 07 07 07 07 07 07 20 05 07 07 07 07 07 07 20  ....... ....... 
  FABA1  .data 06 07 07 07 07 07 07 20 07 07 07 07 07 07 07 01  ....... ........
  FABB1  .data 07 07 07 07 07 07 07 06 07 07 07 07 07 07 07 01  ................
  FABC1  .data 00 00 00 00 00 30 30 30 30 00 30 30 30 30 00 17  .....0000.0000..
  FABD1  .data 1b 00 00 00 00 20 20 20 20 20 20 20 20 20 20 20  .....           
  FABE1  .data 00 1c 1b 00 86 0d 00 06 01 05 01 00 01 00 01 00  ................
  FABF1  .data 00 00 01 00 84 e7 00 06 01 06 01 00 00 00 00 00  ................
  FAC01  .data 20 20 20 20 20 20 20 20 20 20 00 20 20 20 20 20            .     
  FAC11  .data 20 20 20 20 20 00 1c 1b 01 00 00 00 00 00 20 20       .........  
  FAC21  .data 20 20 20 20 20 20 20 00 20 20 20 20 20 20 20 20         .        
  FAC31  .data 20 00 1c 1b d0 0c 40 00 d4 0c 40 00 d8 0c 40 00   .....@...@...@.
  FAC41  .data dc 0c 40 00 e0 0c 40 00 e4 0c 40 00 e8 0c 40 00  ..@...@...@...@.
  FAC51  .data ec 0c 40 00 f0 0c 40 00 f4 0c 40 00 f8 0c 40 00  ..@...@...@...@.
  FAC61  .data fc 0c 40 00 4a 41 4e 00 46 45 42 00 4d 41 52 00  ..@.JAN.FEB.MAR.
  FAC71  .data 41 50 52 00 4d 41 59 00 4a 55 4e 00 4a 55 4c 00  APR.MAY.JUN.JUL.
  FAC81  .data 41 55 47 00 53 45 50 00 4f 43 54 00 4e 4f 56 00  AUG.SEP.OCT.NOV.
  FAC91  .data 44 45 43 00 00 00 00 00 1c 1b 01 00 00 00 00 00  DEC.............
  FACA1  .data 00 00 00 00 1c 1b 01 00 00 00 00 00 00 00 00 00  ................
  FACB1  .data 1f 1b ff 0f 8d 0f 8c 0f 1a 0f 19 0f a7 0e a6 0e  ................
  FACC1  .data 34 0e 33 0e c1 0d c0 0d 4e 0d 4d 0d db 0c da 0c  4.3.....N.M.....
  FACD1  .data 68 0c 67 0c f5 0b 58 0c 82 0b 81 0b 0f 0b 84 e7  h.g...X.........
  FACE1  .data 00 14 01 0a 0e 0b 9c 0a 9b 0a 29 0a 28 0a b6 09  ..........).(...
  FACF1  .data b5 09 43 09 42 09 d0 08 cf 08 5d 08 c0 08 ea 07  ..C.B.....].....
  FAD01  .data e9 07 77 07 76 07 04 07 03 07 91 06 90 06 1e 06  ..w.v...........
  FAD11  .data 1d 06 ab 05 aa 05 38 05 37 05 c5 04 c4 04 52 04  ......8.7.....R.
  FAD21  .data 51 04 df 03 de 03 b8 03 b7 03 91 03 90 03 6a 03  Q.............j.
  FAD31  .data 69 03 43 03 42 03 1c 03 1b 03 f5 02 f4 02 ce 02  i.C.B...........
  FAD41  .data cd 02 a7 02 a6 02 80 02 7f 02 59 02 58 02 32 02  ..........Y.X.2.
  FAD51  .data 31 02 0b 02 0a 02 e4 01 e3 01 bd 01 bc 01 96 01  1...............
  FAD61  .data 95 01 6f 01 6e 01 48 01 47 01 21 01 20 01 16 01  ..o.n.H.G.!. ...
  FAD71  .data 15 01 0b 01 0a 01 00 01 ff 00 f5 00 f4 00 ea 00  ................
  FAD81  .data e9 00 df 00 de 00 d4 00 d3 00 c9 00 c8 00 be 00  ................
  FAD91  .data bd 00 b3 00 b2 00 a8 00 a7 00 9d 00 9c 00 92 00  ................
  FADA1  .data 91 00 87 00 86 00 7c 00 7b 00 71 00 70 00 66 00  ......|.{.q.p.f.
  FADB1  .data 65 00 5b 00 5a 00 59 00 58 00 56 00 55 00 53 00  e.[.Z.Y.X.V.U.S.
  FADC1  .data 52 00 50 00 4f 00 4d 00 84 86 00 22 01 0e 4c 00  R.P.O.M...."..L.
  FADD1  .data 4a 00 49 00 47 00 46 00 44 00 43 00 41 00 40 00  J.I.G.F.D.C.A.@.
  FADE1  .data 3e 00 3d 00 3b 00 3a 00 38 00 37 00 35 00 34 00  >.=.;.:.8.7.5.4.
  FADF1  .data 32 00 31 00 2f 00 2e 00 2c 00 2b 00 29 00 28 00  2.1./...,.+.).(.
  FAE01  .data 26 00 25 00 23 00 22 00 20 00 1f 00 1d 00 1c 00  &.%.#.". .......
  FAE11  .data 1a 00 19 00 17 00 16 00 15 00 14 00 13 00 12 00  ................
  FAE21  .data 11 00 10 00 0f 00 0e 00 0d 00 0c 00 0b 00 0a 00  ................
  FAE31  .data 09 00 08 00 07 00 06 00 05 00 04 00 04 00 03 00  ................
  FAE41  .data 03 00 02 00 02 00 01 00 01 00 00 00 00 00 22 1b  ..............".
  FAE51  .data 00 86 0d 00 2b 01 01 01 00 01 00 01 00 00 00 01  ....+...........
  FAE61  .data 00 84 0e 00 2b 01 02 01 00 00 00 00 00 00 00 22  ....+.........."
  FAE71  .data 1b 00 86 0d 00 2b 01 0d 01 00 01 00 01 00 00 00  .....+..........
  FAE81  .data 01 00 84 bf 00 2b 01 0e 16 0f 40 00 1a 0f 40 00  .....+....@...@.
  FAE91  .data 1e 0f 40 00 22 0f 40 00 26 0f 40 00 2a 0f 40 00  ..@.".@.&.@.*.@.
  FAEA1  .data 2e 0f 40 00 32 0f 40 00 36 0f 40 00 3a 0f 40 00  ..@.2.@.6.@.:.@.
  FAEB1  .data 3e 0f 40 00 42 0f 40 00 46 0f 40 00 4a 0f 40 00  >.@.B.@.F.@.J.@.
  FAEC1  .data 4e 0f 40 00 52 0f 40 00 56 0f 40 00 5a 0f 40 00  N.@.R.@.V.@.Z.@.
  FAED1  .data 5e 0f 40 00 62 0f 40 00 66 0f 40 00 6a 0f 40 00  ^.@.b.@.f.@.j.@.
  FAEE1  .data 53 45 49 00 52 45 46 00 42 45 54 00 42 45 43 00  SEI.REF.BET.BEC.
  FAEF1  .data 42 45 53 00 58 52 31 00 58 52 32 00 43 4c 49 00  BES.XR1.XR2.CLI.
  FAF01  .data 45 4d 46 00 54 45 49 00 41 55 58 00 42 45 49 00  EMF.TEI.AUX.BEI.
  FAF11  .data 20 20 20 00 20 20 20 00 20 20 20 00 20 20 20 00     .   .   .   .
  FAF21  .data 42 45 49 00 43 4c 49 00 45 4d 46 00 54 45 49 00  BEI.CLI.EMF.TEI.
  FAF31  .data 41 55 58 00 41 55 58 00 01 00 00 00 00 00 00 00  AUX.AUX.........
  FAF41  .data 00 00 22 1b 84 a7 00 37 01 0a 20 20 20 20 20 20  .."....7..      
  FAF51  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAF61  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAF71  .data 20 20 00 20 20 20 20 20 20 20 20 20 20 20 20 20    .             
  FAF81  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAF91  .data 20 20 20 20 20 20 20 20 20 20 20 00 20 20 20 20             .    
  FAFA1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAFB1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAFC1  .data 20 20 20 20 00 20 20 20 20 20 20 20 20 20 20 20      .           
  FAFD1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FAFE1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 00 84 a7               ...
  FAFF1  .data 00 41 01 0e 20 20 20 20 20 20 20 20 20 20 20 20  .A..            
  FB001  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB011  .data 20 20 20 20 20 20 20 20 20 20 20 20 00 20 20 20              .   
  FB021  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB031  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB041  .data 20 20 20 20 20 00 20 20 20 20 20 20 20 20 20 20       .          
  FB051  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB061  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 00 20                . 
  FB071  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB081  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB091  .data 20 20 20 20 20 20 20 00 84 a7 00 4c 01 02 20 20         ....L..  
  FB0A1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB0B1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB0C1  .data 20 20 20 20 20 20 00 20 20 20 20 20 20 20 20 20        .         
  FB0D1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB0E1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 00                 .
  FB0F1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB101  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB111  .data 20 20 20 20 20 20 20 20 00 20 20 20 20 20 20 20          .       
  FB121  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB131  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB141  .data 20 00 84 09 00 56 01 06 20 20 20 20 20 00 84 0c   ....V..     ...
  FB151  .data 00 56 01 0c 20 20 20 20 20 20 20 20 00 84 09 00  .V..        ....
  FB161  .data 57 01 05 20 20 20 20 20 00 84 0c 00 57 01 0b 20  W..     ....W.. 
  FB171  .data 20 20 20 20 20 20 20 00 84 08 00 58 01 04 20 20         ....X..  
  FB181  .data 20 20 00 84 06 00 58 01 09 30 30 00 84 06 00 58    ....X..00....X
  FB191  .data 01 0c 30 30 00 84 09 00 58 01 0f 20 20 20 20 20  ..00....X..     
  FB1A1  .data 00 84 07 00 59 01 05 20 20 20 00 84 a7 00 59 01  ....Y..   ....Y.
  FB1B1  .data 09 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20  .               
  FB1C1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB1D1  .data 20 20 20 20 20 20 20 20 20 00 20 20 20 20 20 20           .      
  FB1E1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB1F1  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB201  .data 20 20 00 20 20 20 20 20 20 20 20 20 20 20 20 20    .             
  FB211  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB221  .data 20 20 20 20 20 20 20 20 20 20 20 00 20 20 20 20             .    
  FB231  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB241  .data 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20 20                  
  FB251  .data 20 20 20 20 00 84 3f 00 63 01 0e 00 00 00 00 00      ..?.c.......
  FB261  .data 00 00 00 15 15 50 12 40 00 65 12 40 00 43 4e 54  .....P.@.e.@.CNT
  FB271  .data 2d 2d 2d 2d 2d 2d 2d 2d 2b 2d 2d 2d 2d 2d 2d 2d  --------+-------
  FB281  .data 2d 00 42 52 54 2d 2d 2d 2d 2d 2d 2d 2d 2b 2d 2d  -.BRT--------+--
  FB291  .data 2d 2d 2d 2d 2d 2d 00 84 65 00 67 01 0a 00 00 00  ------..e.g.....
  FB2A1  .data 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00  ................
  FB2B1  .data 00 00 00 00 00 00 00 00 00 fe ff 49 6e 76 61 6c  ...........Inval
  FB2C1  .data 69 64 20 73 74 61 63 6b 20 73 69 7a 65 0d 0a 00  id stack size...
  FB2D1  .data 49 6e 73 75 66 66 69 63 69 65 6e 74 20 6d 65 6d  Insufficient mem
  FB2E1  .data 6f 72 79 0d 0a 00 2a 2a 2a 20 53 54 41 43 4b 20  ory...*** STACK 
  FB2F1  .data 4f 56 45 52 46 4c 4f 57 20 2a 2a 2a 0d 0a 00 84  OVERFLOW ***....
  FB301  .data 05 00 6d 01 0c 00 00 84 47 00 6d 01 0e 57 61 72  ..m.....G.m..War
  FB311  .data 6e 69 6e 67 3a 20 6d 65 6d 6f 72 79 20 61 74 20  ning: memory at 
  FB321  .data 61 64 64 72 20 30 20 6d 6f 64 69 66 69 65 64 2c  addr 0 modified,
  FB331  .data 20 70 6f 73 73 69 62 6c 79 20 74 68 72 75 20 61   possibly thru a
  FB341  .data 20 4e 55 4c 4c 20 70 6f 69 6e 74 65 72 2e 0d 0a   NULL pointer...
  FB351  .data 00 ff 00 00 ff ff ff ff ff ff ff ff ff ff ff ff  ................
  FB361  .fill 19584 x FF
  FFFE1  .data ff ff ff ff ff ff ff ff ff ff ff ff ff ff ff     ...............
  FFFF:0000  ea2703baf8     ljmp start
  FFFF5  .fill 11 x FF
