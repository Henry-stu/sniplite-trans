/* draw_icons.inc: the toolbar icon programs run by d_icon in draw.S.
 * Every coordinate is a float, written as its bit pattern.
 * Op: .byte kind, n, width, alpha. kind 1 polyline of n points, 2 convex polygon,
 * 3 ellipse (center, then radii in grid units), 0 end. width 0 sw, 1 sw*1.15,
 * 2 sw*1.1, 3 5*u. alpha 0 = 255, 1 = 110. Points are grid units (0..20). */
.Lic_rect:
        .byte 1, 5, 0, 0
        .long 0x40400000, 0x40900000
        .long 0x41880000, 0x40900000
        .long 0x41880000, 0x41780000
        .long 0x40400000, 0x41780000
        .long 0x40400000, 0x40900000
        .byte 0, 0, 0, 0
.Lic_ellipse:
        .byte 3, 0, 0, 0
        .long 0x41200000, 0x41200000, 0x40E00000, 0x40B00000
        .byte 0, 0, 0, 0
.Lic_line:
        .byte 1, 2, 0, 0
        .long 0x40900000, 0x41780000
        .long 0x41780000, 0x40900000
        .byte 0, 0, 0, 0
.Lic_arrow:
        .byte 2, 3, 0, 0
        .float 3.0,17.0, 10.5,6.5, 13.5,9.5
        .byte 2, 3, 0, 0
        .float 17.0,3.0, 9.0,5.0, 15.0,11.0
        .byte 0, 0, 0, 0
.Lic_star:
        .byte 1, 11, 0, 0
        .float 10.0,2.1, 12.3,7.5, 18.1,8.0, 13.7,11.9, 15.0,17.6
        .float 10.0,14.6, 5.0,17.6, 6.3,11.9, 1.9,8.0, 7.7,7.5, 10.0,2.1
        .byte 0, 0, 0, 0
.Lic_arrow_uniform:
        .byte 1, 2, 0, 0
        .long 0x40900000, 0x41780000
        .long 0x41480000, 0x40F00000
        .byte 2, 3, 0, 0
        .long 0x41840000, 0x40600000
        .long 0x411CCCCD, 0x40B9999A
        .long 0x41633333, 0x41233333
        .byte 0, 0, 0, 0
.Lic_pen:
        .byte 1, 11, 0, 0
        .long 0x3FB126E9, 0x4195D4FE
        .long 0x3F9D4FDF, 0x4195B22D
        .long 0x3F9DB22D, 0x41941062
        .long 0x3FA70A3D, 0x41908B44
        .long 0x3FBD2F1B, 0x418B4DD3
        .long 0x400E6666, 0x41700831
        .long 0x401E76C9, 0x41670A3D
        .long 0x402DA1CB, 0x4161020C
        .long 0x408B1AA0, 0x41460419
        .long 0x415449BA, 0x405D1EB8
        .long 0x4183F9DB, 0x40D66E98
        .byte 1, 10, 0, 0
        .long 0x4183F9DB, 0x40D66E98
        .long 0x40D8F5C3, 0x41838106
        .long 0x40C245A2, 0x41889BA6
        .long 0x40B9C28F, 0x418A3333
        .long 0x40B170A4, 0x418B5E35
        .long 0x40A07AE1, 0x418D3B64
        .long 0x4086F1AA, 0x418F9BA6
        .long 0x40216873, 0x4193E354
        .long 0x3FE16873, 0x41956C8B
        .long 0x3FB126E9, 0x4195D4FE
        .byte 1, 9, 0, 0
        .long 0x41681893, 0x4010F5C3
        .long 0x417B6042, 0x3FAB020C
        .long 0x4188645A, 0x3FC08312
        .long 0x418F1062, 0x400D3F7D
        .long 0x41947AE1, 0x4049999A
        .long 0x419624DD, 0x407A1CAC
        .long 0x41952D0E, 0x4090D4FE
        .long 0x418DD70A, 0x40AFA5E3
        .long 0x41681893, 0x4010F5C3
        .byte 0, 0, 0, 0
        .byte 0, 0, 0, 0
