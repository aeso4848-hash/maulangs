#include <stdio.h>
#include <string.h>

int hex(char *text,int bytes) {
    int num = 0;
    for (int i = 0;i < bytes;i++) {
        num *= 16;
        if(text[i] >= '0' && text[i] <= '9') {
            num += text[i] - '0';
        }
        if(text[i] >= 'A' && text[i] <= 'F') {
            num += text[i] - 'A' + 10;
        }
        if(text[i] >= 'a' && text[i] <= 'f') {
            num += text[i] - 'a' + 10;
        }
    }
    return num;
}

int main() { //126 lines are pure comments, only 100 LOC
    char inname[16];
    printf("Input File:");
    fgets(inname,16,stdin);
    inname[strcspn(inname, "\n")] = 0;
    FILE *in = fopen(inname,"r");

    char outname[20];
    printf("Output File:");
    fgets(outname,15,stdin);
    outname[strcspn(outname, "\n")] = 0;
    strcat(outname,".bin");
    FILE *out = fopen(outname,"wb");


    char line[256];
    unsigned char byte = 0x00;
    unsigned char bn[2] = {0x0000};
    char mne[4] = {'\0'};
    char n1[5] = {'\0'};
    while (fgets(line,256,in) != NULL ) {
        while(line[0] == ';') {fgets(line,256,in);}
        for (int i = 0; line[i] != ';' && line[i] != '\0';i++) {
            if(i < 3) {
                mne[i] = line[i];
            } else if (i > 3 && i < 8) {
                n1[i - 4] = line[i];
            }
        }
        for (int i = 0; i < 3; i++) {
            if (mne[i] >= 'A' && mne[i] <= 'Z') {
                mne[i] += 32;
            }
        }
        bn = 0x0000 + hex(n1,4);

    /*  NAME  BYTECODE  EXPLANATION
        NOP = 0x00      Does nothing
        STR = 0x01      Pops stack and sets n1'th disk byte to it
        PUT = 0x02      Pushes n1'th disk byte to stack
        PSH = 0x03      Pushes n1 to stack
        SWP = 0x04      Swaps first 2 items of the stack
        RLL = 0x05      Barrel rolls 3 items
        PUL = 0x06      Pulls n1'th item (relative to top) to the top
        DUP = 0x07      Duplicates first item
        ADD = 0x08      Adds first two items, pushes result
        SUB = 0x09      Subtracts two items, pushes result
        MLT = 0x0A      Multiplies two items, pushes result
        DIV = 0x0B      Divides two items, pushes result
        INC = 0x0C      increments first item
        DEC = 0x0D      decrements first item
        DRP = 0x0E      Drops first item

        JMP = 0x0F      Jumps to n1'th command unconditionally
        JP0 = 0x10      Jumps to n1'th command if 0 flag is on
        JP1 = 0x11      Jumps to n1'th command if 0 flag is off
        JPB = 0x12      Jumps to n1'th command if BIGGER flag is on
        JPS = 0x13      Jumps to n1'th command if SMALLER flag is on
        JPE = 0x14      Jumps to n1'th command if BIGGER NOR SMALLER
        JPU = 0x15      Jumps to n1'th command if BIGGER OR SMALLER
        CMP = 0x16      Compares top two items of the stack and updates flags

        OUT = 0x17     Outputs from stack to stdout
        ASK = 0x18      Inputs a character and pushes to stack

        CAL = 0x19      Pushes Program counter to PC stack, then jumps to n1'th command
        RET = 0x1A      Pops the PC stack and jumps to there

        AND = 0x1B      ANDs top two items of the stack, pushes result
        IOR = 0x1C      IORs top two items of the stack, pushes result
        XOR = 0x1D      XORs top two items of the stack, pushes result
        SHL = 0x1E      Shifts the top item left
        SHR = 0x1F      Shifts the top item right

        END = 0xFF      Ends everything, put automatticcaly to the end, not a usable command
    */
        const char opcodes[][4] = {
        "nop", "str", "put", "psh", "swp", "rll", "pul", "dup", 
        "add", "sub", "mlt", "div", "inc", "dec", "drp", "jmp", 
        "jp0", "jp1", "jpb", "jps", "jpe", "jpu", "cmp", "out",
        "ask", "cal", "ret", "and", "ior", "xor", "shl", "shr" };

        byte = 0x00; // Default to NOP
        for (int i = 0; i < sizeof(opcodes)/sizeof(opcodes[0]); i++) {
            if (strcmp(mne, opcodes[i]) == 0) { byte = i; break; }
        }

        /* if (strcmp(mne, "nop") == 0) { //OLD CODE
            byte = 0x00;
        } else if (strcmp(mne, "str") == 0) {
            byte = 0x01;
        } else if (strcmp(mne, "put") == 0) {
            byte = 0x02;
        } else if (strcmp(mne, "psh") == 0) {
            byte = 0x03;
        } else if (strcmp(mne, "swp") == 0) {
            byte = 0x04;
        } else if (strcmp(mne, "rll") == 0) {
            byte = 0x05;
        } else if (strcmp(mne, "pul") == 0) {
            byte = 0x06;
        } el        unsigned char n2_b[] = { hex(n2, 2), hex(n2 + 2, 2) };
        for (int i = 0; i < 2; i++) fwrite(&n2_b[i], 1, 1, out);se if (strcmp(mne, "dup") == 0) {
            byte = 0x07;
        } else if (strcmp(mne, "add") == 0) {
            byte = 0x08;
        } else if (strcmp(mne, "sub") == 0) {
            byte = 0x09;
        } else if (strcmp(mne, "mlt") == 0) {
            byte = 0x0A;
        } else if (strcmp(mne, "div") == 0) {
            byte = 0x0B;
        } else if (strcmp(mne, "inc") == 0) {
            byte = 0x0C;
        } else if (strcmp(mne, "dec") == 0) {
            byte = 0x0D;
        } else if (strcmp(mne, "drp") == 0) {
            byte = 0x0E;
        } else if (strcmp(mne, "jmp") == 0) {
            byte = 0x0F;
        } else if (strcmp(mne, "jp0") == 0) {
            byte = 0x10;
        } else if (strcmp(mne, "jp1") == 0) {
            byte = 0x11;
        } else if (strcmp(mne, "jpb") == 0) {
            byte = 0x12;
        } else if (strcmp(mne, "jps") == 0) {
            byte = 0x13;
        } else if (strcmp(mne, "jpe") == 0) {
            byte = 0x14;
        } else if (strcmp(mne, "jpu") == 0) {
            byte = 0x15;
        } else if (strcmp(mne, "cmp") == 0) {
            byte = 0x16;
        } else if (strcmp(mne, "cfw") == 0) {
            byte = 0x17;
        } else if (strcmp(mne, "cfr") == 0) {
            byte = 0x18;
        } else if (strcmp(mne, "cfs") == 0) {
            byte = 0x19;
        } else if (strcmp(mne, "cdr") == 0) {
            byte = 0x1A;
        } else if (strcmp(mne, "rdf") == 0) {
            byte = 0x1B;
        } else if (strcmp(mne, "wrf") == 0) {
            byte = 0x1C;
        } else if (strcmp(mne, "dlf") == 0) {
            byte = 0x1D;
        } else if (strcmp(mne, "hal") == 0) {
            byte = 0x1E;
        } else if (strcmp(mne, "cdf") == 0) {
            byte = 0x1F;
        } else if (strcmp(mne, "cdb") == 0) {
            byte = 0x20;
        } else if (strcmp(mne, "out") == 0) {
            byte = 0x21;
        } else if (strcmp(mne, "ask") == 0) {
            byte = 0x22;
        } else if (strcmp(mne, "cal") == 0) {
            byte = 0x23;
        } else if (strcmp(mne, "ret") == 0) {
            byte = 0x24;
        } else if (strcmp(mne, "and") == 0) {
            byte = 0x25;
        } else if (strcmp(mne, "ior") == 0) {
            byte = 0x26;
        } else if (strcmp(mne, "xor") == 0) {
            byte = 0x27;
        } else if (strcmp(mne, "shl") == 0) {
            byte = 0x28;
        } else if (strcmp(mne, "shr") == 0) {
            byte = 0x29;
        } else {
            byte = 0x00;
        } */

        fwrite(&byte,1,1,out);

        // Pass 2 to read 2 hex characters (1 byte) at a time
        unsigned char n1_b[] = { hex(n1, 2), hex(n1 + 2, 2) };
        for (int i = 0; i < 2; i++) fwrite(&n1_b[i], 1, 1, out);
    }
    const int END = 0xFF;
    fwrite(&END,1,1,out);
    fclose(in);
    fclose(out);
    return 0;
}
