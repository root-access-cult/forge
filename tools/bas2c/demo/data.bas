10 REM *** test READ/DATA/RESTORE ***
20 READ a, b$, c
30 PRINT "a="; a
40 PRINT "b$="; b$
50 PRINT "c="; c
60 RESTORE
70 READ x, y$
80 PRINT "Dopo RESTORE: x="; x; " y$="; y$
90 DATA 42, "Hello World", 3.14159
100 DATA 99, "Ciao"
110 END