.Lic_marker:
        .byte 1, 2, 3, 1
        .long 0x40B00000, 0x41580000
        .long 0x41680000, 0x40900000
        .byte 1, 2, 0, 0
        .long 0x40400000, 0x4189999A
        .long 0x41880000, 0x4189999A
        .byte 0, 0, 0, 0
.Lic_text:
        .byte 1, 2, 1, 0
        .long 0x40900000, 0x40866666
        .long 0x41780000, 0x40866666
        .byte 1, 2, 1, 0
        .long 0x41200000, 0x40866666
        .long 0x41200000, 0x41840000
        .byte 0, 0, 0, 0
.Lic_number:
        .byte 3, 0, 0, 0
        .long 0x41200000, 0x41200000, 0x40ECCCCD, 0x40ECCCCD
        .byte 1, 3, 0, 0
        .long 0x41033333, 0x40F33333
        .long 0x4129999A, 0x40BCCCCD
        .long 0x4129999A, 0x4164CCCD
        .byte 0, 0, 0, 0
/* spotlight: a dimmed surround (the marker's translucent stroke) around a framed area */
.Lic_spot:
        .byte 1, 5, 3, 1
        .long 0x40600000, 0x40600000
        .long 0x41840000, 0x40600000
        .long 0x41840000, 0x41840000
        .long 0x40600000, 0x41840000
        .long 0x40600000, 0x40600000
        .byte 1, 5, 0, 0
        .long 0x40D00000, 0x40D00000
        .long 0x41580000, 0x40D00000
        .long 0x41580000, 0x41580000
        .long 0x40D00000, 0x41580000
        .long 0x40D00000, 0x40D00000
        .byte 0, 0, 0, 0
/* magnifier: a lens and its handle */
.Lic_lens:
        .byte 3, 0, 0, 0
        .long 0x41080000, 0x41080000, 0x40B00000, 0x40B00000
        .byte 1, 2, 1, 0
        .long 0x4149999A, 0x4149999A
        .long 0x41880000, 0x41880000
        .byte 0, 0, 0, 0
.Lic_undo:
        .byte 1, 11, 0, 0
        .long 0x40D00000, 0x40E00000
        .long 0x41400000, 0x40E00000
        .long 0x415A05C1, 0x40EA5A36
        .long 0x41701551, 0x4103EAB0
        .long 0x417ED2E5, 0x4119FA40
        .long 0x41820000, 0x41340001
        .long 0x417ED2E5, 0x414E05C2
        .long 0x41701550, 0x41641551
        .long 0x415A05C0, 0x4172D2E6
        .long 0x413FFFFF, 0x41780000
        .long 0x40E00000, 0x41780000
        .byte 2, 3, 0, 0
        .long 0x40400000, 0x40E00000
        .long 0x40E00000, 0x40666666
        .long 0x40E00000, 0x41266666
        .byte 0, 0, 0, 0
.Lic_redo:
        .byte 1, 11, 0, 0
        .long 0x41580000, 0x40E00000
        .long 0x41000000, 0x40E00000
        .long 0x40CBF47E, 0x40EA5A36
        .long 0x409FD55E, 0x4103EAB0
        .long 0x40825A36, 0x4119FA40
        .long 0x40700000, 0x41340001
        .long 0x40825A36, 0x414E05C2
        .long 0x409FD560, 0x41641551
        .long 0x40CBF480, 0x4172D2E6
        .long 0x41000001, 0x41780000
        .long 0x41500000, 0x41780000
        .byte 2, 3, 0, 0
        .long 0x41880000, 0x40E00000
        .long 0x41500000, 0x40666666
        .long 0x41500000, 0x41266666
        .byte 0, 0, 0, 0
