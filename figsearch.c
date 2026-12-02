#include <stdio.h> 
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    int rows;         
    int columns; 
} Matrix;

void print_help() {
    printf("--help  --> print help message\n");
    printf("test    --> check validity of input data\n");
    printf("hline   --> find the longest horizontal line\n");
    printf("vline   --> find the longest vertical line\n");
    printf("square  --> find the largest square\n");
}



// ------------------------------------
// TODO: valgrind right
// TODO: rozhodně to rozšukat do méně funkcí (protože tohle celý je docela schizácký)
// TODO: a dát ty funkce za sebe od vrchu chronolicky
// TODO: check toho structu, jestli mi k něčemu bude
// TODO: duplicitní načítání hodnot z matice (v každé funkci na začátku = Read rows and columns)
// ------------------------------------

// matrix control
bool is_valid_bitmap(char *filename, Matrix *img) 
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) 
    {
        fprintf(stderr, "Invalid\n");
        return false;
    }
    
    // fscanf do not read only one whole line, but 2 input values (the parametres) + skips whitespaces
    if (fscanf(file, "%d %d", &img->rows, &img->columns) != 2) 
    {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return false;
    }

    if (img->rows <= 0 || img->columns <= 0) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return false;
    }

    char mat_inp_ele; 
    int counter = 0;

    // fgetc do not skip whispaces
    while ((mat_inp_ele = fgetc(file)) != EOF) 
    {
        if (mat_inp_ele == '0' || mat_inp_ele == '1') 
        {
            counter++;
        }
        else if (isspace(mat_inp_ele)) 
        {
            continue;
        } 
        else {
            fprintf(stderr, "Invalid\n");
            fclose(file);
            return false;
        }
    }

    // check on size of matrix  ==  rows * columns
    if (counter != img->rows * img->columns) 
    {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return false;
    }

    fclose(file);
    return true;
}

// finging longest horizontal line
int find_hline(char *filename, Matrix *img) 
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) 
    {
        fprintf(stderr, "Invalid\n");
        return 0;
    }

    // Read rows and columns 
    if (fscanf(file, "%d %d", &img->rows, &img->columns) != 2) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    // Check if there is some matrix
    if (img->rows <= 0 || img->columns <= 0) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    // start + end index
    int start[2] = {0};             
    int end[2] = {0};                
    int temporary_start[2] = {0};   
    // streak counters 
    int max_streak = 0;             
    int streak_count = 0;                     

    // matrix data init 
    int **matrix = malloc(img->rows * sizeof(int *));
    if (matrix == NULL) 
    {
        fprintf(stderr, "Allocation failed\n");
        fclose(file);
        return 0;
    }

    for (int i = 0; i < img->rows; i++) 
    {
        matrix[i] = malloc(img->columns * sizeof(int));
        if (matrix[i] == NULL) 
        {
            for (int j = 0; j < i; j++) 
            {
                free(matrix[j]);
            }
            free(matrix);
            fprintf(stderr, "Allocation failed\n");
            fclose(file);
            return 0;
        }
    }
    
    // read the matrix data
    for (int i = 0; i < img->rows; i++) 
    {
        // reset streak for each row
        streak_count = 0; 
        for (int j = 0; j < img->columns; j++) 
        {
            if (fscanf(file, "%d", &matrix[i][j]) != 1) 
            {
                fprintf(stderr, "Invalid\n");
                fclose(file);
                return 0;
            }

            // negative
            if(matrix[i][j] < 0)
            {
                fprintf(stderr, "Invalid\n");
                return 0;
            }
            else if(matrix[i][j] == 1)
            {
                // start new streak
                if (streak_count == 0) 
                { 
                    temporary_start[0] = i;
                    temporary_start[1] = j;
                }
                streak_count++;
            } 
            else {
                // got 0, update max_streak
                if (streak_count > max_streak) 
                {
                    max_streak = streak_count;
                    start[0] = temporary_start[0];
                    start[1] = temporary_start[1];
                    end[0] = i;
                    end[1] = j-1; 
                }
            }
        }

        // matrix end, current going streak check 
        if (streak_count > max_streak) 
        {
            max_streak = streak_count;
            start[0] = temporary_start[0];
            start[1] = temporary_start[1];
            end[0] = i;
            end[1] = img->columns - 1;
        }
    }

    if (max_streak == 0) 
    {
        printf("Not found\n");
    } 
    else {
        // print result 
        printf("%d %d %d %d\n", start[0], start[1], end[0], end[1]);
    }

    for (int i = 0; i < img->rows; i++) 
    {
        free(matrix[i]);
    }
    free(matrix);
    fclose(file);
    return 1;
}

