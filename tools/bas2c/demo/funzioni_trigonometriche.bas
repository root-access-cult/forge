DEF FNz(x, y) = SIN(x ^ 2 + y ^ 2)

SCREEN 1, 640, 256, 4, 2

WINDOW 2, SPACE$(20) + "MODALITA DI VISUALIZZAZIONE DEL GRAFICO:"
PALETTE 0, 0, 0, 0
PALETTE 2, 0, 1, 0.7
PALETTE 3, 1, 0.4, 0
LOCATE 5, 1
COLOR 3

PRINT "[1] DISEGNO DELLO SCHELETRO"
PRINT
PRINT "[2] DISEGNO DELLA SUPERFICIE"

10 a$ = INKEY$
IF a$ = "" THEN GOTO 10

ss = VAL(a$) + 2
IF ss = 4 THEN ss = 0

LOCATE 10, 1
COLOR 2
PRINT "DISEGNO IN CORSO..."

INPUT "DENSITA' DELLE LINEE [1]-[2]"; de

ve = de / 10
IF ve > 0.2 THEN ve = 0.1

PALETTE 1, 0, 0, 0
infl = 3
CLS

pi = 3.1415926535897932384626433832795
s = pi / (5 * infl)   !!!  da verificare
f = infl              !!!  da verificare
sc = COS(5 / 2)
sd = SIN(5 / 2)
cc = COS(pi / 4)
cd = SIN(pi / 4)

IF ss = 0 THEN
    DIM y(639), q(639)

    FOR i = 0 TO 639
        y(i) = 255
    NEXT i

    FOR i = 0 TO 639
        q(i) = 255
    NEXT i
END IF

FOR a = -f TO f STEP ve
    FOR b = -f TO f STEP ve
        x = a * s
        y = b * s
        r = FNz(x, y)

        IF r = 0 THEN
            c = 15
        ELSE
            c0 = -2 * SIN(1 + r) / (r / 4 + 1.5) * 2
        END IF

        xs = 320 + (x * cc + y * cd) * 120
        ys = 90 + (x * sc + y * sd + c0) * 20

        IF b = f THEN
            xp = xs
            yp = ys
        ELSE
            GOSUB 20
            xp = xs
            yp = ys
        END IF
    NEXT b
NEXT a

BEEP

15 b$ = INKEY$
IF b$ = "" THEN GOTO 15

SCREEN CLOSE 1
LIST Funzione
END

20
dx = xs - xp
dy = ys - yp

IF ABS(dy) > ABS(dx) THEN GOTO 30

dd = dy / dx
t = 1 + ss
IF dx < 0 THEN t = -1 - ss

FOR i = xp TO xs STEP t
    m = yp + (i - xp) * dd
    GOSUB 40
NEXT i

RETURN

30
dd = dx / dy
t = 1 + ss
IF dy < 0 THEN t = -1 - ss

FOR m = yp TO ys STEP t
    l = xp + (m - yp) * dd
    GOSUB 40
NEXT m

RETURN

40
IF ss = 3 THEN GOSUB scheletro

IF m > q(l) THEN
    PSET(l, m), 2
    q(l) = m
    GOTO punti
END IF

IF m < y(l) THEN
    PSET(l, m), 2
    y(l) = m
END IF

punti:
IF m < y(l) THEN y(l) = m
RETURN

scheletro:
IF i = xp THEN
    PSET(xp, yp), 3
ELSE
    LINE -(xs, ys), 3
END IF
RETURN
