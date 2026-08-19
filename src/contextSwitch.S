// Vezbe 7 (Projekat - Sinhrona promena konteksta)

.global contextSwitch
.type contextSwitch, @function

contextSwitch:

sd ra, 0*8(a0)
sd sp, 1*8(a0)

ld ra, 0*8(a1)
ld sp, 1*8(a1)

ret