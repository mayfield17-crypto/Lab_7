/*******************
Cayden Mayfield
Computer Science Fall 2025
Due Date 12/16/2025
Lab 7:BATTLESHIP GAME
Description: This program implements a simplified version of the classic Battleship game.
********************/


#include <iostream>
#include <iomanip>
#include <cstdlib> // Required for srand, rand
#include <ctime>   // Required for time

using namespace std;

// --- Global Constants ---
const int GRID_SIZE = 10;
const int NUM_SHIPS = 5;

// ---  Enums ---

// Represents the state of a single cell on the board
enum CellStatus {
    WATER = '~',
    SHIP = '#',
    HIT = 'H',
    MISS = 'M'
};

// Represents the direction a ship is placed
enum Direction {
    HORIZONTAL,
    VERTICAL
};

// --- Structs ---

// Structure to hold ship types and their sizes
struct ShipInfo {
    char name[20]; // Use char array instead of string
    int size;
};

// Structure to hold all game data for one player
struct PlayerBoards {
    char Ship_location[GRID_SIZE][GRID_SIZE]; // Stores player's own ships/hits/misses
    char Shot_location[GRID_SIZE][GRID_SIZE]; // Stores player's shots on opponent's grid
    int shipscells_remaining;
	int numberofwins;   
};

// --- Function Prototypes ---
void initializeBoard(char grid[GRID_SIZE][GRID_SIZE]);
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]);
void setupComputerShips(PlayerBoards& computer_data, ShipInfo ships[]);
bool placeShip(char grid[GRID_SIZE][GRID_SIZE], int size, int startX, int startY, Direction dir);
bool isValidPlacement(char grid[GRID_SIZE][GRID_SIZE], int size, int startX, int startY, Direction dir);
void setupUserShips(PlayerBoards& user_data, ShipInfo ships[]);
void userTurn(PlayerBoards& user_data, PlayerBoards& computer_data);
void computerTurn(PlayerBoards& user_data, PlayerBoards& computer_data);
bool checklossCondition(const PlayerBoards& player_data);


// --- Main Function ---

int main() {
    // Seed the random number generator
    srand(static_cast<unsigned int>(time(0)));

 

    // Define the ships required for the lab
    ShipInfo ships[NUM_SHIPS] = {
        {"Carrier", 5},
        {"Battleship", 4},
        {"Cruiser", 3},
        {"Submarine", 3},
        {"Destroyer", 2}
    };

    PlayerBoards user;
    PlayerBoards computer;
    bool play_again = true;
    char play_choice;
    computer.numberofwins = 0;

    user.numberofwins = 0;
	int totalshipcells = 0; 

    for (int shipindex = 0; shipindex < NUM_SHIPS; ++shipindex) 
    {
		totalshipcells += ships[shipindex].size;    

    } 

    // Main game loop
    while (play_again) {
        // Initialize game state
        user.shipscells_remaining = totalshipcells;
        computer.shipscells_remaining = totalshipcells;
        initializeBoard(user.Ship_location);
        initializeBoard(user.Shot_location);
        initializeBoard(computer.Ship_location);
        initializeBoard(computer.Shot_location);


        cout << "--- Welcome to Battleship! ---" << endl;

        // Setup Phase
		 
        setupComputerShips(computer, ships);
        setupUserShips(user, ships);

        bool game_over = false;
        while (!game_over) {
            cout << "--- YOUR TURN ---" << endl;
            userTurn(user, computer);

            if (checklossCondition(computer)) {
                game_over = true;
                cout << "CONGRATULATIONS! You destroyed the enemy fleet!" << endl;
				 user.numberofwins++;
              
                break;
            }

            // Computer's Turn
            computerTurn(user, computer);

            if (checklossCondition(user)) {
                game_over = true;
                cout << "GAME OVER. The computer destroyed your fleet!" << endl;
                computer.numberofwins++;
                break;
            }
            
        }
        // Score board
		cout << "total wins - You: " << user.numberofwins << " | Computer: " << computer.numberofwins << endl;  
        // Ask to play again
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> play_choice;
        if (play_choice != 'Y' && play_choice != 'y') {
            play_again = false;
        }
    }

    return 0;
}

// --- Function Definitions ---

/**
 * PRE: A 10x10 character grid array exists.
 * POST: All elements of the grid are initialized to the WATER character (~).
 */
void initializeBoard(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int y = 0; y < GRID_SIZE; ++y) {
        for (int x = 0; x < GRID_SIZE; ++x) {
            grid[y][x] = static_cast<char>(WATER);
        }
    }
}

/**
 * PRE: A 10x10 character grid array exists containing valid CellStatus characters.
 * POST: The grid is printed to the console with coordinates displayed on the border.
 */
void displayGrid(char grid[GRID_SIZE][GRID_SIZE]) {
    // Print X-axis labels (1-10) 
    cout << "  ";
    for (int x = 0; x < GRID_SIZE; ++x) {
     
        cout << (x + 1)  << " ";
    }
    cout << endl;

    // Print Y-axis labels and grid content
    for (int y = 0; y < GRID_SIZE; ++y) {
        cout << (y + 1);
        if (y + 1 < 10) { cout << " "; } // Align single digit rows
        for (int x = 0; x < GRID_SIZE; ++x) {
            cout << grid[y][x] << " ";
        }
        cout << endl;
    }
}

