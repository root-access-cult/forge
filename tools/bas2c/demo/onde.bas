10 REM *** onde + cerchio, tutto da BASIC ***
20 CLS
30 FOR x = 0 TO 671
40 y = 268 + 100 * SIN(x / 50)
50 PSET(x, y), 10
60 NEXT x
70 FOR x = 0 TO 671
80 y = 268 + 60 * COS(x / 33)
90 PSET(x, y), 14
100 NEXT x
110 CIRCLE(336, 268), 180, 12
120 COLOR 15
130 PRINT "bas2c: due onde + cerchio"
140 END
