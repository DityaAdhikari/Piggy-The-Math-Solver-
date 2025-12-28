#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

class Base {
private:
    const int width = 30;
    const int height = 15;

    int pigX = width / 2;
    int pigY = height - 1;
    bool jumping = false;
    int jumpHeight = 5;
    int jumpCounter = 0;
    
    bool underground = false;
int undergroundDepth = 4;


public:
    void gotoxy(int x, int y) {
        COORD coord = {(SHORT)x, (SHORT)y};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }

    void draw() {
        system("cls"); // Clear screen
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (x == pigX && y == pigY) cout << "oo"; // Pig
                else if (y == height - 1) cout << "-";    // Ground
                else cout << " ";
            }
            cout << endl;
        }
    }
    /*
    void update() {

    // Jumping logic
    if (jumping) {
        if (jumpCounter < jumpHeight) {
            pigY--;
            jumpCounter++;
        } else {
            jumping = false;
        }
    }

    // Underground mode logic
    else if (underground) {
        // stay underground
        // (you can add timer later)
    }

    // Normal gravity
    else if (pigY < height - 1) {
        pigY++;
    }
}*/

   
    void update() {
    if (jumping) {
        if (jumpCounter < jumpHeight) {
            pigY--; // Move up
            jumpCounter++;
        } else {
            jumping = false;
        }
    } 
    else if (pigY < height - 1) {
        pigY++; // Gravity
    }
}



   /* void movePig()
	{

        if (_kbhit()) 
		{
            int ch = _getch();
            if (ch == 224) 
			{ 
                ch = _getch();
                if (ch == 72 && pigY == height - 1)
				{
                    jumping = true;
                    jumpCounter = 0;
                } 
                else if (ch == 80) 
				{
					pigY+=5
				 } 
				else if (ch == 75 && pigX > 0) 
				{ 
                    pigX--;
                } 
				else if (ch == 77 && pigX < width - 2)
				{ 
                    pigX++;
                }
            }
        }
    }*/
    void movePig() {
    if (_kbhit()) {
        int ch = _getch();
        if (ch == 224) {
            ch = _getch();

            // UP arrow ? jump (only if on ground & not underground)
            if (ch == 72 && pigY == height - 1 ) 
			{
                jumping = true;
                jumpCounter = 0;
            }

            // DOWN arrow ? enter underground mode
            else if (ch == 80 && pigY == height - 1) 
			{
                underground = true;
                pigY -//= undergroundDepth; 
            }

            else if (ch == 75 && pigX > 0)
            {
            	pigX--;
			}
			 
            else if (ch == 77 && pigX < width - 2) 
			{
			pigX++;	
			}
        }
    }
}


};

int main() {
    Base b;
    int choice;

    cout << "Enter your Choice:\n";
    cout << "1. Start\n2. Difficulty\n3. Exit\n";
    cin >> choice;

    switch (choice) {
        case 1: {
            // Start game loop
            while (true) {
                b.draw();
                b.update();
                b.movePig();
                Sleep(100);
            }
            break;
        }
        case 2:
            cout << "1. Easy\n2. Medium\n3. Hard\n";
            break;
        case 3:
            cout << "Exit\n";
            break;
        default:
            cout << "Kindly, enter a valid input.\n";
    }

    return 0;
}