/**
 * PRE: computer_data struct and valid ShipInfo array exist.
 * POST: 5 ships are randomly placed on the computer's primary grid without overlap or going off board.
 */
void setupComputerShips(PlayerBoards& computer_data, ShipInfo ships[]) {
    cout << "Setting up computer ships..." << endl;
    for (int i = 0; i < NUM_SHIPS; ++i) {
        bool placed = false;
        while (!placed) {

            // Get random start coordinates (0-9)
            int startX = rand() % GRID_SIZE;
            int startY = rand() % GRID_SIZE;

            // Get random direction (0=HORIZONTAL, 1=VERTICAL)
            Direction dir = static_cast<Direction>(rand() % 2);


            // Attempt to place the ship
            if (placeShip(computer_data.Ship_location, ships[i].size, startX, startY, dir)) {
                placed = true;
            }
        }
    }
    cout << "Computer setup complete." << endl;
}

/**
 * PRE: user_data struct and valid ShipInfo array exist.
 * POST: User input is gathered to place 5 ships on their primary grid with validation.
 */
void setupUserShips(PlayerBoards& user_data, ShipInfo ships[]) {
    cout << "\n--- User Ship Placement Phase ---" << endl;

	// Loop through each ship for placement 
    for (int i = 0; i < NUM_SHIPS; ++i) {
        bool placed = false;
        while (!placed) {
            
            cout << "Place your " << ships[i].name << " (Size: " << ships[i].size << ")" << endl;
            displayGrid(user_data.Ship_location);

			// Get user input for starting coordinates and direction    
            int x, y, dir_choice;
            cout << "Enter starting X coordinate (1-10): ";
            cin >> x;
            cout << "Enter starting Y coordinate (1-10): ";
            cin >> y;
            cout << "Enter direction (0 for Horizontal, 1 for Vertical): ";
            cin >> dir_choice;

            //convert to 1-10
            x--;
			y--;    

			// Convert direction input to enum  
            Direction dir =  static_cast<Direction>(dir_choice);

            if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && (dir == HORIZONTAL || dir == VERTICAL)) {
                if (!placeShip(user_data.Ship_location, ships[i].size, x, y, dir)) {
                    cout << "Invalid placement: Ships overlap or go off board. Try again." << endl;
                    // Pause so the user can read the error message

                    cout << "Press enter to continue...";
                    cin.ignore();
                    cin.get();
                }
                else {
                    placed = true;
                }
            }
            else {
                cout << "Invalid input. Coordinates must be 1-10, direction 0 or 1. Try again." << endl;
                // Pause so the user can read the error message

                cout << "Press enter to continue...";
                cin.ignore();
                cin.get();
            }
            
        }
    }
	// Final display of user's ship grid 
    //   
    cout << "User setup complete. Final board:" << endl;
    displayGrid(user_data.Ship_location);
    cout << "Press enter to start the game...";
    cin.ignore();
    cin.get();
}

/**
 * PRE: Valid grid pointer, size, coordinates, and direction provided.
 * POST: Returns true if the proposed ship placement is within bounds and doesn't overlap existing ships.
 */
bool isValidPlacement(char grid[GRID_SIZE][GRID_SIZE], int size, int startX, int startY, Direction dir) {
    for (int i = 0; i < size; ++i) {
        int checkX = startX;
        int checkY = startY;

        if (dir == HORIZONTAL) {
            checkX += i;
        }
        else {
            checkY += i;
        }

        // Check if coordinates are within bounds

        if (checkX >= GRID_SIZE || checkY >= GRID_SIZE || checkX < 0 || checkY < 0) {
            return false;
        }

        // Check for overlap with existing ships

        if (grid[checkY][checkX] == static_cast<char>(SHIP)) {
            return false;
        }
    }
    return true;
}

/**
 * PRE: Valid grid pointer, size, coordinates, and direction provided.
 * POST: If valid, places the ship (#) on the grid and returns true. Otherwise, returns false.
 */
bool placeShip(char grid[GRID_SIZE][GRID_SIZE], int size, int startX, int startY, Direction dir) {
    if (!isValidPlacement(grid, size, startX, startY, dir)) {
        return false;
    }

    // If valid, place the ship segments
    for (int i = 0; i < size; ++i) {
        int placeX = startX;
        int placeY = startY;

        if (dir == HORIZONTAL) {
            placeX += i;
        }
        else {
            placeY += i;
        }
        // Access array using pointer arithmetic or standard index
        grid[placeY][placeX] = static_cast<char>(SHIP);
    }
    return true;
}

/**
 * PRE: Both user and computer PlayerBoards structs exist.
 * POST: Manages the user's turn (fire, view grids, surrender), updates grids, and handles valid input/shot tracking.
 */
