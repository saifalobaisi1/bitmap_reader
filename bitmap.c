#include <stdio.h>
#include <stdlib.h>

#pragma pack(push, 1)
struct header {
    unsigned short id;
    unsigned int  size;
    unsigned short reserved1;
    unsigned short reserved2;
    unsigned int offset;
};

struct info{
    unsigned int header_size;
    unsigned int width;
    unsigned int height;
    unsigned short planes;
    unsigned short bpp;
    unsigned int compression;
    unsigned int image_size;
    unsigned int ppm;
    unsigned int colors;
    unsigned int important_colors;
};
#pragma pack(pop)



int main(){
    struct header h;
    struct info i;
    
    FILE *file = fopen("tiny4x4_24bit.bmp", "rb");
    if (file != NULL){
        fread(&h,(sizeof(struct header)),1,file);
        if (h.id == 0x4D42){
            fread(&i,(sizeof(struct info)),1,file);

            printf("The file is a bitmap file with the size: %d bytes\n", h.size);
            printf("The resolution is: %d x %d pixels\n", i.width, i.height);
            printf("Pixel Data Size: %d bytes\n", i.image_size);
            printf("Pixels start at byte: %d\n", h.offset);
        }
        else
        printf("Not a BMP file\n");
        
        fclose(file);
    }
       
    return 0;
}