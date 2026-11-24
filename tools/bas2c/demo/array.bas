10 DIM v(5)
20 FOR i = 0 TO 4
30 v(i) = i * 10
40 NEXT i
50 FOR i = 0 TO 4
60 PRINT "v("; i; ")="; v(i)
70 NEXT i
80 IF v(2) > 15 THEN
90 PRINT "v(2) e grande"
100 END IF
110 END
