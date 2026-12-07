#include<stdio.h>

int main(int argc,char *argv) {
    if(argc < 2) {
        printf("No argument given");
        return 1;
    }
    FILE *f = fopen(argv[1],"rb");
    uint8_t zf = 1;
    uint8_t ram[256] = {0};
    uint8_t cmd[4096] = {0};
    uint8_t disk[65536] = {0};
    uint16_t diskptr = 0;
    if (f) { fread(cmd, 1, sizeof(cmd), f); fclose(f); }
    else {printf("Could not find file"); return 1;}

    int inc = 1;
    for(int i = 0;i < 4096; i += inc) {
        switch(cmd[i]/16) {
            case 0x0: {
                return cmd[i] % 16;
                inc = 1;
                break;
            }
            case 0x1: {
                i = (cmd[i] % 16) * cmd[i + 1];
                inc = 2;
                break;
            }
            case 0x2: {
                if(zf) {
                    i = (cmd[i] % 16) * cmd[i + 1];
                }
                inc = 2;
                break;
            }
            case 0x3: {
                if(!zf) {
                    i = (cmd[i] % 16) * cmd[i + 1];
                }
                inc = 2;
                break;
            }
            case 0x4: {
                zf = if (cmd[i + 1] == 0);
                inc = 2;
                break;
            }
            case 0x5: {
                ram[cmd[i+1]] = cmd[i+2];
                inc = 3;
                break;
            }
            case 0x6: {
                diskptr = cmd[i+1]*256 + cmd[i+2];
                inc = 3;
                break;
            }
            case 0x7
        }
    }
}