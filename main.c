#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t bfType; // se usa para definir que tipo de archivo es, 0x4D42 en hexa y BM en ASCII
    uint32_t bfSize; // con esto se define el tamaño del archivo
    uint16_t bfReserved1;
    uint16_t bfReserved2; // se usan para llegar a los 14 bytes que se esperan en un .BMP
    uint32_t bfOffBits; // desplazamiento en bytes
} BITMAPFILEHEADER;  // estructura para el archivo

typedef struct {
    uint32_t biSize; //tamaño en bytes de la estructura, 40 bytes
    int32_t  biancho; // ancho de la imagen
    int32_t  bialto; // alto de la imagen en pixeles
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER; // estructura para los colores
#pragma pack(pop)

// Limite para cambiar valores y que esten dentro del rango
uint8_t cierre(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return (uint8_t)value;
}

// Transformacion a grises
void escala_gris(uint8_t color[3][3][3]) {
    for(int y = 0; y < 3; y++) {
        for(int x = 0; x < 3; x++) {

            uint8_t r = color[y][x][0];
            uint8_t g = color[y][x][1];
            uint8_t b = color[y][x][2];
            uint8_t gris = cierre((int)(0.299*r + 0.587*g + 0.114*b)); // formula para el gris = 0.299*R + 0.587*G + 0.114*B
            color[y][x][0] = gris;
            color[y][x][1] = gris;
            color[y][x][2] = gris;
        }
    }
}

// convolucion, aplica para un solo bit
void convolucion(uint8_t color[3][3][3], int kernel[3][3], uint8_t resul[3][3][3]) {

    for(int y = 0; y < 3; y++)
        for(int x = 0; x < 3; x++)
            for(int c = 0; c < 3; c++)
                resul[y][x][c] = color[y][x][c];

    for(int k = 0; k < 3; k++) {
        int sum = 0;
        for(int i = 0; i < 3; i++)
            for(int j = 0; j < 3; j++)
                sum += color[i][j][k] * kernel[i][j];
        resul[1][1][k] = cierre(sum);
    }
}

void crear_bmp(const char *nombre, int ancho, int alto, uint8_t color[3][3][3]) {
    FILE *f = fopen(nombre, "wb");
    if (!f) { perror("no se pudo abrir el archivo"); exit(1); }

    int largo = (ancho * 3 + 3) & (~3);
    int tamano = largo * alto;

    BITMAPFILEHEADER cabecera_ar = {
        .bfType = 0x4D42,
        .bfSize = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + tamano,
        .bfReserved1 = 0,
        .bfReserved2 = 0,
        .bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER)
    };
    BITMAPINFOHEADER cabecera_in = {
        .biSize = sizeof(BITMAPINFOHEADER),
        .biancho = ancho,
        .bialto = alto,
        .biPlanes = 1,
        .biBitCount = 24,
        .biCompression = 0,
        .biSizeImage = tamano,
        .biXPelsPerMeter = 0x0B13,
        .biYPelsPerMeter = 0x0B13,
        .biClrUsed = 0,
        .biClrImportant = 0
    };

    fwrite(&cabecera_ar, sizeof(cabecera_ar), 1, f);
    fwrite(&cabecera_in, sizeof(cabecera_in), 1, f);

    uint8_t fil[largo];
    for (int y = alto - 1; y >= 0; y--) {
        for (int x = 0; x < ancho; x++) {
            int idx = x * 3;
            fil[idx + 0] = color[y][x][2]; // azul
            fil[idx + 1] = color[y][x][1]; // verde
            fil[idx + 2] = color[y][x][0]; // rojo
        }
        for (int m = ancho * 3; m < largo; m++)
            fil[m] = 0;
        fwrite(fil, largo, 1, f);
    }

    fclose(f);
}

int main() {

    uint8_t color[3][3][3] =
    {
        { {255,  0,  0}, {0  ,255,  0}, {0  , 0,255} }, // Rojo,     verde,   azul
        { {255,255,  0}, {0  ,255,255}, {255, 0,255} }, // Amarillo, celeste, rosado
        { {128,128,128}, {255,255,255}, {0  , 0,  0} }  // Gris,     blanco,  negro
    };


    int opcion, con;

        printf("\n 1. Escala de grises.");
        printf("\n 2. Convolucion.");
        printf("\n 3. Original");
        printf("\n 4. Cerrar programa");
        printf("\n ");
        scanf("%d", &opcion);

    switch (opcion) {

        case 1:
                printf("\n La escala de grises es:");
                escala_gris(color);
                crear_bmp("Grises.bmp", 3, 3, color);
                printf("Grises.bmp generado\n");
        break;

        case 2:

                //convolucion
                printf("\n 1. Kernel laplaciana.");
                printf("\n 2. Kernel sobel vertical.");
                printf("\n 3. Kernel sobel horizontal.");
                printf("\n 4. Cerrar programa.");
                printf("\n ");
                scanf("%d", &con);

                switch (con)
                    {

                    case 1:

                    printf("\n La convolucion lapaciana es:\n");

                    // Laplaciano
                    int kernel[3][3] =
                    {
                        {0,  1, 0},
                        {1, -4, 1},
                        {0,  1, 0}
                    };

                    uint8_t resul[3][3][3];
                    convolucion(color, kernel, resul);

                    crear_bmp("Convolucion.bmp", 3, 3, resul);
                    printf(" Laplaciana generado\n");

                    break;

                    case 2:

                    printf("\n La convolucion sobel vertical es:");
                    printf("\n");

                    // Sobel vertical
                    int kernel2[3][3] =
                    {
                        {-1, 0, 1},
                        {-2, 0, 2},
                        {-1, 0, 1}
                    };

                    uint8_t resul2[3][3][3];
                    convolucion(color, kernel2, resul2);

                    crear_bmp("Convolucion.bmp", 3, 3, resul2);
                    printf(" Soble vertical generado\n");

                    break;

                    case 3:

                    printf("\n La convolucion sobel horizontal es:\n");

                    // Sobel horizontal
                    int kernel3[3][3] =
                    {
                        {-1,  -2, -1},
                        { 0,   0,  0},
                        { 1,   2,  1}
                    };

                    uint8_t resul3[3][3][3];
                    convolucion(color, kernel3, resul3);

                    crear_bmp("Convolucion.bmp", 3, 3, resul3);
                    printf(" Sobel horizontal generado\n");

                    break;

                    case 4:

                            printf("\n Cerrar programa\n");

                    break;

                   }

        break;

        case 3:
                 printf("\n Original \n");
                 crear_bmp("Original.bmp", 3, 3, color);
                 printf("Original.bmp generado\n");
        break;

        case 4:
                 printf("\n Cerrar programa\n");
        break;
                    }

    return 0;
}
