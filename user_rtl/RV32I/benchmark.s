.option norvc
.text
_start:
  addi x1,x0,1
loop:
  addi x1,x1,1
  addi x2,x1,7
  xor x3,x1,x2
  sw x3,512(x0)
  lw x4,512(x0)
  andi x4,x4,255
  bne x4,x0,loop
  jal x0,_start
