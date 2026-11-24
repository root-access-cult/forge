10 REM *** test RND ***
20 RANDOMIZE 42
30 PRINT "5 numeri random:"
40 FOR i = 1 TO 5
50 PRINT "  "; RND(1)
60 NEXT i
70 PRINT "RND senza parentesi:"
80 PRINT "  "; RND
90 PRINT "  "; RND
100 PRINT "RND in espressione:"
110 LET x = INT(RND * 100)
120 PRINT "  INT(RND*100) ="; x
130 END
