A mini-c compiler for the MattBatWings Minecraft Redstone Computer\
https://www.youtube.com/@mattbatwings\
https://github.com/mattbatwings/BatPU-2\
\
\
Im hoping to continue this project in between my lecturing schedule. Ill try update more than last time :)\
\
MattBatWings has an assembly language for his custom instruction set CPU\
https://docs.google.com/spreadsheets/d/1Bj3wHV-JifR2vP4HRYoCWrdXYp3sGMG0Q58Nm56W4aI/edit?gid=0#gid=0\
\
I have made the tokenzier and parser for a mini-c variant \
This includes if, for, while for control flow \
variable and function definition \ 
arrays \
all the usual operators \
limited types void, bool, char, string (char array as we have in c) \
int is a signed char as per his ISA (this can be extended but requires asm methods for operations instead of native\
\
25 Dec : worked on the AST -> ASM code generation. Got most of the type promotions working during expression evaluation.\
Im trying to stick to c specs as much as possible. Arrays are more of an issue than I thought. The MattBatWings CPU doesnt have native MUL which makes multi-array indexing an issue, ie. int x[2][3]; x[a][b] ==> *(x + a*2 + b) Note the MUL which cant be done so easily.\
\
<img width="294" height="321" alt="image" src="https://github.com/user-attachments/assets/910a2845-63ed-417d-81a8-366452343eeb" />

<img width="706" height="733" alt="image" src="https://github.com/user-attachments/assets/02a9d421-d4f6-4bc3-a56f-65723d909cd8" />

<img width="618" height="705" alt="image" src="https://github.com/user-attachments/assets/ec5d6352-9120-42bb-a640-e47a7bb4fd24" />



