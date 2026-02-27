#ifndef RPG_H_
#define RPG_H_

#include <cstdlib>
#include <iostream>

using namespace std;


class TD
{
    private:
        // Variables for player's character
        string P1name;      // Name of the player's character
        string P1artifact;  // Name of the player's artifact, Adds bonuses depending on chosen item
        string P1class;     // Name of the player's chosen class, Adds minor bonuses

        int P1abilID;       // Used to identify which ability the player has
        bool P1abilReady;   // Keeps track of ability cooldown (5 turns)
        int P1DPCAP;        // the maximum amount of defense a player is allowed to have.
        int P1health;       // one point of health increases the total health by 5.
        int P1defens;       // one point of defense increases DP by 1
        int P1speed;        // compared at the start of combat. whoever has the higher speed goes first
        int P1might;        // one point of might increases damage by half a point
        int P1luck;         // one point of luck increase critical chance by 1/x, with x being (15 - P1luck).
        int P1bonus;        // Identifies the player's artifact for the purpose of switching
        
        int P1totalHP;      // The full health of player 1. P1totalHP = P1health * 5.
        int P1currHP;       // Measures the player's current health

        // Combat related variables
        int turns;          // determine whose turn it is during combat
        int risk;           // determines what enemies will be encountered
        int gold;           // Keeps track of how much money the player currently has. Earned from fights, spent at the merchant.

        // Statistics variables
        int days;           // One event is one day. An event is the shopkeeper, a fight, or the puzzle.
        bool isBossSlain;   // A check to see if the final boss has been killed. Controls what is shown on the results page
        bool isJourneyOver; // A check to see if the player has died or defeated the boss. Bring up the results screen if either has happened
        int kills;          // Keeps track of how many monsters the player has slain
        int totalGold;      // Keeps track of how much money has been earned in total

        // Merchant related variables
        int ticketCounter;          // used to keep track of lottery tickets
        bool hardenedDieBought;     // A check to remove hardened dice from the shopkeeper's inventory if they have been purchased
        bool sharpenedDieBought;    // A check to remove the sharpened dice for the same reason as above

    public:
        TD();                       // the game object
        void start();               // begin the game using chosen input from user
        char menu();                // the main menu of the game
        void createCharacter();     // character creation function, calls statAdjust, selectClass, selectArtifact, and then shows the player character
        void selectClass();         // class selection function, adjusts stats according to choice
        void selectArtifact();      // artifact selection function, adjusts stats according to choice

        void printCharacter();              // show the player their character
        void printStats();                  // show the player character's stats
        void statAdjust();                  // allow the player to alter stat numbers
        void statCheck(int&, int&, int);    // Ensures player stats do not exceed the max (10)
                
        void journey();                     // The main function that handles which events happen
        void introduction();                // Gives the player information on the story
        void proceed();                     // Pauses printing to give the player a moment to read
        void inputCorrection(char&);        // Ensure user inputs for chars is lowercase
        void braces(int);                   // Various braces to improve the UI's appearance
        void results();                     // Prints the player results and death/victory message

        void encounterStart();              // Main combat function. Calls getEnemy() and handles player and enemy actions until one or the other's HP is 0
        void getEnemy(int&, string&, int&, int&, int&, int&, int&, int&, int&);  // Function that selects an enemy
        void entrance(int, string);                 // Prints an introduction to each enemy
        void playerAction(int&, int&, int&, int&);        // Gets player combat action
        void enemyAction(int&, int, int&, int, int);     // Gets enemy combat action

        void shop();                        // Main merchant function
        void shopItemList();                // See what the merchant has for sale
        void shopDice(int &, int);          // Purchasing function specifically for the two dice items
        void shopTalk();                    // Speak to the merchant, use random text depending on the day
        
        void puzzleMain();                  // Main puzzle function, introduces the challenge and what is at stake
        void puzzle1(int&);                 // First puzzle function, a randomly selected maze
        void puzzle2(int&);                 // Second puzzle function, a randomly selected riddle
        void puzzle3(int&);                 // Third puzzle function, a Zebra puzzle with a randomly selected question
};

#endif