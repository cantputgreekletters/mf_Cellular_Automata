#include <raylib.h>

#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 600

#define GRID_LENGTH 100

#define MAX_GRID_SIZE 20
#define MIN_GRID_SIZE 1

typedef enum {
    C_DEAD,
    C_WHITE, //normal
    C_PINK, //friendly
    C_RED, //aggressive
    C_TYPES_LENGTH //USE ONLY FOR LENGTH STUFF
} CELL_TYPE;

typedef struct {
    unsigned int White;
    unsigned int Pink;
    unsigned int Red;
}Neighbors;

int GRID_SIZE = 10;

CELL_TYPE GRID_DATA[GRID_LENGTH][GRID_LENGTH];
CELL_TYPE GRID_DATA_PREVIOUS[GRID_LENGTH][GRID_LENGTH];

Neighbors GetNeighbord(int x, int y)
{
    Neighbors counter = {0,0,0};
    for (int i = y - 1; i < y + 2; i++)
    {
        if(i < 0 || i >= GRID_LENGTH) continue;
        for (int j = x - 1; j < x + 2; j++)
        {
            if(j < 0 || j >= GRID_LENGTH) continue;
            if(i == y && j == x) continue;
            switch (GRID_DATA_PREVIOUS[i][j])
            {
                case C_WHITE:
                counter.White ++;
                break;
                case C_RED:
                counter.Red ++;
                break;
                case C_PINK:
                counter.Pink ++;
                break;
                default:
                break;

            }
        }
    }
    return  counter;
}

CELL_TYPE GetMaxNeighbor(Neighbors counter)
{
    if(counter.Red > counter.Pink && counter.Red > counter.White) return C_RED;
    else if(counter.Pink > counter.Red && counter.Pink > counter.White) return C_PINK;
    return counter.White > 0 ? C_WHITE : C_DEAD;
}

int sum_neighbord(Neighbors counter)
{
    return counter.Red + counter.Pink + counter.White;
}

void enforce_rule(Neighbors counter, unsigned int i, unsigned int j)
{
    switch (GRID_DATA_PREVIOUS[i][j])
    {
        case C_WHITE:
        if(counter.Red > 1 && counter.Pink < counter.Red)
        {
            GRID_DATA[i][j] = C_DEAD;
        } else if(counter.White >= 3)
        {
            GRID_DATA[i][j] = C_DEAD;
        } else if(counter.Pink == 1)
        {
            GRID_DATA[i][j] = C_PINK;
        }
        break;
        case C_RED:
        if(counter.Red >= 3 || counter.Red < counter.Pink)
        {
            GRID_DATA[i][j] = C_DEAD;
        }
        break;
        case C_PINK:
        if(counter.Red > counter.Pink || counter.Pink >= 3)
        {
            GRID_DATA[i][j] = C_DEAD;
        }
        break;

        default:
        case C_DEAD:
        if(sum_neighbord(counter) <= 4)
        {
            GRID_DATA[i][j] = GetMaxNeighbor(counter);
        }
        break;
    }
}

void Update()
{
    Neighbors counter = {0,0,0};
    for (unsigned int i = 0u; i < GRID_LENGTH; i ++)
    {
        for (unsigned int j = 0u; j < GRID_LENGTH; j ++)
        {
            counter = GetNeighbord(j, i);
            enforce_rule(counter, i, j);
        }
    }

    for (unsigned int i = 0u; i < GRID_LENGTH; i ++)
    {
        for (unsigned int j = 0u; j < GRID_LENGTH; j ++)
        {
            GRID_DATA_PREVIOUS[i][j] = GRID_DATA[i][j];
        }
    }
}

void Draw()
{
    Color selected_color;
    for (unsigned int i = 0u; i < GRID_LENGTH; i ++)
    {
        for (unsigned int j = 0u; j < GRID_LENGTH; j ++)
        {
            switch (GRID_DATA[i][j])
            {
                case C_WHITE:
                selected_color = WHITE;
                break;
                case C_RED:
                selected_color = RED;
                break;
                case C_PINK:
                selected_color = PINK;
                break;
                default:
                case C_DEAD:
                continue;
                break;
            }
            DrawRectangle(
                (int)j * GRID_SIZE,
                (int)i * GRID_SIZE,
                GRID_SIZE, GRID_SIZE,
                selected_color
            );
        }
    }
}

void InitGrid(const unsigned int summon_amount)
{
    int x,y, counter;
    for (int c_type = C_WHITE; c_type < C_TYPES_LENGTH; c_type ++)
    {
        counter = 0;
        while (counter < summon_amount)
        {
            do {
                y = GetRandomValue(0, GRID_LENGTH - 1);
                x = GetRandomValue(0, GRID_LENGTH - 1);
            } while (GRID_DATA[y][x] != C_DEAD);
            GRID_DATA[y][x] = c_type;
            GRID_DATA_PREVIOUS[y][x] = c_type;
            counter++;
        }
    }
}

int main(int argc, char * argv[])
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Simulation");
    InitGrid(30);
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        Update();
        BeginDrawing();
        ClearBackground(BLACK);
        Draw();
        EndDrawing();
    }
    CloseWindow();

    return 0;
}
