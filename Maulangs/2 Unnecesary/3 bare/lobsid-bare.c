#include<stdio.h>
int main() {
    unsigned char ram[256] = {0};
    unsigned char ptr = 0;
    unsigned char stack[4096] = {0};
    int sptr = 0;
    FILE *in = fopen("instructions","r");
    char past1 = ' ';
    char past2 = ' ';
    int c;
    int depth = 0;
    while((c = fgetc(in)) != '!' ) {
        if(c == '~') {
            // OPCODE 1        OPCODE 2      CODE                              EXPLANATION
            if(past1 == '0' && past2 == '0') ram[ptr]++; //                 increment ram value
            if(past1 == '0' && past2 == '1') ptr++; //                       increment pointer
            if(past1 == '0' && past2 == '2' && ram[ptr] != 0) rewind(in); //restart if not zero
            if(past1 == '0' && past2 == '3') printf("\n>%c",ram[ptr]); //     print ram value
            if(past1 == '1' && past2 == '0') ram[ptr]--; //                 decrement ram value
            if(past1 == '1' && past2 == '1') ptr--; //                       decrement pointer
            if(past1 == '1' && past2 == '2') { //                              push to stack
                stack[sptr] = ram[ptr];
                sptr++;
            } 
            if(past1 == '1' && past2 == '3') { //                              pop from stack
                sptr--;
                ram[ptr] = stack[sptr];
            } 
        }
        past2 = past1;
        past1 = c; }}