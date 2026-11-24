DEF FNz(x, y) = SIN(x ^ 2 + y ^ 2)

SCREEN 1, 640, 256, 4, 2

PALETTE 0, 0, 0, 0
PALETTE 1, 0, 0, 0
PALETTE 2, 0, 1, 0.7
PALETTE 3, 1, 0.4, 0

PRINT "[1] DISEGNO DELLO SCHELETRO"
PRINT
PRINT "[2] DISEGNO DELLA SUPERFICIE"
PRINT "Scegli: ";
INPUT scelta$

modo = VAL(scelta$) + 2
IF modo = 4 THEN modo = 0

PRINT "DISEGNO IN CORSO..."

INPUT "DENSITA' DELLE LINEE [1]-[2]"; de

ve = de / 10
IF ve > 0.2 THEN ve = 0.1

infl = 3
CLS

pi = 3.14159265358979
s = pi / (5 * infl)
f = infl
sc = COS(5 / 2)
sd = SIN(5 / 2)
cc = COS(pi / 4)
cd = SIN(pi / 4)

DIM y(639), q(639)

IF modo = 0 THEN
    FOR i = 0 TO 639
        y(i) = 255
    NEXT i

    FOR i = 0 TO 639
        q(i) = 255
    NEXT i
END IF

FOR aa = -f TO f STEP ve
    FOR bb = -f TO f STEP ve
        x = aa * s
        y = bb * s
        r = FNz(x, y)

        IF r = 0 THEN
            c0 = 0
        ELSE
            c0 = -2 * SIN(1 + r) / (r / 4 + 1.5) * 2
        END IF

        ' Proiezione 3D -> 2D con mappatura corretta allo schermo
        xs = 320 + (x * cc + y * cd) * 150
        ys = 200 - (x * sc + y * sd + c0) * 80

        IF bb = -f THEN
            xp = xs
            yp = ys
        ELSE
            GOSUB 20
            xp = xs
            yp = ys
        END IF
    NEXT bb
NEXT aa

PRINT "Premi INVIO per uscire..."
INPUT qq$
END

20
' Disegna linea tra (xp,yp) e (xs,ys)
IF modo = 3 THEN
    COLOR 3
    LINE -(xs, ys)
ELSE
    ' Modalità superficie: nasconde le linee posteriori
    dx = xs - xp
    dy = ys - yp

    IF ABS(dy) > ABS(dx) THEN GOTO 30

    dd = dy / dx
    t = 1
    IF dx < 0 THEN t = -1

    FOR i = xp TO xs STEP t
        m = yp + (i - xp) * dd
        GOSUB 40
    NEXT i
    RETURN

30
    dd = dx / dy
    t = 1
    IF dy < 0 THEN t = -1

    FOR m = yp TO ys STEP t
        l = xp + (m - yp) * dd
        GOSUB 40
    NEXT m
    RETURN
END IF
RETURN

40
' Disegna punto solo se è visibile (non nascosto da punti precedenti)
IF m > q(l) THEN
    COLOR 2
    PSET(l, m)
    q(l) = m
    RETURN
END IF

IF m < y(l) THEN
    COLOR 2
    PSET(l, m)
    y(l) = m
END IF
RETURN
