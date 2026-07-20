#include <iostream>
#include <string>
#include <limits>    
#include <chrono>    
#include <fstream>   

using namespace std;
using namespace std::chrono;

void printLine() {
    cout << "------------------------------------------------------------" << endl;
}

int main() {
    char replay = 'y';

    while (replay == 'y' || replay == 'Y') {

        bool hasKey = false;
        bool hasNote = false;
        bool hasLamp = false;
        bool doorUnlocked = false;
        bool secretFound = false;
        bool lookedWindow = false;
        bool lookedFloor = false;
        bool lookedCeiling = false;

        int choice = 0;
        int subChoice = 0;
        int attempts = 0;
        const int maxAttempts = 1000;
        string playerName;

        
        printLine();
        cout << "Scene: You wake in a low lit room, the door is locked." << endl;
        cout << "You may enter your name or press Enter to continue anonymous." << endl;
        cout << "Enter name: ";

        getline(cin, playerName);

        if (playerName.empty()){
		 playerName = "Player";
         }
        cout << endl << "Hello, " << playerName << "." << endl;
        cout << "Objective: Explore the room and find a way out." << endl;
        printLine();

        cout << "Instructions: use the menu (enter numbers). Some choices reveal items." << endl;
        printLine();

        
        const int TOTAL_TIME = 300; // 5 minutes
        auto startTime = steady_clock::now(); 
    

        //attemps
        while (true) {
            
            auto now = steady_clock::now();
            auto round_time = duration_cast<seconds>(now - startTime).count();
            auto remaining = TOTAL_TIME - round_time;

            if (remaining <= 0) {
                cout << "\nTime's up! The room locks permanently.\n";
                break;
            }

            cout << "\n\t\t\t\t\t\t\t\t\t\t\tTime Remaining: "
                 << remaining / 60 << " min "
                 << remaining % 60 << " sec" << endl;


            attempts++;
            if (attempts > maxAttempts) {
                cout << "Too many interactions. Ending this attempt for safety." << endl;
                break;
            }

            
            cout << endl;
            cout << "Inventory: Key(" << (hasKey ? "Yes" : "No") << ")  "
                 << "Note(" << (hasNote ? "Yes" : "No") << ")  "
                 << "Lamp(" << (hasLamp ? "On" : "Off") << ")" << endl;

            // Menu
            cout << "\nWhat would you like to do next?" << endl;
            cout << "1) Inspect the Door" << endl;
            cout << "2) Check the Bed" << endl;
            cout << "3) Open the Drawer" << endl;
            cout << "4) Inspect the Painting" << endl;
            cout << "5) Look at the Window" << endl;
            cout << "6) Examine the Lamp" << endl;
            cout << "7) Inspect the Floor" << endl;
            cout << "8) Look at the Ceiling" << endl;
            cout << "9) Try the Door" << endl;
            cout << "10) Read collected notes/clues" << endl;
            cout << "11) End this attempt" << endl;
            cout << "Enter choice (1-11): ";

            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number between 1 and 11." << endl;
                continue;
            }

            switch (choice) {
                case 1:
                    printLine();
                    cout << "You stand before the door. It has a small keyhole and a brass handle." << endl;
                    if (doorUnlocked) {
                        cout << "The door is unlocked. You can open it to leave." << endl;
                    } else {
                        if (hasKey) {
                            cout << "You have a key that might fit the lock." << endl;
                            cout << "Try unlocking now? (1-Yes 2-No): ";
                            cin >> subChoice;
                            if (!cin.fail() && subChoice == 1) {
                                doorUnlocked = true;
                                cout << "You turn the key and hear a satisfying click. The door is unlocked." << endl;
                            } else {
                                cout << "You keep the key for now." << endl;
                            }
                        } else {
                            cout << "The door is locked. You need to find a key." << endl;
                        }
                    }
                    printLine();
                    break;

                case 2:
                    printLine();
                    cout << "You check the bed. Do you inspect under the mattress? (1-Yes 2-No): ";
                    cin >> subChoice;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Input error - skipping bed search." << endl;
                    } else if (subChoice == 1) {
                        if (!hasNote) {
                            cout << "You find a folded note under the mattress: 'When light fails, the key hides low.'" << endl;
                            hasNote = true;
                        } else {
                            cout << "You already checked here." << endl;
                        }
                    } else {
                        cout << "You do not search under the mattress." << endl;
                    }
                    printLine();
                    break;

                case 3:
                    printLine();
                    cout << "You open the drawer. There are 3 compartments. Which one? (1/2/3): ";
                    cin >> subChoice;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input for compartment." << endl;
                    } else if (subChoice == 1) {
                        cout << "Compartment 1: old receipts and lint." << endl;
                    } else if (subChoice == 2) {
                        if (!hasKey) {
                            cout << "You find a small brass key in compartment 2!" << endl;
                            hasKey = true;
                        } else {
                            cout << "Compartment 2 is empty now; you already took the key." << endl;
                        }
                    } else if (subChoice == 3) {
                        cout << "Compartment 3: a folded paper that reads 'consider the lamp'." << endl;
                        if (!hasNote) hasNote = true;
                    } else {
                        cout << "There is no such compartment." << endl;
                    }
                    printLine();
                    break;

                case 4:
                    printLine();
                    cout << "You inspect the painting. The frame seems slightly loose." << endl;
                    cout << "Pull the frame? (1-Yes 2-No): ";
                    cin >> subChoice;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Input error - you step back." << endl;
                    } else if (subChoice == 1) {
                        if (!secretFound) {
                            cout << "A small compartment behind the frame contains a riddle: 'Not above, not high, but where light cannot spy.'\n";
                            secretFound = true;
                            if (!hasNote) hasNote = true;
                        } else {
                            cout << "You already opened the frame earlier." << endl;
                        }
                    } else {
                        cout << "You leave the painting untouched." << endl;
                    }
                    printLine();
                    break;

                case 5:
                    printLine();
                    cout << "You look at the window; it's small and sealed shut." << endl;
                    if (!lookedWindow) {
                        cout << "The outside light is dim; not much sunlight reaches this room." << endl;
                        lookedWindow = true;
                    } else {
                        cout << "You already looked at the window." << endl;
                    }
                    printLine();
                    break;

                case 6:
                    printLine();
                    cout << "A lamp sits on the table. Switch it on? (1-Yes 2-No): ";
                    cin >> subChoice;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input for lamp." << endl;
                    } else if (subChoice == 1) {
                        if (!hasLamp) {
                            cout << "You switch the lamp on. The room brightens and you spot a loose floorboard." << endl;
                            hasLamp = true;
                        } else {
                            cout << "The lamp is already on." << endl;
                        }
                    } else {
                        cout << "You do not switch the lamp." << endl;
                    }
                    printLine();
                    break;

                case 7:
                    printLine();
                    cout << "You inspect the floor near the bed." << endl;
                    if (hasLamp) {
                        if (!lookedFloor) {
                            cout << "With the lamp's light you notice a loose board. Under it is a decorative key (not the door key)." << endl;
                            lookedFloor = true;
                        } else {
                            cout << "You already checked under the floorboard." << endl;
                        }
                    } else {
                        cout << "It's too dark to examine the floor properly." << endl;
                    }
                    printLine();
                    break;

                case 8:
                    printLine();
                    cout << "You look up at the ceiling and find a painted-over vent." << endl;
                    if (!lookedCeiling) {
                        cout << "Near the vent you can faintly see some numbers, possibly part of a clue." << endl;
                        lookedCeiling = true;
                    } else {
                        cout << "You already inspected the ceiling." << endl;
                    }
                    printLine();
                    break;

                case 9:
                    printLine();
                    cout << "You try the door handle and push." << endl;
                    if (doorUnlocked) {
                        cout << "The door opens. You step out. You escaped!" << endl;
                    } else {
                        if (hasKey) {
                            cout << "You have a key. Use it now? (1-Yes 2-No): ";
                            cin >> subChoice;
                            if (!cin.fail() && subChoice == 1) {
                                cout << "You unlock the door and it opens. You escape!" << endl;
                                doorUnlocked = true;
                            } else {
                                cout << "You keep the key for now." << endl;
                            }
                        } else {
                            cout << "The door is locked and you do not have a key yet." << endl;
                        }
                    }
                    printLine();
                    break;

                case 10:
                    printLine();
                    cout << "Reviewing collected clues:" << endl;
                    if (!hasNote && !secretFound && !hasLamp) {
                        cout << "- You have no collected clues yet." << endl;
                    } else {
                        if (hasNote) {
                            cout << "- Note: 'When light fails, the key hides low.'\n";
                        }
                        if (secretFound) {
                            cout << "- Riddle: 'Not above, not high, but where light cannot spy.'\n";
                        }
                        if (hasLamp) {
                            cout << "- Lamp: using it revealed a loose floorboard." << endl;
                        }
                    }
                    printLine();
                    break;

                case 11:
                    printLine();
                    cout << "You chose to end this attempt. You may restart." << endl;
                    printLine();
                    break;

                default:
                    cout << "Invalid choice. Enter a number between 1 and 11." << endl;
                    break;
            } 

            if (doorUnlocked) {
                cout << "Playthrough complete: you escaped!" << endl;
                break;
            }
            if (choice == 11) {
                cout << "Playthrough ended by player." << endl;
                break;
            }

            if (hasLamp && secretFound && !hasKey) {
                cout << "\n[Hint] The clues suggest the key is hidden low where light was needed." << endl;
            }
        } 

        // file handling
        ofstream logFile("game_log.txt", ios::app);
        if (logFile.is_open()) {
            int totalTimeTaken = duration_cast<seconds>(steady_clock::now() - startTime).count();
            logFile << "Player: " << playerName
                    << " | Time Taken: " << totalTimeTaken << " sec"
                    << " | Result: " << (doorUnlocked ? "Escaped" : "Failed") << endl;
            logFile.close();
        }

        cout << "\nWould you like to play again? (y/n): ";
        cin >> replay;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } 

    cout << "\nThank you for playing. Goodbye." << endl;
    return 0;
}