// finding longest vertical line
int find_vline(char *filename, Matrix *img) 
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) 
    {
        fprintf(stderr, "Invalid\n");
        return 0;
    }

    if (fscanf(file, "%d %d", &img->rows, &img->columns) != 2) 
    {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    if (img->rows <= 0 || img->columns <= 0) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    // start + end index
    int start[2] = {0};             
    int end[2] = {0};                
    int temporary_start[2] = {0};   
    // streak counters
    int max_streak = 0;             
    int streak_count = 0;                     

    // matrix data init 
    int **matrix = malloc(img->columns * sizeof(int *));
    if (matrix == NULL) 
    {
        fprintf(stderr, "Allocation failed\n");
        fclose(file);
        return 0;
    }

    for (int i = 0; i < img->columns; i++) 
    {
        matrix[i] = malloc(img->rows * sizeof(int));
        if (matrix[i] == NULL) 
        {
            for (int j = 0; j < i; j++) 
            {
                free(matrix[j]);
            }
            free(matrix);
            fprintf(stderr, "Allocation failed\n");
            fclose(file);
            return 0;
        }
    }

    // read matrix data
    for (int i = 0; i < img->columns; i++) 
    {
        // reset streak for every new column
        streak_count = 0; 

        for (int j = 0; j < img->rows; j++) 
        {
            if (fscanf(file, "%d", &matrix[i][j]) != 1) 
            {
                fprintf(stderr, "Invalid\n");
                fclose(file);
                return 0;
            }

            if(matrix[i][j] < 0)
            {
                fprintf(stderr, "Invalid\n");
                return 0;
            }

            else if(matrix[i][j] == 1)
            {
                // start new streak
                if (streak_count == 0) 
                { 
                    temporary_start[0] = i;
                    temporary_start[1] = j;
                }
                streak_count++;
            } 
            else {
                // got 0, update max_streak
                if (streak_count > max_streak) 
                {
                    max_streak = streak_count;
                    start[0] = temporary_start[0];
                    start[1] = temporary_start[1];
                    end[0] = index - 1;
                    end[1] = idx;
                }
            }
        }

        // matrix end, current going streak check 
        if (streak_count > max_streak) 
        {
            max_streak = streak_count;
            start[0] = temporary_start[0];
            start[1] = temporary_start[1];
            end[0] = i;
            end[1] = img->columns - 1;
        }

            
            } else {
                // If the streak is greater than max_streak, update
                if (streak_count > max_streak) {
                    max_streak = streak_count;
                    start[0] = temporary_start[0];
                    start[1] = temporary_start[1];
                    end[0] = index - 1;
                    end[1] = idx;
                    index--;
                }

            // Same streak length -> closer to the left-top corner
            if (streak_count == max_streak) {
                if (( temporary_start[0] < start[0]) || 
                (temporary_start[0] == start[0] && temporary_start[1] < start[1])) {
                    start[0] = temporary_start[0];
                    start[1] = temporary_start[1];
                    end[0] = index - 1;
                    end[1] = idx;
                    index--;
                }
            }

            streak_count = 0; // Reset streak 
        }
    }

        // Check if the streak ended at the last row
        if (streak_count > max_streak) {
            max_streak = streak_count;
            start[0] = temporary_start[0];
            start[1] = temporary_start[1];
            end[0] = img->rows - 1;
            end[1] = idx;
        }
    }
           
    // No streak or printf
    if (max_streak == 0) {
        printf("Not found\n");
    } else {
        printf("%d %d %d %d\n", start[0], start[1], end[0], end[1]);
    }

    // Free dynamically allocated memory for the matrix
    for (int i = 0; i < img->rows; i++) {
        free(matrix[i]);
    }
    free(matrix);

    fclose(file);

    return 1;
}

