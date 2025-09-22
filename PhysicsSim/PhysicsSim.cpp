#include <iostream>
#include <Windows.h>

using namespace std;

HANDLE Con = GetStdHandle(STD_OUTPUT_HANDLE);

void ClearConsole()
{
    COORD TopLeft = { 0, 0 };
    SetConsoleCursorPosition(Con, TopLeft);
}

int main()
{
    float positionX = 25;
    float positionY = 50;

    int width = 56;
    int height = 28;

    float velocityX = 10.0f;
    float velocityY = 0.0f;

    float gravity = -9.8f;
    float restitution = -1.01f; //Lower Number = Higher Bounce | 1 = No Energy Loss

    float DeltaTime = 0.1667f;

    // Main Loop

    while (true)
    {
        // Y axis math
        velocityY += gravity * DeltaTime;
        positionX += velocityX * DeltaTime;
        positionY += velocityY * DeltaTime;
        
        //Top-Bottom grid collisions
        if (positionY <= 0.0f)
        {
            positionY = 0.0f;
            velocityY *= restitution;
        }

        else if (positionY >= height * 2)
        {
            positionY = height * 2;
            velocityY *= restitution;
        }

        //Left-Right grid collisions
        if (positionX <= 0.0f)
        {
            positionX = 0.0f;
            velocityX *= restitution;
        }

        else if (positionX >= width * 2)
        {
            positionX = width * 2;
            velocityX *= restitution;
        }

        ClearConsole();

        string buffer;
        buffer.reserve((width + 1) * (height + 1));

        for (int y = height; y >= 0; --y)
        {
            for (int x = 0; x <= width; ++x)
            {
                if (x == int(positionX / 2) && y == int(positionY / 2))
                {
                    SetConsoleTextAttribute(Con, 15);
                    buffer += "O";
                }
                else
                {
                    SetConsoleTextAttribute(Con, 12);
                    buffer += ".";
                }
            }
            buffer += "\n";
        }

        ClearConsole();

        SetConsoleTextAttribute(Con, 12);
        DWORD written;
        WriteConsoleA(Con, buffer.c_str(), buffer.size(), &written, nullptr);

        COORD ballPos = { short(positionX / 2), short(height - int(positionY / 2)) };
        SetConsoleCursorPosition(Con, ballPos);
        SetConsoleTextAttribute(Con, 15);
        DWORD dummy;
        WriteConsoleA(Con, "O", 1, &dummy, nullptr);
    }
}