void userTurn(PlayerBoards& user_data, PlayerBoards& computer_data) {
    int choice;
    bool turn_end = false;
	// User's turn loop
    while (!turn_end) {
        cout << "\nYour tracking grid (Enemy waters):" << endl;
        displayGrid(user_data.Shot_location);
        typedef enum userSelection
        {
            FIRE_SHOT = 1, VIEW_SHIP_GRID, SURRENDER
        } userSelection;
		// Display menu options 
        cout << "\nMenu Options:" << endl;
        cout << "1. Fire a shot" << endl;
        cout << "2. View your ship grid" << endl;
        cout << "3. Surrender" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        int x, y;
        bool valid_shot = false;

        switch (choice)
        {
        case FIRE_SHOT: 
            while (!valid_shot) {
                cout << "Enter target X coordinate (1-10): "; 
                cin >> x; 
                cout << "Enter target Y coordinate (1-10): ";
                cin >> y; 

				// Convert to 0-9 for array indexing
				x--;
				y--;

                if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) {
                    // Check if already fired at this location
                    if (user_data.Shot_location[y][x] == static_cast<char>(HIT) || 
                        user_data.Shot_location[y][x] == static_cast<char>(MISS)) {
                        cout << "You already fired here. Try different coordinates." << endl;
                    }
                    else {
                        // Process the shot
                        char& targetCell = computer_data.Ship_location[y][x];
                        char& trackingCell = user_data.Shot_location[y][x];

                        if (targetCell == static_cast<char>(SHIP)) {
                            cout << "\n>>> HIT! <<<" << endl;
                            targetCell = static_cast<char>(HIT);
                            trackingCell = static_cast<char>(HIT);
                            cout << "Ship Cells remaining:";
							computer_data.shipscells_remaining-=1;
                            cout << computer_data.shipscells_remaining << endl;
                            // Note: don't track sinks here, just hits/misses 
                        }
                        else {
                            cout << "\n>>> MISS <<<" << endl;
							targetCell = static_cast<char>(MISS);// Update computer's grid  
                            trackingCell = static_cast<char>(MISS);
                        }
                        valid_shot = true;
                        turn_end = true;
                        // Pause for user to see result
                        cout << "Press enter to continue...";
                        cin.ignore();
                        cin.get();
                    }
                }
                else {
                    cout << "Invalid coordinates. Must be 1-10." << endl;
                }
            }
            break;
        case VIEW_SHIP_GRID:

			// Display user's own ship grid 
            cout << "\nYour Fleet Status:" << endl;
            displayGrid(user_data.Ship_location);
            cout << "Press enter to return to menu...";
            cin.ignore();
            cin.get();
            break;
			// Surrender option 
        case SURRENDER:

            cout << "You have surrendered. The game ends." << endl;
            // Force the win condition for the opponent
            user_data.shipscells_remaining = 0;
            turn_end = true;
            break;
        default:
            cout << "Invalid choice. Please choose 1, 2, or 3." << endl;
            break;
        }



    }
}

/**
 * PRE: Both user and computer PlayerBoards structs exist.
 * POST: Computer randomly selects a unique valid target, updates user's primary grid and computer's tracking grid.
 */
void computerTurn(PlayerBoards& user_data, PlayerBoards& computer_data) {
    bool valid_shot = false;
    int x, y;

    while (!valid_shot) {
        x = rand() % GRID_SIZE;
        y = rand() % GRID_SIZE;

        // Check the *computer's tracking grid* to ensure it hasn't fired here before
        // (The computer tracks what it shot on its own tracking grid)
        if (!(computer_data.Shot_location[y][x] == static_cast<char>(HIT) ||
            computer_data.Shot_location[y][x] == static_cast<char>(MISS))) {
            valid_shot = true;
        }
    }

    // Process the shot on the user's actual grid
    char& targetCell = user_data.Ship_location[y][x];
    char& trackingCell = computer_data.Shot_location[y][x]; // Computer logs its shot here

    cout << "\n--- COMPUTER'S TURN ---" << endl;
    cout << "Computer fires at coordinates (" << x << ", " << y << ")..." << endl;

    if (targetCell == static_cast<char>(SHIP)) {
        cout << "Result: HIT!" << endl;
        targetCell = static_cast<char>(HIT);
        trackingCell = static_cast<char>(HIT);
        user_data.shipscells_remaining-=1;
        // We might want to decrement the user's ship count if we implemented hit tracking fully
    }
    else {
        cout << "Result: MISS" << endl;
        targetCell = static_cast<char>(MISS);
        trackingCell = static_cast<char>(MISS);
    }

    // Display the updated user grid after the computer's shot
    cout << "\nYour updated fleet grid:" << endl;
    displayGrid(user_data.Ship_location);

    cout << "Press enter to continue to your turn...";
    cin.ignore();
    cin.get();
}

/**
 * PRE: A valid PlayerBoards struct is passed by const reference.
 * POST: Returns true if the player has 0 ships remaining (which in this simple lab is triggered by surrender).
 * Note: A more robust check would scan the *primary grid* for remaining SHIP characters. The current structure works within the constraints of the lab's simple win condition checks via surrender.
 */
bool checklossCondition(const PlayerBoards& player_data) {
    if (player_data.shipscells_remaining <= 0) {
        return true;
    }
    return false;
}
