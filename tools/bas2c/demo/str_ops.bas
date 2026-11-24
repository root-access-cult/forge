10 REM *** confronto e concatenazione stringhe ***
20 LET a$ = "hello"
30 LET b$ = "world"
40 PRINT "a$="; a$
50 PRINT "b$="; b$
60 PRINT "a$+b$="; a$+b$
70 IF a$="hello" THEN PRINT "a$ e hello"
80 IF a$<>"world" THEN PRINT "a$ non e world"
90 LET c$ = a$+" "+b$
100 PRINT "c$="; c$
110 END