// Searching for biggest square
int find_square(char *filename, Image *img) {    
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr, "Invalid\n");
        return 0;
    }

    // Read rows and columns 
    if (fscanf(file, "%d %d", &img->rows, &img->columns) != 2) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    // Check if there is some matrix
    if (img->rows <= 0 || img->columns <= 0) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    // Dynamically allocate memory for the matrix
    int **matrix = malloc(img->rows * sizeof(int *));
    for (int i = 0; i < img->rows; i++) {
        matrix[i] = malloc(img->columns * sizeof(int));
    }

    // Read the matrix data
    int binary_count = 0; // Check the number in matrix, if '1' and '0' only
    for (int idx = 0; idx < img->rows; idx++) {
        for (int index = 0; index < img->columns; index++) {
            if (fscanf(file, "%d", &matrix[idx][index]) != 1) {
                fprintf(stderr, "Invalid\n");
                fclose(file);
                return 0;
            }
            binary_count++;
            if(matrix[idx][index] < 0 ){
                fprintf(stderr, "Invalid\n");
                return 0;
            }
        }
    }

    // Check if the number of pixels  ==  matches rows * columns
    if (binary_count != img->rows * img->columns) {
        fprintf(stderr, "Invalid\n");
        fclose(file);
        return 0;
    }

    int max_size = 0;         // Size of the largest square
    int square_start[2] = {0}; // Top-left corner
    int square_end[2] = {0};   // Bottom-right corner

    // Largest possible side (given matrix possibilities)
    int size = img->rows; 
    if (img->columns < size) {
        size = img->columns; 
    }

    // Searching from largest possible to 1x1
    for (; size >= 1; size--) {
        for (int idx = 0; idx <= img->rows - size; idx++) {
            for (int index = 0; index <= img->columns - size; index++) {
                int valid = 1; // Expect valid square


            // Check the horizontal lines (top and bottom) of the square
            for (int x = index; x < index + size; x++) {
                // If any value in rows is not 1, mark this as invalid
                if (matrix[idx][x] != 1 || matrix[idx + size - 1][x] != 1) {
                    valid = 0; 
                    break; 
                }
            }

            // Check the vertical lines (left and right) of the square
            for (int y = idx; y < idx + size; y++) {
                // If any value in column is not 1, mark this as invalid
                if (matrix[y][index] != 1 || matrix[y][index + size - 1] != 1) {
                    valid = 0; 
                    break; 
                }
            }
            
            // If it's a valid 
            if (valid) {
                max_size = size;
                square_start[0] = idx;
                square_start[1] = index;
                square_end[0] = idx + size - 1;
                square_end[1] = index + size - 1;
                printf("%d %d %d %d\n", square_start[0], square_start[1], square_end[0], square_end[1]); 
                exit(0);
                }
            }
        }
    }

    if(max_size == 0){
        printf("Not found\n");
        fclose(file);
        return 0;    
    } 
    // Free dynamically allocated memory
    for (int i = 0; i < img->rows; i++) {
        free(matrix[i]);
    }
    free(matrix);

    fclose(file);
    return 1;
}

int main(int argc, char *argv[]) 
{
    Matrix img = {0}; 

    if (argc < 2 || argc > 3) 
    {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

    // argument disicion
    switch (argv[1][0]) 
    { 
        // HELP
        case '-': 
            if (strcmp(argv[1], "--help") == 0)
            {
                print_help(); 
                return 0;
            } 
            else {
                fprintf(stderr, "Invalid\n");
                return 1;
            }
            break;

        // TEST
        case 't': 
            if (strcmp(argv[1], "test") == 0) 
            {
                if (argc < 3) 
                {
                    fprintf(stderr, "Invalid\n");
                    return 1;
                }
                bool ret_val = is_valid_bitmap(argv[2], &img);
                if (ret_val == true) 
                {
                    printf("Valid\n");
                    return 0; 
                } 
            }
            break;

        // HLINE
        case 'h': 
            if (strcmp(argv[1], "hline") == 0) 
            {
                if (argc < 3) 
                {
                    fprintf(stderr, "Invalid\n");
                    return 1;
                }
                /*return 1; → true
                  return 0; → false*/
                if(find_hline(argv[2], &img) != 1)
                {
                    return 1;
                }
            }
            break;

        // VLINE
        case 'v': 
            if (strcmp(argv[1], "vline") == 0) 
            {
                if (argc < 3) 
                {
                    fprintf(stderr, "Invalid\n");
                    return 1;
                }
                // TODO: the same exact thing
                return (find_vline(argv[2], img));
            }
            break;

        // SQUARE
        case 's':  
            if (strcmp(argv[1], "square") == 0) 
            {
                if (argc < 3) 
                {
                    fprintf(stderr, "Invalid\n");
                    return 1;
                }
                // TODO: the same exact return type thing
                return (find_square(argv[2], img));
            }
            break;

        default:
            fprintf(stderr, "Invalid\n");
            return 1;
    }
    return 0;
}