from pathlib import Path

# Now fix bas2c.c - the string functions parser
b=Path("bas2c.c"); sb=b.read_text()

# Find and replace the string function parsing block
# Look for the pattern that checks for '$' suffix
old_block = '''        if(s){
            char nms[64]; strcpy(nms,name);
            if(!strcasecmp(nms,"LEFT")){
              P=q+1; strcat(expb,"bas_left(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"RIGHT")){
              P=q+1; strcat(expb,"bas_right(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"MID")){
              P=q+1; strcat(expb,"bas_mid(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"CHR")){
              P=q+1; strcat(expb,"bas_chr(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"SPACE")){
              P=q+1; strcat(expb,"bas_space(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"STR")){
              P=q+1; strcat(expb,"bas_str(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
          }
          if(!s){
            if(!strcasecmp(name,"LEN")){
              P=q+1; strcat(expb,"bas_len(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
            if(!strcasecmp(name,"ASC")){
              P=q+1; strcat(expb,"bas_asc(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
            if(!strcasecmp(name,"VAL")){
              P=q+1; strcat(expb,"bas_val(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
          }'''

if old_block in sb:
    print("String function block found and is correct")
else:
    print("String function block NOT found - need to check current state")
    # Let's see what's actually there
    import re
    # Look for the area around LEFT/RIGHT/MID
    match = re.search(r'if\(!strcasecmp\(nms,"LEFT"\)\).*?etype=1; return;', sb, re.DOTALL)
    if match:
        print("Found LEFT parsing, showing context:")
        start = max(0, match.start() - 200)
        end = min(len(sb), match.end() + 200)
        print(sb[start:end])
    else:
        print("LEFT not found at all")