.Lic_pin:
        .byte 2, 4, 0, 0
        .long 0x40E00000, 0x40200000
        .long 0x41500000, 0x40200000
        .long 0x41500000, 0x40933333
        .long 0x40E00000, 0x40933333
        .byte 2, 4, 0, 0
        .long 0x41033333, 0x40933333
        .long 0x413CCCCD, 0x40933333
        .long 0x414CCCCD, 0x4129999A
        .long 0x40E66666, 0x4129999A
        .byte 2, 4, 0, 0
        .long 0x40900000, 0x4129999A
        .long 0x41780000, 0x4129999A
        .long 0x41780000, 0x41466666
        .long 0x40900000, 0x41466666
        .byte 1, 2, 0, 0
        .long 0x41200000, 0x41466666
        .long 0x41200000, 0x418E6666
        .byte 0, 0, 0, 0
.Lic_save:
        .byte 1, 6, 0, 0
        .long 0x40600000, 0x40600000
        .long 0x41580000, 0x40600000
        .long 0x41840000, 0x40D00000
        .long 0x41840000, 0x41840000
        .long 0x40600000, 0x41840000
        .long 0x40600000, 0x40600000
        .byte 1, 4, 0, 0
        .long 0x40D00000, 0x40600000
        .long 0x40D00000, 0x40F00000
        .long 0x41480000, 0x40F00000
        .long 0x41480000, 0x40600000
        .byte 1, 4, 0, 0
        .long 0x40C00000, 0x41840000
        .long 0x40C00000, 0x41380000
        .long 0x41600000, 0x41380000
        .long 0x41600000, 0x41840000
        .byte 0, 0, 0, 0
.Lic_close:
        .byte 1, 2, 0, 0
        .long 0x40B00000, 0x40B00000
        .long 0x41680000, 0x41680000
        .byte 1, 2, 0, 0
        .long 0x41680000, 0x40B00000
        .long 0x40B00000, 0x41680000
        .byte 0, 0, 0, 0
.Lic_ok:
        .byte 1, 3, 2, 0
        .long 0x40800000, 0x41280000
        .long 0x41033333, 0x416B3333
        .long 0x41800000, 0x40B9999A
        .byte 0, 0, 0, 0
/* recognize text: the corners of a frame around a letter T */
.Lic_ocr:
        .byte 1, 3, 0, 0
        .long 0x40400000, 0x40F00000
        .long 0x40400000, 0x40400000
        .long 0x40F00000, 0x40400000
        .byte 1, 3, 0, 0
        .long 0x41480000, 0x40400000
        .long 0x41880000, 0x40400000
        .long 0x41880000, 0x40F00000
        .byte 1, 3, 0, 0
        .long 0x41880000, 0x41480000
        .long 0x41880000, 0x41880000
        .long 0x41480000, 0x41880000
        .byte 1, 3, 0, 0
        .long 0x40F00000, 0x41880000
        .long 0x40400000, 0x41880000
        .long 0x40400000, 0x41480000
        .byte 1, 2, 0, 0
        .long 0x40E00000, 0x40F00000
        .long 0x41500000, 0x40F00000
        .byte 1, 2, 0, 0
        .long 0x41200000, 0x40F00000
        .long 0x41200000, 0x41580000
        .byte 0, 0, 0, 0
/* copy text: a letter T and, at its lower right, a clipboard (a board, its clip filled) */
.Lic_ocrcopy:
        .byte 1, 2, 0, 0
        .long 0x40000000, 0x40400000
        .long 0x41100000, 0x40400000
        .byte 1, 2, 0, 0
        .long 0x40B00000, 0x40400000
        .long 0x40B00000, 0x41380000
        .byte 1, 5, 0, 0
        .long 0x41100000, 0x41080000
        .long 0x418C0000, 0x41080000
        .long 0x418C0000, 0x418C0000
        .long 0x41100000, 0x418C0000
        .long 0x41100000, 0x41080000
        .byte 2, 4, 0, 0
        .long 0x41340000, 0x40D00000
        .long 0x41740000, 0x40D00000
        .long 0x41740000, 0x41200000
        .long 0x41340000, 0x41200000
        .byte 0, 0, 0, 0
