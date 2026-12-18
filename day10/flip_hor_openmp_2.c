/*
 * flip_horiz : 横方向の反転
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define Nx 1024
#define Ny 1024

int main()
{
    int i, j, ID;
    double start, end; /*  時間計測用  */

    float *h_IMG_input;  /*  入力データ用  */
    float *h_IMG_output; /*  出力データ用  */
    float *h_IMG_save;   /*  データ保持用  */

    h_IMG_input = (float *)malloc(sizeof(float) * Nx * Ny);  /*  入力データ用  */
    h_IMG_output = (float *)malloc(sizeof(float) * Nx * Ny); /*  出力データ用  */
    h_IMG_save = (float *)malloc(sizeof(float) * Nx * Ny);   /* データ保持用 */

    memset(h_IMG_input, 0, sizeof(float) * Nx * Ny);  /*  入力データ用  */
    memset(h_IMG_output, 0, sizeof(float) * Nx * Ny); /*  出力データ用  */
    memset(h_IMG_save, 0, sizeof(float) * Nx * Ny);   /* データ保持用 */

    // ファイルよりデータ入力
    FILE *fp; /*  入出ファイル用  */

    fp = fopen("./man1024.img", "r"); /*  読込みモードでファイルをオープンする  */
    if (fp == NULL)
    {
        printf("ファイルを開くことが出来ませんでした．\n");
        return 0;
    }

    for (j = 0; j < Ny; j++)
    {
        for (i = 0; i < Nx; i++)
        {
            ID = i + j * Nx;
            fscanf(fp, "%f", &(h_IMG_input[ID])); /*  1行読む　→ h_IMG_input[ID])に入れる */
        }
    }

    fclose(fp); /*  ファイルをクローズする  */

    // 時間計測開始
    start = omp_get_wtime(); /*  計測スタート  */

// ここから画像処理計算コードを書く

// invert0(h_IMG_input, h_IMG_output);
#pragma omp parallel
    {
#pragma omp for private(i)
        for (j = 0; j < Ny; j++)
        {
            for (i = 0; i < Nx; i++)
            {
                ID = i + j * Nx;
                h_IMG_save[ID] = h_IMG_input[i + ((Ny - 1) - j) * Nx];
                h_IMG_output[ID] = h_IMG_save[ID];
            }
        }
    }

    // 時間計測終了
    end = omp_get_wtime();
    printf("\nCalculation End\n");
    printf("\n Processing Time : %.3f [msec]\n", 1e3 * (end - start));

    // 出力用データをファイルに書き込む
    fp = fopen("output1024flipHor_cpu_mp.img", "w"); /*  書込みモードでファイルをオープンする  */

    if (fp == NULL)
    {
        printf("ファイルを作れませんでした");
        return 0; /*  ここでプログラム終了  */
    }

    for (j = 0; j < Ny; j++)
    {
        for (i = 0; i < Nx; i++)
        {
            ID = i + j * Nx;
            fprintf(fp, "%d\n", (unsigned char)h_IMG_output[ID]); /*  1行書込み　→ h_IMG_output[ID])に入れる */
        }
    }

    fclose(fp);

    // メモリ解放
    free(h_IMG_input);
    free(h_IMG_output);

    return 0;
}
