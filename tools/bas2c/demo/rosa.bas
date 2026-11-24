10 REM *** rosa polare ***
20 CLS
30 LET cx = 336
40 LET cy = 268
50 COLOR 12
60 CIRCLE(cx, cy), 250
70 COLOR 10
80 PSET(cx, cy)
90 FOR t = 1 TO 628
100 r = 220 * SIN(t / 50)
110 x = cx + r * COS(t / 100)
120 y = cy + r * SIN(t / 100)
130 LINE -(x, y)
140 NEXT t
150 COLOR 15
160 PRINT "bas2c: rosa polare"
170 END