/* long screenshot: a frame open at the bottom, and an arrow leaving it downwards */
.Lic_long:
        .byte 1, 2, 0, 0
        .long 0x4102B852, 0x40950E56
        .long 0x418DC49C, 0x40950E56
        .byte 1, 2, 0, 0
        .long 0x4102B852, 0x411FA9FC
        .long 0x418DC49C, 0x411FA9FC
        .byte 1, 2, 0, 0
        .long 0x4102B852, 0x4173BA5E
        .long 0x418DC49C, 0x4173BA5E
        .byte 1, 2, 0, 0
        .long 0x4097A5E3, 0x40566666
        .long 0x4097A5E3, 0x41853333
        .byte 1, 3, 0, 0
        .long 0x40347AE1, 0x4090624E
        .long 0x4097A5E3, 0x3FF70A3D
        .long 0x40D4FDF4, 0x4090624E
        .byte 1, 3, 0, 0
        .long 0x40347AE1, 0x4177CED9
        .long 0x4097A5E3, 0x41908F5C
        .long 0x40D4FDF4, 0x4177CED9
        .byte 0, 0, 0, 0
        .byte 0, 0, 0, 0
/* to the front: an arrow up to a line at the top */
.Lic_front:
        .byte 1, 2, 0, 0
        .long 0x40800000, 0x40900000
        .long 0x41800000, 0x40900000
        .byte 1, 2, 0, 0
        .long 0x41200000, 0x41840000
        .long 0x41200000, 0x41080000
        .byte 1, 3, 0, 0
        .long 0x40C00000, 0x41480000
        .long 0x41200000, 0x41080000
        .long 0x41600000, 0x41480000
        .byte 0, 0, 0, 0
/* to the back: an arrow down to a line at the bottom */
.Lic_back:
        .byte 1, 2, 0, 0
        .long 0x40800000, 0x41780000
        .long 0x41800000, 0x41780000
        .byte 1, 2, 0, 0
        .long 0x41200000, 0x40600000
        .long 0x41200000, 0x41380000
        .byte 1, 3, 0, 0
        .long 0x40C00000, 0x40F00000
        .long 0x41200000, 0x41380000
        .long 0x41600000, 0x40F00000
        .byte 0, 0, 0, 0
/* Record: a camcorder body and an open lens hood. Both use the normal toolbar stroke. */
.Lic_rec:
        .byte 1, 9, 0, 0
        .float 3.5, 5, 11.5, 5, 12.5, 6, 12.5, 14, 11.5, 15
        .float 3.5, 15, 2.5, 14, 2.5, 6, 3.5, 5
        .byte 1, 4, 0, 0
        .float 12.5, 8.5, 17.75, 5.5, 17.75, 14.5, 12.5, 11.5
        .byte 0, 0, 0, 0
/* GIF: crisp geometric G, I, F letters centered in the 20x20 toolbar box. */
.Lic_gif:
        .byte 1, 10, 0, 0
        .float 7.5, 6.8, 6.7, 6.0, 3.0, 6.0, 2.0, 7.0, 2.0, 13.0
        .float 3.0, 14.0, 6.5, 14.0, 7.5, 13.0, 7.5, 10.2, 5.0, 10.2
        .byte 1, 2, 0, 0
        .float 10.2, 6.0, 10.2, 14.0
        .byte 1, 3, 0, 0
        .float 18.0, 6.0, 13.0, 6.0, 13.0, 14.0
        .byte 1, 2, 0, 0
        .float 13.0, 10.0, 17.2, 10.0
        .byte 0, 0, 0, 0
