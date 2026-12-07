#include <stdio.h>
#include <unistd.h>
#include <termios.h>

int main() {
    unsigned char ram[65536] = {0};
    unsigned char stack[1024] = {0};
    int pointer = 0;
    int pcs[8] = {0}; //pcs = Program Counter Stack, used for CAL and RET
    unsigned char pcptr = 0; //psc pointer

    //flags
    int is0 = 1;
    int bigger = 0;
    int smaller = 0;

    char source[16];
    printf("Source file:");
    fgets(source,15,stdin);
    FILE *src = fopen(strcat(source,".bin"),"rb");

    int com;
    unsigned char par[2];
    int a = 0; int b = 0;
    while((com = fgetc(src)) != NULL) { //never forget that some people use w!ndows XD I pity them.
        fgets(pars,2,src);
        int n = pars[0]*256+pars[1];
        switch(com) {
            case 0x00:
                break;
            case 0x01:
                stack[pointer] = ram[n];
                stack[pointer] = 0;
                pointer--;
                break;
            case 0x02:
                ram[n] = stack[pointer];
                ram[n] = 0;
                pointer++;
                break;
            case 0x03:
                stack[pointer] = n;
                pointer++;
                break;
            case 0x04:
                int tmp = stack[pointer - 1];
                stack[pointer - 1] = stack[pointer];
                stack[pointer] = tmp;
                break;
            case 0x05:
                int tmp = stack[pointer - 2];
                stack[pointer - 2] = stack[pointer - 1];
                stack[pointer - 1] = stack[pointer];
                stack[pointer] = tmp;
                break;
            case 0x06:
                int tmp = stack[pointer - n];
                for(int i = n;i != pointer;i--) {
                    stack[pointer - i] = stack[pointer - (i - 1)];
                }
                stack[pointer] = tmp;
                break;
            case 0x07:
                pointer++;
                stack[pointer] = stack[pointer - 1];
                break;
            case 0x08:
                a = stack[pointer]; b = stack[pointer - 1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a+b;
                break;
            case 0x09:
                a = stack[pointer]; b = stack[pointer - 1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a-b;
                break;
            case 0x0A:
                a = stack[pointer]; b = stack[pointer - 1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a*b;
                break;
            case 0x0B:
                a = stack[pointer]; b = stack[pointer - 1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a/b;
                break;
            case 0x0C:
                stack[pointer]++;
                break;
            case 0x0D:
                stack[pointer]--;
                break;
            case 0x0E:
                stack[pointer] = 0;
                pointer--;
                break;
            case 0x0F:
                fseek(src,n,SEEK_SET);
                break;
            case 0x10:
                if (is0) fseek(src,n*3,SEEK_SET);
                break;
            case 0x11:
                if (!is0) fseek(src,n*3,SEEK_SET);
                break;
            case 0x12:
                if (bigger) fseek(src,n*3,SEEK_SET);
                break;
            case 0x13:
                if (smaller) fseek(src,n*3,SEEK_SET);
                break;
            case 0x14:
                if (!smaller && !bigger) fseek(src,n*3,SEEK_SET);
                break;
            case 0x15:
                if (smaller || bigger) fseek(src,n*3,SEEK_SET);
                break;
            case 0x16:
                a = stack[pointer]; b = stack[pointer - 1];
                stack[pointer] = 0;
                pointer--;
                is0 = a == 0;
                bigger = a > b;
                smaller = b > a;
                break;
            case 0x17:
                printf("\n%c",stack[pointer]);
                printf("\n")
                stack[pointer] = 0;
                pointer--;
                break;
            case 0x18:
                pointer++;
                printf("\n>");
                stack[pointer] = getchar();
                break;
            case 0x19:
                pcs[pcptr] = ftell(src);
                pcptr++;
                fseek(src,n*3,SEEK_SET);
                break;
            case 0x1A:
                pcptr--;
                fseek(src,pcs[pcptr],SEEK_SET);
                pcs[pcptr] = 0;
                break;
            case 0x1B:
                a = stack[pointer] & stack[pointer-1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a;
                break;
            case 0x1C:
                a = stack[pointer] | stack[pointer-1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a;
                break;
            case 0x1D:
                a = stack[pointer] ^ stack[pointer-1];
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a;
                break;
            case 0x1E:
                a = stack[pointer] << 1;
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a;
                break;
            case 0x1F:
                a = stack[pointer] >> 1;
                stack[pointer] = 0;
                pointer--;
                stack[pointer] = a;
                break;
            case 0xFF:
                return 0;
                break;
            default:
                printf("Unknown command");
                return 1;
                break;
            
        }
    }
    return 0;
}
