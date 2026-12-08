00000000 <delay_us>:
   0:	b158      	cbz	r0, 1a <delay_us+0x1a>
   2:	2306      	movs	r3, #6
   4:	fba0 3203 	umull	r3, r2, r0, r3
   8:	2a00      	cmp	r2, #0
   a:	bf18      	it	ne
   c:	f04f 33ff 	movne.w	r3, #4294967295	@ 0xffffffff
  10:	4618      	mov	r0, r3
  12:	f1a0 0001 	sub.w	r0, r0, #1
  16:	2800      	cmp	r0, #0
  18:	d1fb      	bne.n	12 <delay_us+0x12>
  1a:	4770      	bx	lr

0000001c <delay_ms>:
  1c:	b148      	cbz	r0, 32 <delay_ms+0x16>
  1e:	f241 7270 	movw	r2, #6000	@ 0x1770
  22:	1e43      	subs	r3, r0, #1
  24:	4610      	mov	r0, r2
  26:	f1a0 0001 	sub.w	r0, r0, #1
  2a:	2800      	cmp	r0, #0
  2c:	d1fb      	bne.n	26 <delay_ms+0xa>
  2e:	3b01      	subs	r3, #1
  30:	d2f8      	bcs.n	24 <delay_ms+0x8>
  32:	4770      	bx	lr