/* translate: a letter A, and an arrow that takes it somewhere else */
.Lic_trans:
        .byte 1, 10, 0, 0
        .long 0x40415810, 0x40D7DF3B
        .long 0x407A7EFA, 0x40A90E56
        .long 0x40A374BC, 0x4081BA5E
        .long 0x40D16873, 0x40479DB2
        .long 0x41026E98, 0x4021999A
        .long 0x411D9DB2, 0x40134396
        .long 0x4138E979, 0x401D6042
        .long 0x4152F9DB, 0x403F5C29
        .long 0x416A872B, 0x40779DB2
        .long 0x417E624E, 0x40A1A1CB
        .byte 1, 10, 0, 0
        .long 0x4187D4FE, 0x41541062
        .long 0x4180B021, 0x416B78D5
        .long 0x416E45A2, 0x417F22D1
        .long 0x41574BC7, 0x41870C4A
        .long 0x413D9168, 0x418BCCCD
        .long 0x4122624E, 0x418D978D
        .long 0x41071687, 0x418C53F8
        .long 0x40DA0C4A, 0x4188147B
        .long 0x40AAF1AA, 0x41810C4A
        .long 0x40833B64, 0x416F2F1B
        .byte 1, 3, 0, 0
        .long 0x4183999A, 0x4092D0E5
        .long 0x41859DB2, 0x40C04189
        .long 0x41758D50, 0x40B06A7F
        .byte 1, 3, 0, 0
        .long 0x40633333, 0x4176978D
        .long 0x4053126F, 0x415FDF3B
        .long 0x4094E560, 0x4167CAC1
        .byte 1, 2, 0, 0
        .long 0x40E33333, 0x41500000
        .long 0x41200000, 0x40E00000
        .byte 1, 2, 0, 0
        .long 0x41200000, 0x40E00000
        .long 0x414E6666, 0x41500000
        .byte 1, 2, 0, 0
        .long 0x41016042, 0x412F5C29
        .long 0x413E9FBE, 0x412F5C29
        .byte 0, 0, 0, 0
/* the mosaic icon's grid lines, (float)(3 + 3.5 * i) */
.Lic_mosaic_grid: .long 0x40400000, 0x40D00000, 0x41200000, 0x41580000, 0x41880000
.Lic_more:
        .byte 2, 6, 0, 0
        .float 3.4, 10, 4.2, 8.6, 5.8, 8.6, 6.6, 10, 5.8, 11.4, 4.2, 11.4
        .byte 2, 6, 0, 0
        .float 8.4, 10, 9.2, 8.6, 10.8, 8.6, 11.6, 10, 10.8, 11.4, 9.2, 11.4
        .byte 2, 6, 0, 0
        .float 13.4, 10, 14.2, 8.6, 15.8, 8.6, 16.6, 10, 15.8, 11.4, 14.2, 11.4
        .byte 0, 0, 0, 0
/* Five-pip die. Fill the pips so they remain legible at small toolbar sizes. */
.Lic_random_mosaic:
        .byte 1, 9, 0, 0
        .float 4.5, 2.5, 15.5, 2.5, 17.5, 4.5, 17.5, 15.5, 15.5, 17.5
        .float 4.5, 17.5, 2.5, 15.5, 2.5, 4.5, 4.5, 2.5
        .irp pos, 6.25, 13.75
        .byte 1, 2, 1, 0
        .float \pos, 6.25, \pos, 6.55
        .byte 1, 2, 1, 0
        .float \pos, 13.45, \pos, 13.75
        .endr
        .byte 1, 2, 1, 0
        .float 10, 9.85, 10, 10.15
        .byte 0, 0, 0, 0
/* Pipette pointing down-left. An open glass tube meets the collar and rubber bulb. */
.Lic_sampler:
        .byte 1, 7, 0, 0
        .float 9.7, 6.6, 4.6, 11.7, 4.35, 13.0, 4.8, 14.2
        .float 5.8, 15.2, 7.2, 15.05, 13.35, 8.9
        .byte 1, 2, 0, 0
        .float 5.2, 14.8, 2.7, 17.3
        .byte 1, 2, 3, 0
        .float 12.65, 7.35, 15.6, 4.4
        .byte 1, 2, 1, 0
        .float 8.8, 5.4, 14.6, 11.2
        .byte 0, 0, 0, 0
/* Recording toolbar icons (20x20 grid). Each op stays within 11 points. */
.Lic_play:
        .byte 2, 3, 0, 0
        .float 5.5, 3.5, 16.5, 10.0, 5.5, 16.5
        .byte 0, 0, 0, 0
.Lic_pause:
        .byte 2, 4, 0, 0
        .float 4.5, 4.0, 8.2, 4.0, 8.2, 16.0, 4.5, 16.0
        .byte 2, 4, 0, 0
        .float 11.8, 4.0, 15.5, 4.0, 15.5, 16.0, 11.8, 16.0
        .byte 0, 0, 0, 0
.Lic_stop:
        .byte 2, 4, 0, 0
        .float 4.8, 4.8, 15.2, 4.8, 15.2, 15.2, 4.8, 15.2
        .byte 0, 0, 0, 0
.Lic_trash:
        .byte 1, 2, 0, 0
        .float 3.5, 5.5, 16.5, 5.5
        .byte 1, 4, 0, 0
        .float 7.5, 5.5, 7.5, 3.3, 12.5, 3.3, 12.5, 5.5
        .byte 1, 4, 0, 0
        .float 5.0, 5.5, 6.0, 16.5, 14.0, 16.5, 15.0, 5.5
        .byte 1, 2, 0, 0
        .float 8.3, 8.2, 8.6, 13.8
        .byte 1, 2, 0, 0
        .float 11.7, 8.2, 11.4, 13.8
        .byte 0, 0, 0, 0
.Lic_cursor:
        .byte 1, 8, 0, 0
        .float 5.0, 2.5, 5.0, 15.8, 8.4, 12.2, 11.3, 17.5
        .float 13.3, 16.4, 10.4, 11.2, 15.2, 11.2, 5.0, 2.5
        .byte 0, 0, 0, 0
.Lic_volume:
        .byte 1, 7, 0, 0
        .float 3.0, 8.0, 6.2, 8.0, 10.5, 4.5, 10.5, 15.5
        .float 6.2, 12.0, 3.0, 12.0, 3.0, 8.0
        .byte 1, 5, 0, 0
        .float 13.2, 7.2, 14.3, 8.4, 14.7, 10.0, 14.3, 11.6, 13.2, 12.8
        .byte 1, 5, 0, 0
        .float 15.5, 5.2, 17.1, 7.2, 17.6, 10.0, 17.1, 12.8, 15.5, 14.8
        .byte 0, 0, 0, 0
.Lic_volume_off:
        .byte 1, 7, 0, 0
        .float 3.0, 8.0, 6.2, 8.0, 10.5, 4.5, 10.5, 15.5
        .float 6.2, 12.0, 3.0, 12.0, 3.0, 8.0
        .byte 1, 2, 0, 0
        .float 13.3, 7.5, 17.7, 12.5
        .byte 1, 2, 0, 0
        .float 17.7, 7.5, 13.3, 12.5
        .byte 0, 0, 0, 0
.Lic_mic:
        .byte 1, 9, 0, 0
        .float 7.6, 5.2, 8.4, 3.2, 11.6, 3.2, 12.4, 5.2, 12.4, 9.8
        .float 11.6, 11.8, 8.4, 11.8, 7.6, 9.8, 7.6, 5.2
        .byte 1, 7, 0, 0
        .float 5.0, 9.5, 5.5, 12.4, 7.6, 14.2, 10.0, 14.5
        .float 12.4, 14.2, 14.5, 12.4, 15.0, 9.5
        .byte 1, 2, 0, 0
        .float 10.0, 14.5, 10.0, 17.5
        .byte 1, 2, 0, 0
        .float 6.8, 17.5, 13.2, 17.5
        .byte 0, 0, 0, 0
.Lic_mic_off:
        .byte 1, 9, 0, 0
        .float 7.6, 5.2, 8.4, 3.2, 11.6, 3.2, 12.4, 5.2, 12.4, 9.8
        .float 11.6, 11.8, 8.4, 11.8, 7.6, 9.8, 7.6, 5.2
        .byte 1, 7, 0, 0
        .float 5.0, 9.5, 5.5, 12.4, 7.6, 14.2, 10.0, 14.5
        .float 12.4, 14.2, 14.5, 12.4, 15.0, 9.5
        .byte 1, 2, 0, 0
        .float 10.0, 14.5, 10.0, 17.5
        .byte 1, 2, 0, 0
        .float 6.8, 17.5, 13.2, 17.5
        .byte 1, 2, 1, 0
        .float 3.2, 3.2, 16.8, 16.8
        .byte 0, 0, 0, 0
