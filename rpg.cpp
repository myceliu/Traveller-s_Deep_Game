#include "rpg.h"
#include <fstream>
#include <limits>

TD::TD()                       // the game object
{
    // Information for player character
    P1name = "";
    P1artifact = "";
    P1health = P1defens = P1speed = P1might = P1luck = 1;
    P1totalHP = P1currHP = 0;
    P1abilID = 0;
    P1abilReady = false;
    abilControl = 0;
    P1DPCAP = 0;
    
    // Journey related information
    gold = totalGold = 15;
    risk = 1;
    days = 0;
    isBossSlain = 0;
    isJourneyOver = false;
    kills = 0;

    // Shop related information
    ticketCounter = 5;
    hardenedDieBought = false;
    sharpenedDieBought = false;
}

void TD::start()               // begin the game using chosen input from user
{
    bool done = false;

    srand(time(0));             // ensure all randomized selections are different for each playthrough

    do
    {
        char choice = menu();                                   // Use user's selection to decide which switch case to perform
        switch(choice) 
        {
            case '1': journey(); break;                                                // start game
            case '0': done = true; break;                                              // quit game
            default: printf("\t\t\t\t     *> You cannot perform this action.\n\n");    // Give an error if an unrecognized input is found
        } 
    }while (!done);
}

char TD::menu()                // the main menu of the game
{
    string choice;

    printf("\t\t\t\t[]     .--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--.     []\n");
    printf("\t\t\t\t[]    / .. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\    []\n");
    printf("\t\t\t\t      \\ \\/\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ \\/ / \n");
    printf("\t\t\t\t       \\/ /`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'\\/ / \n");
    printf("\t\t\t\t       / /\\     ,--,--'               .  .          .      .-,--.                  / /\\ \n");
    printf("\t\t\t\t      / /\\ \\    `- | ,-. ,-. .  , ,-. |  |  ,-. ,-. ' ,-.  ' |   \\ ,-. ,-. ,-.    / /\\ \\ \n");
    printf("\t\t\t\t      \\ \\/ /     , | |   ,-| | /  |-' |  |  |-' |     `-.    |   / |-' |-' | |    \\ \\/ / \n");
    printf("\t\t\t\t[]     \\/ /      `-' '   `-^ `'   `-' `' `' `-' '     `-'  `-^--'  `-' `-' |-'     \\/ /     []\n");
    printf("\t\t\t\t[]     / /\\      <]>          //-------~------><--------------.----^\\__/\\  |       / /\\     []\n"); 
    printf("\t\t\t\t      / /\\ \\     (*)OXOXOXOXO[#}===========\\=============================| '      / /\\ \\ \n");
    printf("\t\t\t\t      \\ \\/ /     <]           \\\\----^^----------^---------/\\-----~------/         \\ \\/ / \n");
    printf("\t\t\t\t       \\/ /                                                                        \\/ / \n");
    printf("\t\t\t\t       / /\\.--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--..--./ /\\ \n");
    printf("\t\t\t\t      / /\\ \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\.. \\/\\ \\ \n");
    printf("\t\t\t\t[]    \\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `'\\ `' /    []\n");
    printf("\t\t\t\t[]     `--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'`--'     [] \n\n");
    printf("\t\t\t\t                                 +---------------------------+\n");
    printf("\t\t\t\t                                 |  [1]    BEGIN JOURNEY     |\n");
    printf("\t\t\t\t                                 |  [0]    QUIT              |\n");
    printf("\t\t\t\t                                 +---------------------------+\n");
    printf("\t\t\t\t[]                         Game Design by [mycelium]. Created 2026                          []\n");
    printf("\t\t\t\t[]                                         Version 1.4                                      []\n");
    printf("\t\t\t\t[]                                                                                          []");
    printf("\n\t\t\t\t     *> Psst... UI looks strange? Try full-screening the terminal.\n");
    printf("\n\t\t\t\t     Select menu option: ");
    cin >> choice;
    
    return choice[0];           // Return user's selection from the menu
}

void TD::createCharacter()     // character creation function, calls statAdjust, selectClass, selectArtifact, and then shows the player character
{
    printf("\t\t\t\t[]\t\t\t           +----------=----------+\t\t\t\t    []\n");
    printf("\t\t\t\t[]\t\t\t           |~ Character Creator ~|\t\t\t\t    []\n");
    printf("\t\t\t\t\t\t\t           +----------=----------+\n");
    printf("\t\t\t\t     Enter Name. Must be between 4 - 11 characters.\n\t\t\t\t     --> ");
    //scanf("%s", &P1name);
    cin.ignore(100, '\n');
    getline(cin, P1name);

    // if length is less than 4 characters or greater than 11, reject it and ask for a new one
    while(1)
    {
        if(P1name.length() < 12 && P1name.length() > 3) { break; }
        printf("\n\t\t\t\t     Please enter a valid name.");
        printf("\n\t\t\t\t     --> ");

        getline(cin, P1name);
    }

    statAdjust();       // Take player to stat allocation menu
    braces(5);

    selectClass();      // Take player to class selection menu
    braces(5);

    selectArtifact();   // Take player to artifact selection menu
    braces(5);

    printCharacter();   // Show the player their constructed character
    braces(5);

    proceed();
}

void TD::selectClass()         // class selection function, adjusts stats according to choice
{
    braces(1);
    printf("\t\t\t\t\t\t\t              Select your class.\n");

    printf("\t\t\t\t           (a) Awoken Knight\n\t\t\t\t           An ancient Neanderthal from a kingdom thousands of years dead. Cursed");
    printf("\n\t\t\t\t           to never truly rest until evil is forever destroyed from the land.\n\t\t\t\t           [+2 defense] [DP 20] [Ability: Unbreakable Defense]\n\n");

    printf("\t\t\t\t           (b) Sylvan Psion\n\t\t\t\t           A warrior from the Southern Forest, trained in martial arts and phrenic");
    printf("\n\t\t\t\t           warfare. Sworn to protect nature from all threats to its stability.\n\t\t\t\t           [+2 speed] [DP 15] [Ability: Magician's First-Aid]\n\n");
    
    printf("\t\t\t\t           (c) Shadow Wizard\n\t\t\t\t           A skilled self-taught magician who leads a crime organization in the");
    printf("\n\t\t\t\t           city of Chathis. No motivation to delve into Traveller's Deep other than not");
    printf("\n\t\t\t\t           wanting their reign of terror and crime to come to such an abrupt end.\n\t\t\t\t           [+2 luck] [DP 10] [Ability: Summon IED]\n\n");
    
    printf("\t\t\t\t           (d) Mynean Assassin\n\t\t\t\t           A hired killer from the foreshore kingdom of Myneaos. They use their");
    printf("\n\t\t\t\t           kind's natural stinging cells and malleable body to gain an advantage in their");
    printf("\n\t\t\t\t           unscrupulous line of work. They were paid by an anonymous and wealthy client");
    printf("\n\t\t\t\t           to prevent the ascension of The Warlord.\n\t\t\t\t           [+2 health] [DP 10] [Ability: Shimmering Skin]\n\n");

    printf("\t\t\t\t           (e) Royal Barbarian\n\t\t\t\t           A reptilian warrior from Agartha, migrating from the distant land to");
    printf("\n\t\t\t\t           prove his might and worthiness to take the throne of perfect ratios within");
    printf("\n\t\t\t\t           the depths of the earth. What better way than to slay a god?\n\t\t\t\t           [+2 might] [DP 12] [Skull Cracker]\n\n");

    printf("\t\t\t\t           (f) Miserable Scapegoat\n\t\t\t\t           A sacrifice to The Warlord, bound in chains and sent into");
    printf("\n\t\t\t\t           Traveller's Deep to serve as an appetizer to the newborn god. The odds are");
    printf("\n\t\t\t\t           not in your favor.\n\t\t\t\t           [-2 all stats] [DP 7] [Plead for Mercy]\n\n");

    printf("\t\t\t\t           (g) Blackened Skeleton\n\t\t\t\t           An alchemist's failed attempt to emulate the ancient preservation");
    printf("\n\t\t\t\t           rituals of the Neanderthals. The resulting abomination survived all attempts");
    printf("\n\t\t\t\t           of destruction. It wanders the earth as nothing more an avatar of wrath.");
    printf("\n\t\t\t\t           It is by sheer coincidence that it has wandered into Traveller's Deep.\n\t\t\t\t           [+5 might] [-5 Health] [DP 10] [Refusal of Death]\n\n");

    printf("\t\t\t\t           (h) Whimsicial Mesmerizer\n\t\t\t\t           A young magician, whose powers are gleaned from a small magic");
    printf("\n\t\t\t\t           feline creature found in a dungeon elsewhere in the world. The creature's");
    printf("\n\t\t\t\t           influence has warped her body somewhat. Primarily, it allows her to");
    printf("\n\t\t\t\t           dramatically transform into a form better suited for combat.\n\t\t\t\t           [+4 defense/+3 luck +2 might] [DP 8] [Magic Meow Transformation!]\n\n");
    braces(0);
        
    printf("\n\t\t\t\t     --> ");
    cin >> P1class;

    if (P1class == "b" || P1class == "B")
    {
        P1class = "Sylvan Psion";
        P1abilID = 2;           // the ability ID is used during combat to select the proper effect
        P1DPCAP = 15;           // The maximum amount of defense this class can naturally attain
        P1speed+=2;
        abilControl = 0;
    }
    else if(P1class == "c" || P1class == "C")
    {
        P1class = "Shadow Wizard";
        P1abilID = 3;
        P1DPCAP = 10;
        P1luck+=2;
        abilControl = 0;
    }
    else if(P1class == "d" || P1class == "D")
    {
        P1class = "Mynean Assassin";
        P1abilID = 4;
        P1DPCAP = 10;
        P1health+=2;
        abilControl = 5; // shimmer off. 6 for shimmer on
    }
    else if(P1class == "e" || P1class == "E")
    {
        P1class = "Royal Barbarian";
        P1abilID = 5;
        P1DPCAP = 12;
        P1might+=2;
        abilControl = 0;
    }
    else if(P1class == "f" || P1class == "F")
    {
        P1class = "Miserable Scapegoat";
        P1abilID = 6;
        P1DPCAP = 7;
        P1health-=2;
        P1defens-=2;
        P1speed-=2;
        P1might-=2;
        P1luck-=2;
        abilControl = 0;
    }
    else if(P1class == "g" || P1class == "G")
    {
        P1class = "Blackened Skeleton";
        P1abilID = 7;
        P1DPCAP = 10;
        P1health-=5;
        P1might+=5;
        abilControl = 1; // Revive ready. 0 for revive used
    }
    else if(P1class == "h" || P1class == "H")
    {
        P1class = "Whimsical Magician";
        P1abilID = 8;
        P1DPCAP = 8;
        P1defens+=4;
        abilControl = 3; // Base form. 4 for magical girl form
    }
    else
    {
        P1class = "Awoken Knight";
        P1abilID = 1;
        P1DPCAP = 20;
        P1defens+=2;
    }
}

void TD::selectArtifact()      // artifact selection function, adjusts stats according to choice
{
    braces(1);
    printf("\t\t\t\t\t\t       Choose your starting artifact, or none at all.");
    printf("\n\t\t\t\t       (a) White Granite Elephant\n\t\t\t\t        [+2 might] [-2 speed]\n");
    printf("\n\t\t\t\t       (b) Poulaines of L'Bron\n\t\t\t\t        [+2 speed] [+3 defense]\n");
    printf("\n\t\t\t\t       (c) A Palm-sized Horse\n\t\t\t\t        [+1 speed] [+1 might] [+1 luck] [-3 defense]\n");
    printf("\n\t\t\t\t       (d) Blackened Bone\n\t\t\t\t        [+3 might] [-2 health]\n");
    printf("\n\t\t\t\t       (e) Effigy of Labu\n\t\t\t\t        [+2 health]\n\n\t\t\t\t       (x) No item");
    
    braces(0);
    printf("\n\t\t\t\t     --> ");
    cin >> P1artifact;

    if (P1artifact == "a" || P1artifact == "A")
    {
        P1artifact = "White Granite Elephant";
        P1might+=2;
        P1speed-=2;
        P1bonus = 1;            // Bonus is used to keep track of which artifact is used, in the event the player chooses to replace their artifact
    }
    else if(P1artifact == "b" || P1artifact == "B")
    {
        P1artifact = "Poulaines of L'Bron";
        P1speed+=2;
        P1defens+=3;
        P1bonus = 2;
    }
    else if(P1artifact == "c" || P1artifact == "C")
    {
        P1artifact = "A Palm-sized Horse";
        P1speed+=1;
        P1luck+=1;
        P1might+=1;
        P1defens-=3;
        P1bonus = 3;
    }
    else if(P1artifact == "d" || P1artifact == "D")
    {
        P1artifact = "Blackened Bone";
        P1might+=3;
        P1health-=2;
        P1bonus = 4;
    }
    else if(P1artifact == "e" || P1artifact == "E")
    {
        P1artifact = "Effigy of Labu";
        P1health+=2;
        P1bonus = 5;
    }
    else
    {
        P1artifact = "None";
        P1bonus = 0;
    }

    // ensure all player stats are at least 1 in the incident an artifact's negative effects are too strong

    if(P1health<=0)  { P1health = 1; }
    if(P1defens<=0)  { P1defens = 1; }
    if(P1speed<=0)   { P1speed = 1; }
    if(P1might<=0)   { P1might = 1; }
    if(P1luck<=0)    { P1luck = 1; }

    // Player's Health stat has at this point been settled, update their health
    P1totalHP = P1health * 5;
    P1currHP = P1totalHP;
}

void TD::printCharacter()              // show the player their character
{
    printf("\n\t\t\t\t\t\t\t   |I>======<I>======<I>======<I>======<I|");
    printf("\n\t\t\t\t\t\t\t        Name:      %s", P1name.c_str());
    printf("\n\t\t\t\t\t\t\t        Class:     %s", P1class.c_str());
    printf("\n\t\t\t\t\t\t\t        Health:    %d/%d", P1currHP, P1totalHP);
    printf("\n\t\t\t\t\t\t\t        Artifact:  %s", P1artifact.c_str());
    printf("\n\t\t\t\t\t\t\t        Gold:      %d", gold);
    printf("\n\t\t\t\t\t\t\t          []========[<O>]========[]");
    printf("\n\t\t\t\t\t\t\t          |   Health:    %d\t  |", P1health);
    printf("\n\t\t\t\t\t\t\t          |   Defense:   %d\t  |", P1defens);
    printf("\n\t\t\t\t\t\t\t          |   Speed:     %d\t  |", P1speed);
    printf("\n\t\t\t\t\t\t\t          |   Might:     %d\t  |", P1might);
    printf("\n\t\t\t\t\t\t\t          |   Luck:      %d\t  |", P1luck);
    printf("\n\t\t\t\t\t\t\t          []========[===]========[]\n");
    printf("\t\t\t\t\t\t\t   |I>======<I>======<I>======<I>======<I|\n");

}

void TD::statAdjust()                  // allow the player to enter stat numbers
{
    int points = 16;
    char choice;
    int Iamount;

    while(points != 0)  // Player enters the letter of their choice, then a number between 0 - 9 to adjust the stat. Invalid inputs are all rejected
    {                   // Continue point allocation until points has run out
        printf("\n\t\t\t\t\t\t          Choose a skill to adjust. %d points remaining.", points);
        printf("\n\t\t\t\t[]\t\t                                                        \t\t    []");
        printf("\n\t\t\t\t[]\t\t\t          []========[<O>]========[]                   \t\t    []");
        printf("\n\t\t\t\t\t\t\t          | (a)  Health:    %d\t  |", P1health);
        printf("\n\t\t\t\t\t\t\t          | (b)  Defense:   %d\t  |", P1defens);
        printf("\n\t\t\t\t\t\t\t          | (c)  Speed:     %d\t  |", P1speed);
        printf("\n\t\t\t\t\t\t\t          | (d)  Might:     %d\t  |", P1might);
        printf("\n\t\t\t\t\t\t\t          | (e)  Luck:      %d\t  |", P1luck);
        printf("\n\t\t\t\t\t\t\t          []========[===]========[]\n\t\t\t\t     --> ");
        cin >> choice;
        cin.clear();

        inputCorrection(choice);

        if(choice >= 'a' && choice < 'f' && !isdigit(choice))    // only accept the letters a - e
        {
            printf("\n\t\t\t\t     By how many points?\n\t\t\t\t     (%c)--> ", choice);
            cin >> Iamount;

            while(1)        // Loop until the player provides valid input
            {
                if(cin.fail() || Iamount < 0)   // Reject non-numeric input and negative integers
                {
                    printf("\n\t\t\t\t     *> Invalid entry. Provide a positive number, or 0.\n\t\t\t\t     (%c)--> ", choice);
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');    // Completely clears the buffer
                    cin >> Iamount;
                }
                if(!cin.fail())
                {
                    break;
                }
            }

            if(Iamount > points)
            {
                printf("\n\t\t\t\t     *> You do not have enough points for this action.\n");
            }
            else    // Switch for performing the player's choice
            {
                switch (choice)
                {
                    case 'a': statCheck(P1health, points, Iamount); break;
                    case 'b': statCheck(P1defens, points, Iamount); break;
                    case 'c': statCheck(P1speed, points, Iamount); break;
                    case 'd': statCheck(P1might, points, Iamount); break;
                    case 'e': statCheck(P1luck, points, Iamount); break;
                    default: break;
                }
            }
        }
        else
        {
            printf("\n\t\t\t\t     *> You cannot perform this action.\n");
        }
    }
}

void TD::statCheck(int& stat, int& points, int raise)    // Ensures player stats do not exceed the max (10)
{
    if((stat > 10) || (stat+raise) > 10)        // if the skill is already at max, or if the point allocation exceeds the max, reject it
    {
        printf("\n\t\t\t\t     *> You cannot perform this action.\n");
    }
    else
    {
        stat+=raise;
        points-=raise;
    }
}

void TD::journey()                     // The main function that handles which events happen
{
    introduction();         // Introduce the player to the game's premise

    createCharacter();      // Take player to character creation before the game properly begins

    while(P1currHP > 0 && !isJourneyOver)     // while player is still alive and their journey has not ended 
    {
        if(days == 5)       // Puzzle occurs on the 5th day of travel
        {
            puzzleMain();
        }
        else if(days == 2 || days == 6 || days == 9 )      // Merchant is encountered on the 2nd, 6th, and 9th days
        {
            shop();
        }
        else                    // Every other day is a combat encounter
        {
            encounterStart();
        }

        days++;     // days will go up every time something has finished
    }
    
    // Show the player the results of their run
    results();
    
    // reset player stats after attempt to prevent interference with further runs in the player decides to keep playing
    P1currHP = P1totalHP = 1;
    days = kills = risk = 0;
    gold = totalGold = 15;
    P1health = P1defens = P1speed = P1might = P1luck = 1;
    isBossSlain = false;
    isJourneyOver = false;
    ticketCounter = 5;
    if(hardenedDieBought == true)  { hardenedDieBought = false; }
    if(sharpenedDieBought == true) { sharpenedDieBought = false;}
}

void TD::introduction()                // Gives the player information on the story
{
    braces(1);
    printf("\t\t\t       |[]|    In the deepest dungeon in the world, Traveller's Deep, it is said that a new god is |[]|\n");
    printf("\t\t\t       |[]| born once every one thousand years. This god determines the fate of the world, until a |[]|\n");
    printf("\t\t\t       |[]| new god is born the next millenium. Explorers of Traveller's Deep have reported        |[]|\n");
    printf("\t\t\t       |[]| sightings of a new god, but something is amiss. This god is violent, cruel, and savage.|[]|\n");
    printf("\t\t\t       |[]| If it were to reach the surface, it would endanger all life and civilization. This new |[]|\n");
    printf("\t\t\t       |[]| god, The Warlord, must be stopped at any cost. You, Traveller, must destroy it.        |[]|");
    braces(0);
    
    proceed();
}

void TD::proceed()                     // Pauses printing to give the player a moment to read
{
    char temp[30];

    braces(5);
    printf("\n\t\t\t             *> Enter any letter to continue.\n\t\t\t\t     --> ");
    scanf("%s", temp);
    braces(5);
}

void TD::inputCorrection(char& userInput)        // Ensure user inputs for chars is lowercase
{
    if(isupper(userInput))
    {
        userInput = tolower(userInput);
    }
}

void TD::braces(int controller)                   // Various braces to improve the UI's appearance
{
    switch(controller)
    {
        case 0: // closing brace
            printf("\n\t\t\t       |[]|>====================-------------======|[===]|======-------------=====================<|[]|\n");
            break;
        case 1: // regular opening brace
            printf("\n\t\t\t       |[]|>====================-------------======|[<O>]|======-------------=====================<|[]|\n");
            break;
        case 2: // merchant opening brace
            printf("\n\t\t\t       |[]|>====================-------------======|[<$>]|======-------------=====================<|[]|\n");
            break;
        case 3: // puzzlemaster opening brace
            printf("\n\t\t\t       |[]|>====================-------------======|[<?>]|======-------------=====================<|[]|\n");
            break;
        case 4: // enemy entrance opening brace
            printf("\n\t\t\t       |[]|>====================-------------======|[<X>]|======-------------=====================<|[]|\n");
            break;
        case 5: // empty brace
            printf("\n\t\t\t       |[]|                                                                                        |[]|\n");
            break;
        default:
            break;
    }
}

void TD::results()                     // Prints the player results and death/victory message
{
    braces(1);
    printf("\t\t\t       |[]|                              Your journey lasted %d days.\t                           |[]|\n", days-1);
    printf("\t\t\t       |[]|                                You have earned %d gold.\t                           |[]|\n", totalGold);
    printf("\t\t\t       |[]|                               You have slain %d foes.\t                           |[]|\n", kills);
    if(isBossSlain)
    {
        printf("\t\t\t       |[]| You successfully defeated The Warlord. The new age has no guiding god or force at its  |[]|\n");
        printf("\t\t\t       |[]| forefront. For the first time in history the people of the world must decide their     |[]|\n");
        printf("\t\t\t       |[]| own fate.                                                                              |[]|");
    }
    else
    {
        printf("\t\t\t       |[]|                 You were slain in battle, unable to defeat The Warlord.                |[]|\n");
        printf("\t\t\t       |[]|                                         ,-=-.                                          |[]|\n");
        printf("\t\t\t       |[]|                                        /  +  \\                                         |[]|\n");
        printf("\t\t\t       |[]|                                        | ~~~ |                                         |[]|\n");
        printf("\t\t\t       |[]|                                        |R.I.P|                                         |[]|\n");
        printf("\t\t\t       |[]|                                        |_____|                                         |[]|");
    }
    braces(0);

    proceed();
}

void TD::encounterStart()              // Main combat function. Calls getEnemy() and handles player and enemy actions until one or the other's HP is 0
{
    int eneID = 0;              // ID of enemy
    string eneName = "";        // name of enemy
    int eneHP, eneMAXHP = 1;    // enemy health points
    int eneDP, eneDPCAP = 1;    // enemy's DP points, their DP cap
    int eneSpeed = 1;           // enemy's speed
    int eneLuck = 1;            // enemy's chance for crits
    int maxDamage = 1;          // the maximum amount of damage an enemy may deal with one attack. Differs by enemy.
    int reward = 1;             // the monetary reward for vanquishing the foe
    int cooldown = 20;          // how many turns must be waited to use ability
    int shimmerDuration = 8;    // how many turns Shimmer is active
    bool combatOver = false;    // manages the combat loop

    P1abilReady = true;         // Set ability to ready before every combat encounter

    turns = 0;
    int playerDP = P1defens;    // save the player's defense so it can be updated during combat without altering the stat itself
        
    getEnemy(eneID, eneName, eneHP, eneDP, eneDPCAP, eneSpeed, eneLuck, maxDamage, reward);   // acquire enemy and their stats
    eneMAXHP = eneHP;

    entrance(eneID, eneName);   // Give a description of the enemy
    
    if(eneSpeed > P1speed)    // compare player speed to enemy. if the enemy is faster, turns start on an odd number
    {
        printf("\n\t\t\t\t       *> Your foe is faster! They have the advantage.\n");
        turns = 1;              // every odd number, the enemy gets to attack
    }

    // combat loop
    while(!combatOver)
    {
        printf("\n\t\t\t\t       []|>======|[<%d>]|======<|[]\t |I>======<I>======<I>======<I>======<I|\n", turns);
        if(turns %2 == 0)
        {printf("\t\t\t\t       |   TURN: %d : PLAYER\t |\t    %s\t    %s\n", turns, P1name.c_str(), eneName.c_str());}
        else
        {printf("\t\t\t\t       |   TURN: %d : ENEMY\t |\t    %s\t    %s\n", turns, P1name.c_str(), eneName.c_str());}
        printf("\t\t\t\t       |   DAY:  %d\t\t |\t    HP: %d/%d\t    HP: %d/%d\n", days, P1currHP, P1totalHP, eneHP, eneMAXHP);
        printf("\t\t\t\t       |   RISK: %d\t\t |\t    DP: %d/%d\t    DP: %d/%d\n", risk, playerDP, P1DPCAP, eneDP, eneDPCAP);
        printf("\t\t\t\t       []|>======|[===]|======<|[]\t |I>======<I>======<I>======<I>======<I|\n");

        if (turns %2 == 0) // turn is even, player gets to go
        {
            braces(5);
            playerAction(playerDP, eneDP, eneHP, cooldown, eneSpeed, combatOver, eneID);
        }
        else               // turn is odd, enemy gets to go
        {
            enemyAction(playerDP, maxDamage, eneDP, eneID, eneDPCAP);
        }
        turns++;

        if(P1currHP > P1totalHP)  { P1currHP-=1; }  // If the player has overheal, decay the overheal

        if(!P1abilReady)                    // If player ability isn't ready, then lower the cooldown
        {
            if(P1abilID == 4 && abilControl == 6)
            {
                shimmerDuration--;
                if(shimmerDuration <= 0)
                { 
                    abilControl = 5;
                    printf("\n\t\t\t\t\t       *> Your skin returns to normal.\n");
                }
            }
            cooldown--;
            if(cooldown <= 0)   { P1abilReady = true; } // if cooldown reaches 0, allow player to use their ability again
        }
        else
        {
            shimmerDuration = 8;
            printf("\n\t\t\t\t\t       *> Your ability is ready.\n");
        }

        if(P1currHP <= 0 && abilControl == 1)
        {
            printf("\n\t\t\t\t      *> The magic holding your bones together is weakened, but you remain undefeated.");
            printf("\n\t\t\t\t      *> You rise again.\n");
            abilControl = 0;        // Revive has been used
            P1currHP = P1totalHP;   // Heal to full health
        }

        if(P1currHP <= 0 || eneHP <= 0)
        {
            combatOver = true;
        }
    }
    
    braces(5);
    if(P1currHP <= 0)       // if player has died, show death screen. If not, show rewards screen.
    {
        isJourneyOver = true;
        printf("\n\t\t\t\t      *> You have been slain.\n");
    }
    else if(eneHP > 0)
    {
        printf("\n\t\t\t\t      *> You have fled combat. Sometimes cowards are the ones who survive.\n");
    }
    else
    {
        printf("\t\t\t\t\t\t\t      *> %s has been defeated!\n", eneName.c_str());
        gold+=reward;
        totalGold+=reward;
        kills++;
        printf("\t\t\t\t\t\t\t      *> You have acquired %d gold. Total gold: %d", reward, gold);
    }
    braces(5);
    proceed();

    if(risk == 7 && !isJourneyOver)     // If the Warlord has been slain, set the journey to be over and victory to true, for the results screen
    {
        isJourneyOver = true;
        isBossSlain = true;
    }

    risk++;                             // continue increasing risk as the journey goes on
}

void TD::getEnemy(int &eneID, string &eneName, int &eneHP, int &eneDP, int& eneDPCAP, int &eneSpeed, int &eneLuck, int &maxDamage, int &reward)  // Function that selects an enemy
{
    // risk starts at 1, the lowest. each enemy encounter risk increases by 1
    int decider;
    
    if (risk < 3)               // spawn a low stakes enemy
    {
        decider = rand()%4;

        reward = rand()%20 + 5;

        switch(decider)
        {
            case 0:
                eneID = 1;
                eneName = "Goblin";
                maxDamage = 3;
                eneHP = 10;
                eneDP = 4;
                eneDPCAP = 7;
                eneSpeed = 3;
                eneLuck = 2;
                break;
            case 1:
                eneID = 2;
                eneName = "Dungeon Eagle";
                maxDamage = 5;
                eneHP = 11;
                eneDP = 2;
                eneDPCAP = 10;
                eneSpeed = 10;
                eneLuck = 2;
                break;
            case 2:
                eneID = 3;
                eneName = "Zombie";
                maxDamage = 8;
                eneHP = 10;
                eneDP = 5;
                eneDPCAP = 10;
                eneSpeed = 3;
                eneLuck = 5;
                break;
            case 3:
                eneID = 4;
                eneName = "Chest-mimicking Crab";
                maxDamage = 4;
                eneHP = 3;
                eneDP = 20;
                eneDPCAP = 30;
                eneSpeed = 3;
                eneLuck = 3;
            default:
                break;
        }
    }
    else if (risk == 4 || risk == 6) // spawn a high-stakes encounter
    {
        decider = rand()%3;

        reward = rand()%50 + 20;
        
        switch(decider)
        {
            case 0:
                eneID = 5;
                eneName = "Dragon";
			    maxDamage = 12;
			    eneHP = 30;
			    eneDP = 8;
                eneDPCAP = 20;
			    eneSpeed = 6;
			    eneLuck = 8;
                break;
            case 1:
                eneID = 6;
                eneName = "Ogre";
			    maxDamage = 11;
			    eneHP = 20;
			    eneDP = 12;
                eneDPCAP = 12;
			    eneSpeed = 1;
			    eneLuck = 2;
                break;
            case 2:
                eneID = 7;
                eneName = "Living Armour";
                maxDamage = 12;
                eneHP = 25;
                eneDP = 11;
                eneDPCAP = 30;
                eneSpeed = 3;
                eneLuck = 5;
            default:
                break;
        }
    }
    else if (risk == 3 || risk == 5) // spawn a medium stakes encounter
    {
        decider = rand()%4;

        reward = rand()%25 + 10;

        switch(decider)
        {
            case 0:
                eneID = 8;
                eneName = "Tin-foil Golem";
			    maxDamage = 9;
			    eneHP = 14;
			    eneDP = 10;
                eneDPCAP = 20;
			    eneSpeed = 2;
			    eneLuck = 4;
                break;
            case 1:
                eneID = 9;
                eneName = "Giant Evil Levitating Shrimp";
			    maxDamage = 10;
			    eneHP = 12;
			    eneDP = 8;
                eneDPCAP = 20;
			    eneSpeed = 6;
			    eneLuck = 10;
                break;
            case 2:
                eneID = 10;
                eneName = "Moleman";
		        maxDamage = 8;
			    eneHP = 13;
			    eneDP = 4;
                eneDPCAP = 14;
			    eneSpeed = 4;
			    eneLuck = 4;
                break;
            case 3:
                eneID = 11;
                eneName = "Maniacal Skeleton Wizard";
                maxDamage = 9;
                eneHP = 17;
                eneDP = 5;
                eneDPCAP = 15;
                eneSpeed = 5;
                eneLuck = 7;
            default:
                break;
        }
    }
    else if (risk == 7) // spawn The Warlord
    {
        eneID = 12;
        eneName = "The Warlord";
		maxDamage = 20;
        eneHP = 50;
		eneDP = 12;
        eneDPCAP = 99;
	    eneSpeed = 8;
		eneLuck = 6;
    }
}

void TD::entrance(int eneID, string eneName)                 // Prints an introduction to each enemy
{
    braces(4);
    switch(eneID)
    {
        case 1:             // goblin 
            printf("\t\t\t            A small, wretched creature scampers into view. Its eyes glow in the dark and its ears\n\t\t\t            ears twitch. It spots you, then snarls and raises a crudely made dagger!\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 2:             // Dungeon Eagle
            printf("\t\t\t            A large bird rounds the corner, its talons tapping against the stone floor. It notices\n\t\t\t            you and turns its head to observe you with one eye. The bird unfurls its wings and\n\t\t\t            blocks the hall, issuing forth a battlecry!\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 3:             // Zombie
            printf("\t\t\t            You suddenly notice a rotten smell in the dungeon air. A pained groan echoes through\n\t\t\t            the darkness, then again, this time much closer. A living corpse shambles into view,\n\t\t\t            reaching towards you with outstretched arms. Its teeth gnash menacingly, and its\n\t\t\t            fingers twitch with hunger.\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 4:             // Chest-mimicking crab
            printf("\t\t\t            You raise your torch, spotting a promising chest resting against the wall of the\n\t\t\t            dungeon. You approach it and reach for the lid, carefully lifting it open. A claw\n\t\t\t            shoots out from the chest's insides, snapping at your fingers! You manage to pull your\n\t\t\t            hand away in time, unharmed. For now. . .\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 5:             // Dragon
            printf("\t\t\t            A roar echoes through the dark hallways, as something in the darkness races towards\n\t\t\t            you! An imposing red serpent slithers into view, rearing its horned head and spewing\n\t\t\t            fire around the hall!\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 6:             // Ogre
            printf("\t\t\t            You hear heavy footfalls growing steadily closer. A large blue-skinned humanoid clad in\n\t\t\t            furs trudges into view. It holds a massive wooden shield and a club made partially out\n\t\t\t            of a column stolen from somewhere in the dungeon's depths.\n");
            cout << "\n\t\t\t            An [" << eneName << "] has appeared!\n";
            break;
        case 7:             // Living Armour
            printf("\t\t\t            *Clink. Clink. Clink.*\n\t\t\t            A large suit of armor steps out of the darkness. It holds a battered metal shield in\n\t\t\t            one hand and a sword soaked in the blood of countless Travellers in the other. It\n\t\t\t            halts in the center of the hall and silently points the tip of its blade at you,\n\t\t\t            choosing you as its next victim.\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 8:             // Tin Foil Golem
            printf("\t\t\t            You hear a rustling noise as a clump of metal rolls into view. It notices you and stops\n\t\t\t            in its path. It begins to shiver in place. The ball unfurls into a massive sheet,\n\t\t\t            before refolding itself into a humanoid form. It raises its fists, crinkling with each\n\t\t\t            movement.\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 9:             // Giant Evil Levitating Shrimp
            printf("\t\t\t\t            *woom woom woom woom woom*\n\t\t\t            The hum of magic fills the air, growing louder as its source approaches. A large,\n\t\t\t            diabolical crustacean floats out of the darkness and into the light casted by your\n\t\t\t            torch. It waves its various hate-filled antennae, claws, and legs menacingly, all the\n\t\t\t            while telepathically bombarding you with cruel words!\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 10:            // Moleman
            printf("\t\t\t            The floor ahead suddenly shakes, as something from underneath impacts it. A few strikes\n\t\t\t            later, and the tiles shatter and are shoved out of the way by a pair of large hands. A\n\t\t\t            man-sized fuzzy beast emerges from the hole, its nose wiggling. The creature senses you\n\t\t\t            and turns to face you, brandishing a pickaxe menacingly.\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 11:            // Maniacal Skeleton Wizard
            printf("\t\t\t\t            nyeheheheh, nyehahaha, NYEHAHAHAHAHAHAHAA!!!\n\t\t\t            The horrible laughter of an evil creature echos throughout the halls ahead. A skeleton,\n\t\t\t            whose robe-clad bones have turned green from its hatred for the living, shambles\n\t\t\t            confidently into view. It cackles again, raising its hands and shooting sparks and\n\t\t\t            stars from its bony fingertips!\n");
            cout << "\n\t\t\t            A [" << eneName << "] has appeared!\n";
            break;
        case 12:            // The Warlord
            printf("\t\t\t            The air of the dungeon grows hotter as you advance. Ahead you can see a light, a\n\t\t\t            burning fire. It approaches you slowly, the clinking of its armor and thuds of its\n\t\t\t            footsteps echoing as it draws near. With each hand, it reaches into the roaring flame\n\t\t\t            within its chestplate and pulls out a pair of large jagged blades.\n");
            cout << "\n\t\t\t            [" << eneName << "] has appeared! Prepare yourself.\n";
            break;
        default:
            break;
    }
    braces(0);

    proceed();
}

void TD::playerAction(int& playerDP, int &eneDP, int &eneHP, int& cooldown, int eneSpeed, bool& combatOver, int eneID)        // Gets player combat action
{
    char decision;  // player's decision in combat
    int attack;     // how much damage the player will attempt to deal
    int critical;   // maximum luck by stats alone is 11, +1 from the horse, +2 from shadow wizard. Maximum luck is thus 14.
    int DPRaise;    // how much the player's DP will attempt to raise
    
    printf("\n\t\t\t\t       *> What is your action?\n\t\t\t\t       (a) Attack\n\t\t\t\t       (d) Defend\n\t\t\t\t       (s) Use Ability\n\t\t\t\t       (f) Flee\n\t\t\t\t--> ");
    cin >> decision;
    cin.clear();

    inputCorrection(decision);

    if(decision != 'a' && decision != 'd' && decision != 's' && decision != 'f') { decision = 'a'; } // make decision default to attack if the user does not give proper input

    if(decision == 'a')  // attack
    {
        // If Sharpened Dice in possession, roll two dice for attack damage
        if(P1bonus == 7)    { attack = (rand()%6+2) + (rand()%6+2) + (P1might/2); }
        else                { attack = (rand()%6+2) + (P1might/2); }

        critical = (rand()%(15-P1luck)+1);    // 1/15 is the default chance for a critical hit. luck stat increases the default chance by lowering the denominator
        if(critical == 1)
        { 
            attack+=10; // add 10 damage if a successful crit
            printf("\n\t\t\t\t\t       *> A powerful blow!");
        }

        printf("\n\t\t\t\t\t       *> Attack roll: %d", attack);

        if (eneDP < attack)                    // attack has overwhelmed enemy defense
        {
            attack-=eneDP;                   // the enemy's defense stat lowers the attack by an amount
            eneHP-=attack;                      // deal damage
            printf("\tStruck the enemy for %d!\n", attack);
        }
        else                                    // the attack has not pierced defenses. Instead, lower the enemy's defense.
        {
            printf("\n\t\t\t\t\t       *> The enemy's armor has absorbed the blow! Their defense has been lowered!\n");
            eneDP-=attack;
            if(eneDP < 0)  { eneDP = 0; }     // set enemy defense to 0 if it's been pushed past it
        }
     }
     else if(decision == 's')   // use ability
     {
        if(P1abilReady)
        {
            int temp;

            switch (P1abilID)
            {
                case 1:     // Unbreakable defense
                    playerDP = P1DPCAP;
                    printf("\n\t\t\t\t\t       *> You raise your shield and hoarsely utter a spell from ages long past,\n\t\t\t\t       maximizing your defense power.\n");
                    break;
                case 2:     // First-aid
                    if(P1currHP < P1totalHP)
                    {
                        temp = P1totalHP - P1currHP;    // get difference of current HP and full HP
                        if(temp > 20) { temp = 20; }    // if health is for example 40/50, then heal for only 10
                        P1currHP += temp;
                        printf("\n\t\t\t\t\t       *> You focus your phrenic powers upon yourself, closing your wounds.\n");
                    }
                    else            // if health is full, raise DP so the ability isn't wasted
                    {
                        playerDP+=5;
                        printf("\n\t\t\t\t\t       *> You have no need to heal. Instead, you strengthen your defense slightly.\n");
                    }
                    break;
                case 3:     // Illegal Bomb
                    eneHP -= 10;
                    P1currHP -= 5;
                    printf("\n\t\t\t\t\t       *> You wave your hands and pull from the aether an improvised explosive.\n\t\t\t\t       You throw it at the enemy, and the bomb violently explodes, sending\n\t\t\t\t       shrapnel everywhere.\n");
                    break;
                case 4:     // Shimmering skin
                    printf("\n\t\t\t\t\t       *> Your skin shimmers and grows translucent, making it difficult for your\n\t\t\t\t       foe to target you.\n");
                    abilControl = 6;
                    break;
                case 5:     // Skull cracker
                    printf("\n\t\t\t\t\t       *> You issue an ear-splitting roar, momentarily stunning your foe. You\n\t\t\t\t       channel all of your might into your weapon, and bring it down upon\n\t\t\t\t       the enemy with full force.\n");
                    attack = (rand()%6+2) + P1might + (playerDP/2);
                    if(attack > eneDP)
                    {
                        attack = attack - eneDP;
                        if(attack > 0)
                        {
                            eneDP = 0;
                            eneHP-=attack;
                        }
                    }
                    else
                    {
                        eneDP-=attack;
                    }
                    playerDP = 0;
                    break;
                case 6:     // Plead for Mercy
                    printf("\n\t\t\t\t\t       *> With tears in your eyes, you beg your foe for mercy. They do not seem\n\t\t\t\t       to listen.\n");
                    break;
                case 7:     // Refusal of Death
                    printf("\n\t\t\t\t\t       *> You clench your hands and grind your teeth together, focusing your\n\t\t\t\t       malice and strength.\n");
                    printf("\n\t\t\t\t\t       *> Your defense and health equalize.\n");
                    if(playerDP > P1currHP)
                    {
                        P1currHP = playerDP;
                    }
                    else
                    {
                        playerDP = P1currHP;
                    }
                    break;
                case 8:     // Magic Meow Transformation!
                    if(abilControl == 3) // base form to magical girl
                    {
                        printf("\n\t\t\t\t\t       *> You raise your wand in the air, striking an adorable pose. Your armor\n\t\t\t\t       vanishes, replaced by a frilly dress.\n");
                        P1defens-=4;
                        P1luck+=3;
                        P1might+=2;
                        P1currHP+=10;
                        abilControl = 4;
                    }
                    else if(abilControl == 4) // magical form to base form
                    {
                        printf("\n\t\t\t\t\t       *> You wave your wand, dispelling your powers and becoming clad in simple\n\t\t\t\t       leather armor once more.\n");
                        P1luck-=3;
                        P1might-=2;
                        P1defens+=4;
                        abilControl = 3;
                    }
                    else
                    {
                        break;
                    }
                    // Ensure no stats are set to below 0 by transformations
                    if(P1luck <= 0)   { P1luck = 1; }
                    if(P1might <= 0)  { P1might = 1; }
                    if(P1defens <= 0) { P1defens = 1; }
                    break;
                default:
                    break;
            }
            P1abilReady = false;
            cooldown = 20;
        }
        else
        {
            printf("\n\t\t\t\t\t       *> Your ability is not yet ready to use! \n");
        }
     }
     else if(decision == 'f')
     {
        if(eneID == 12)
        {
            printf("\n\t\t\t\t\t       *> You cannot escape this encounter!\n");
        }
        else
        {
            int harm = rand()%4;
            P1currHP-=harm;

            if(eneSpeed > P1speed)
            {
                if(rand()%6==0) // 1/6 chance to flee
                {
                    printf("\n\t\t\t\t\t       *> The enemy will not allow you to flee!\n");
                }
                else
                {
                    printf("\n\t\t\t\t\t       *> You have managed to escape with your life.\n");
                    combatOver = true;
                }
            }
            else
            {
                if(rand()%3==0) // 1/3 chance to flee
                {
                    printf("\n\t\t\t\t\t       *> The enemy will not allow you to flee! \n");
                }
                else
                {
                    printf("\n\t\t\t\t\t       *> You have managed to escape with your life. \n");
                    combatOver = true;
                }
            }
        }
     }
     else               // defend
     {
        if(playerDP < P1DPCAP)        // DP is not at cap and can be raised
        {
            DPRaise = (P1defens/2) + ((rand()%6)+2);   // roll for a number from 2 - 7 for defense

            if(P1bonus == 6)  // Hardened dice in possession, use an additional die for defensive roll
            {    
                DPRaise += ((rand()%6)+2);
            }
        
            int temp = playerDP + DPRaise;   // calculate potential raise in DP
            if(temp > P1DPCAP)
            { 
                temp = P1DPCAP - playerDP;     // If this raise extends beyond the allowed amount, add only what fits within the DP bar
                DPRaise = temp;
            }

            playerDP+=DPRaise;      // increase defense temporarily. Lasts until the encounter ends or until overcome by the foe
            printf("\t\t\t\t\t       *> You have increased your defense by %d!\n", DPRaise);        
        }
        else                    // there is not room for more DP
        {
            printf("\n\t\t\t\t\t       *> Your DP is already at maximum.");
        }
     }
}

void TD::enemyAction(int& playerDP, int maxDamage, int& eneDP, int eneID, int eneDPCAP)     // Gets enemy combat action
{
    int x = rand()%2; // flip a coin. this will determine the enemy's action
    int attack;
    int critical;
    int DPRaise;
     
    if(x == 0)                  // the enemy attacks
    {
        if(abilControl == 6 && (rand()%6 != 0))
        {
            printf("\n\t\t\t\t\t       *> The enemy's attack has missed!\n");
        }
        else
        {
            attack = (rand()%maxDamage + 1);

            if (playerDP < attack)                    // attack has overwhelmed player's defense
            {
                critical = (rand()%(15-P1luck)+1);    // 1/15 is the default chance for a critical hit. luck stat increases the default chance by lowering the denominator
                if(critical == 1)
                {
                    printf("\n\t\t\t\t\t       *> The enemy has landed a devastating strike!\n");
                    attack+=10;
                }   // add 10 damage if a successful crit

                attack-=playerDP;                     // the player's defense stat lowers the attack by an amount
                P1currHP-=attack;                     // deal damage
                printf("\n\t\t\t\t\t       *> The enemy attacks! They have struck you for %d damage!\n", attack);
            }
            else                                    // the attack has not pierced defenses. Instead, lower the players's defense.
            {
                printf("\n\t\t\t\t\t       *> The enemy attacks, but your defenses hold strong!\n\t\t\t\t\t       *> Your defense has been worn down by %d!\n", attack);
                playerDP-=attack;
                if(playerDP < 0)  { playerDP = 0; }     // set player defense to 0 if it's been pushed past it
            }
        }
    }
    else                        // the enemy defends
    {
        if(eneDP < eneDPCAP)
        {
            if(eneID < 5)                                           { DPRaise = rand()%5+1; }      // low-stakes enemies shouldn't get very much defense on their rolls
            else if((eneID >= 5 && eneID < 8) || eneID == 12)       { DPRaise = rand()%6+2; }      // high-stakes enemies should get a reasonable amount of defense every roll
            else                                                    { DPRaise = rand()%6+1; }      // medium-stakes enemy defense should be regenerated somewhere in between the two

            int temp = eneDP + DPRaise;   // calculate potential raise in DP
            if(temp > eneDPCAP)
            { 
                temp = eneDPCAP - eneDP;     // If this raise extends beyond the allowed amount, add only what fits in DP
                DPRaise = temp;
            }
        
            eneDP+=DPRaise;    // add to defenses to try to survive long enough to kill the player
            printf("\n\t\t\t\t\t       *> The enemy has raised their defense by %d!\n", DPRaise);
        }
        else
        {
            printf("\n\t\t\t\t\t       *> The enemy cannot raise their DP any higher!\n");
        }
    }
}

void TD::shop()                        // Main merchant function
{
    char shopMenuChoice;
    bool finished = false;

    braces(2);
    printf("\n\t\t\t\t       M> \"Hello Traveller! Welcome to my shop.\"\n");
    
    // Keep menu open until the player leaves (option C)
    while(!finished)
    {
        printCharacter();

        printf("\n\t\t\t\t       (a) -> buy\n\t\t\t\t       (b) -> speak");
        printf("\n\t\t\t\t       (c) -> leave\n\t\t\t\t         --> ");
        cin >> shopMenuChoice;

        inputCorrection(shopMenuChoice);

        switch(shopMenuChoice)  // determine the player's desired choice
        {
            case 'a':           // let player buy something
                shopItemList();
                break;
            case 'b':           // let player talk
                shopTalk();
                break;
            case 'c':           // let player leave the merchant
                printf("\n\t\t\t\t       M> \"Goodbye, Traveller!\"\n");
                finished = true;
                break;
            default:            // player choice doesn't correspond to any action
                printf("\n\t\t\t\t       *> You cannot perform this action.\n");
                break;
        }
    }
    braces(0);
}

void TD::shopItemList()                // See what the merchant has for sale
{
    char shopChoice;
    int reward;

    // show the player each item, how much it costs, and a description of it given by the merchant

    braces(5);
    printf("\n\t\t\t\t       (a) Heal (full health) {30 coins}\n\t\t\t\t       \tM> \"I know a thing or two about medicine. I can fix you right up.\"\n\n");
    if(!hardenedDieBought)  { printf("\n\t\t\t\t       (b) Hardened Dice (adds an extra roll to defense rolls) (replaces artifact) {70 coins}\n\t\t\t\t       \tM> \"It's not cheating, its a survival tactic.\"\n\n"); }
    if(!sharpenedDieBought) { printf("\n\t\t\t\t       (c) Sharpened Dice (adds an extra roll to attack rolls) (replaces artifact) {80 coins}\n\t\t\t\t       \tM> \"If any paladins ask, you didn't get this from me.\"\n\n"); }
    printf("\n\t\t\t\t       (d) Shield Potion (+5 to DP permanently) {40 coins}\n\t\t\t\t       \tM> \"Warriors from many different lands drink this very thing during royal battles.\"\n\n");
    if(ticketCounter > 0) { printf("\n\t\t\t\t       (e) Lottery ticket (winning ticket is 200 coins) {10 coins}\n\t\t\t\t       \tM> \"All the proceeds go to the orphanage in Ocharist.\"\n\n"); }
            // 1/50 chance for 200 coins. Luck can subtract from the 50)
    printf("\n\t\t\t\t       (f) A White Monster (+1 speed permanently) {25 coins}\n\t\t\t\t       \tM> \"I heard if you drink two of these, they can create a third.\"\n\n");
    printf("\n\t\t\t\t       (g) Ice Cream (+5 HP)  {10 coins}\n\t\t\t\t       \tM> \"A foreign delicacy.\"\n\n");
    printf("\n\t\t\t\t       (h) Apple Toast (+10 HP) {18 coins}\n\t\t\t\t       \tM> \"I heard a bee made this. I don't know how, though.\"\n\n");
    printf("\n\t\t\t\t       (i) (1) Hint for the Puzzlemaster's riddles. {1000 coins}\n\t\t\t\t       \tM> \"Yes, I'm serious about the price. No, I won't give you a discount.\"\n\n");
    printf("\n\t\t\t\t       (x) Cancel\n");
    braces(5);
    printf("\t\t\t\t       --> ");
    cin >> shopChoice;

    inputCorrection(shopChoice);

    // calculate if player can afford their selection, and give it to them if they can
    switch (shopChoice)
    {
        case 'a':
            if(gold >= 30)
            {
                P1currHP = P1totalHP;
                gold-=30;
                printf("\t\t\t\t       *> Your health has been completely restored.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break;
        case 'b':
            if(gold >= 70 && !hardenedDieBought)
            {
                if(P1bonus == 0)
                {
                    printf("\t\t\t\t       *> You have received the [Hardened Dice].\n");
                }
                else
                {
                    printf("\t\t\t\t       *> You have traded your artifact for the [Hardened Dice].\n");
                }
                shopDice(P1bonus, 6);       // swap bonus and artifact for new one
                gold-=70;
                hardenedDieBought = true;   // set to true to remove it from the shop's inventory
            }
            else if(hardenedDieBought)
            {
                printf("\t\t\t\t       *> Out of stock.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break; 
        case 'c':
            if(gold >= 80 && !sharpenedDieBought)
            {
                if(P1bonus == 0)
                {
                    printf("\t\t\t\t       *> You have received the [Sharpened Dice].\n");
                }
                else
                {
                    printf("\t\t\t\t       *> You have traded your artifact for the [Sharpened Dice].\n");
                }
                shopDice(P1bonus, 7);        // swap bonus and artifact for new one
                gold-=80;
                sharpenedDieBought = true;   // set to true to remove it from the shop's inventory
            }
            else if(sharpenedDieBought)
            {
                printf("\t\t\t\t       *> Out of stock.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break;
        case 'd':
            if(gold >= 40)
            {
                P1DPCAP+=5;
                gold-=40;
                printf("\t\t\t\t       *> You have acquired the Shield Potion. It tastes weird.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break;
        case 'e':
            if(gold >= 10 && ticketCounter > 0)
            {
                reward = rand()%(50 - P1luck);
                if(reward == 1) { printf("\n\t\t\t\t       *> Winner! 200 gold has been transmitted to your National Kingdoms United Bank Account.\n"); gold+=200; }
                else { printf("\t\t\t\t       *> Not a winner. Better luck next time.\n"); }
                
                gold-=10;
                ticketCounter--;
            }
            else if(ticketCounter <= 0)
            {
                printf("\t\t\t\t       *> The travelling merchant slaps your hand away from the container of tickets and wags his finger.\n\t\t\t\t       M> \"Nuh-uh-uh. I recognize an addict when I see one. You've had enough.\"\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this. A desperate shame.\n");
            }
            break;
        case 'f':
            if(gold >= 25)
            {
                P1speed+=1;
                gold-=25;
                printf("\t\t\t\t       *> You have acquired the White Monster.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break;
        case 'g':
            if(gold >= 10)
            {
                P1currHP+=5;
                gold-=10;
                printf("\t\t\t\t       *> You have eaten the Ice Cream. It is delicious.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this. A soul-crushing travesty.\n");
            }
            break;
        case 'h':
            if(gold >= 18)
            {
                P1currHP+=10;
                gold-=18;
                printf("\t\t\t\t       *> You have eaten the Apple Toast.\n");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this.\n");
            }
            break;
        case 'i':
            if(gold >= 1000)
            {
                printf("\n\t\t\t\t       M> \"The answer to one of the door's riddles.... is Cucumber.\"");
            }
            else
            {
                printf("\t\t\t\t       *> You do not have enough gold for this. Surely the merchant cannot be serious.\n");
            }
            break;
        case 'x':
            printf("\t\t\t\t       M> \"Nothing catches your eye? Very well. . .\"\n");
            break;
        default:
            printf("\t\t\t\t       *> You cannot perform this action.\n");
            break;
    }
}

void TD::shopDice(int &P1bonus, int diceBonus)          // Purchasing function specifically for the two dice items
{
    switch(P1bonus)
    {
        case 0: // no bonus, so just give the dice
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 1: // undo White Granite Elephant, +2 might -2 speed 
            P1might-=2;
            P1speed+=2;
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 2: // undo Poulaines of L'Bron +2 speed, +3 defense,
            P1speed-=2;
            P1defens-=3;
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 3: // undo Palm-Sized Horse +1 speed, +1 luck, +1 might, -3 defense
            P1speed-=1;
            P1luck-=1;
            P1might-=1;
            P1defens+=3;
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 4: // undo Blackened Bone +3 might, -2 health
            P1might-=3;
            P1health+=2;
            P1totalHP = P1health * 5;       // adjust player health
            P1currHP = P1totalHP;    // ensure no overheal
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 5: // undo effigy of Labu, +2 health
            P1health-=2;
            P1totalHP = P1health * 5;       // adjust player health
            P1currHP = P1totalHP;    // ensure no overheal
            if(diceBonus == 6)
            {
                P1artifact = "Hardened Dice";
                P1bonus = 6;
            }
            else
            {
                P1artifact = "Sharpened Dice";
                P1bonus = 7;
            }
            break;
        case 6: // undo hardened dice
            P1artifact = "Sharpened Dice";
            P1bonus = 7;
            break;
        case 7: // undo sharpened dice
            P1artifact = "Hardened Dice";
            P1bonus = 6;
            break;
        default:
            break;
    }
}

void TD::shopTalk()                    // Speak to the merchant, use random text depending on the day
{
    int x = rand()%4;

    if(days == 2)
    {
        x = rand()%5;

        switch(x)
        {
            case 0:
                printf("\n\t\t\t\t       M> \"Are you questing to vanquish The Warlord? That god is rather young, yet still, a god\n\t\t\t\t       is a god. I won't call you foolish, but it is a bit foolish to challenge the ways\n\t\t\t\t       of nature.\"\n");
                break;
            case 1:
                printf("\n\t\t\t\t       M> \"Browse my wares Traveller. Purchase my items.\"\n");
                break;
            case 2:
                printf("\n\t\t\t\t       M> \"I hope you aren't a cheapskate like the last Traveller who passed through my shop.\n\t\t\t\t       He died, y'know. Cause he didnt buy anything from my shop.\"\n");
                break;
            case 3:
                printf("\n\t\t\t\t       M> \"Your line of work is rather dangerous, you know. Have you considered getting life\n\t\t\t\t       insurance?\"\n");
                break;
            case 4:
                printf("\n\t\t\t\t       M> \"A few days ahead lies the ancient puzzle chamber! Are you capable of solving it?\n\t\t\t\t       I could sell you a hint, for only 1000 gold. . .\"\n");
                break;
            default:
                break;
        }
    }
    else if(days == 6)
    {
        switch(x)
        {
            case 0:
                printf("\n\t\t\t\t       M> \"Please Traveller, buy something. I really need this, my mother is kind of shackless.\"\n");
                break;
            case 1:
                printf("\n\t\t\t\t       M> \"Browse my wares Traveller. Purchase my items.\"\n");
                break;
            case 2:
                printf("\n\t\t\t\t       M> \"You sure ask a lot of questions. What do you want, my deepest secrets? A discount?\n\t\t\t\t       A kiss? Too bad. You aren't getting any of those.\"\n"); 
                break;
            case 3:
                printf("\n\t\t\t\t       M> \"Your line of work is rather dangerous, you know. Have you considered getting life\n\t\t\t\t       insurance?\"\n");
                break;
            default:
                break;
        }
    }
    else
    {
        switch(x)
        {
            case 0:
                printf("\n\t\t\t\t       M> \"I must admit, I didn't think you'd make it this far. I suppose I owe you an apology.\n\t\t\t\t       If anyone can save the world, it surely is you, Traveller.\"\n");
                break;
            case 1:
                printf("\n\t\t\t\t       M> \"Browse my wares Traveller. Purchase my items.\"\n");
                break;
            case 2:
                printf("\n\t\t\t\t       M> \"No, I'm not going to give you a discount. Just because the world is ending doesn't mean\n\t\t\t\t       I'm going to start running a charity. And you aren't getting a discount even if you defeat The Warlord,\n\t\t\t\t       so don't get any ideas.\"\n"); 
                break;
            case 3:
                printf("\n\t\t\t\t       M> \"Your line of work is rather dangerous, you know. Have you considered getting life\n\t\t\t\t       insurance?\"\n");
                break;
            default:
                break;
        }
    }
}

void TD::puzzleMain()                  // Main puzzle function, introduces the challenge and what is at stake
{
    int errors = 0;             // 3 errors and the puzzlemaster kills the player

    braces(3);
    printf("\t\t\t             You reach the end of a hall. The wall in front of you has a large shiny metal barrier\n\t\t\t             sitting between three pairs of braziers. The braziers spark to life with green fire,\n\t\t\t             illuminating the chamber.\n");
    printf("\t\t\t             The metal barrier shimmers and waves spread across it like the surface of water. The\n\t\t\t             metal warps into a large chrome face that observes you inquisitively.\n");
    printf("\n\t\t\t             P> \"Halt, Traveller. To proceed, you must solve my three puzzles. Fail to answer them,\n\t\t\t             and your journey shall come to a swift end. Notify me when you are ready, and we shall\n\t\t\t             begin.\"\n");
    
    proceed();

    printf("\n\t\t\t             P> \"Very well. We shall begin.\"\n\n\t\t\t             The face shrinks back into the liquid metal. The wall begins to shimmer again, and the\n\t\t\t             first challenge emerges.\n");
    braces(5);
    puzzle1(errors);    // present the first puzzle to the player
    proceed();

    braces(5);
    puzzle2(errors);    // present the second puzzle to the player
    proceed();

    braces(5);
    puzzle3(errors);    // present the third puzzle to the player

    braces(5);
    switch(errors)      // determine the player's fate based on their errors
    {
        case 0: // nothing is wrong, reward the player
            printf("\n\t\t\t             The head nods thoughtfully.\n");
            printf("\n\t\t\t             P> \"Excellent work, Traveller. You are most wise. This wisdom shall be rewarded\n\t\t\t             appropriately.\"\n");
            printf("\n\t\t\t             The head opens its mouth wide, spewing forth a fountain of gold coins. It shrinks\n\t\t\t             back into the liquid metal. The entire wall lifts away, allowing you to proceed.\n");
            gold+=100;
            totalGold+=100;
            break;
        case 3: // everything is wrong, the player is executed
            printf("\n\t\t\t             The door shakes its head solemnly\n");
            printf("\n\t\t\t             P> \"I am afraid I cannot allow one who lacks wisdom to proceed further. Your journey\n\t\t\t             ends here, Traveller. I apologize for the inconvenience.\"\n");
            printf("\n\t\t\t             The chamber shudders for a moment, causing dust to rain down. The eyes of the face\n\t\t\t             flash with green light, and you are engulfed in the same fire from the braziers.");
            printf("\n\t\t\t             Despite attempts to extinguish the flame, it burns your body into a pile of ash. You\n\t\t\t              perish before the metal door.\n");
            isJourneyOver = true;
            break;
        default: // a few wrong, the player is allowed to pass without reward or punishment
            printf("\n\t\t\t             The head furrows its brow, deep in thought\n");
            printf("\n\t\t\t             P> \"Some of your answers were rather... peculiar. However, you still passed the trial.\n\t\t\t             You may proceed.\"\n");
            printf("\n\t\t\t             The face merges with the metal of the door again. The entire wall slides upwards,\n\t\t\t             allowing you to pass.\n");
            break;
    }
    proceed();
    braces(0);
}

void TD::puzzle1(int& errors)                 // First puzzle function, a randomly selected maze
{
    char answer;

    int mazePicker = rand()%3;

    printf("\n\t\t\t\t\t         P> \"From which point can you exit the maze?\"\n\n");

    switch(mazePicker)      // Pick a random maze and its correction option, then compare to see if player's guess is correct
    {
        case 0:
            printf("\t\t\t\t\t       +-+-----+-+---+-------+--[YOU]--+-+-----+---------+\n");
            printf("\t\t\t\t\t       C |     | |   |       |         | |     |         |\n");
            printf("\t\t\t\t\t       | +-- | | | | | +-- | | +---+-- | | +-- | +-----+ |\n");
            printf("\t\t\t\t\t       |     | |   |   |   |   |   |   | | |   | |     | |\n");
            printf("\t\t\t\t\t       +-----+ +---+-+-+ +-+---+ +-+ +-+ | | --+ | +-+ | |\n");
            printf("\t\t\t\t\t       |     |       |   |       |   |     |     | | |   |\n");
            printf("\t\t\t\t\t       +---- +-----+ | +-+ +-+ --+ +-+ +---+-+ +-+ | +-+ |\n");
            printf("\t\t\t\t\t       |           |   |   | |   | |   |     | |   |   | |\n");
            printf("\t\t\t\t\t       | +------ +-+---+ +-+ +-+ | +-+-+ +-+ | | --+ --+ |\n");
            printf("\t\t\t\t\t       | |       |     | |     | |   |   | | | |   |     |\n");
            printf("\t\t\t\t\t       | +-----+-+ | | | +-- +-+ +-+ | +-+ | +-+-+ +-----+\n");
            printf("\t\t\t\t\t       | |     |   | | |     |     | | |   | |   | B     |\n");
            printf("\t\t\t\t\t       | | --+ | +-+ | +---+ | ----+ | +-+ | | | +---+ | |\n");
            printf("\t\t\t\t\t       | |   |   |   | |   | |       |   | |   |     | | |\n");
            printf("\t\t\t\t\t       | +-+ +-+-+ +-+ | | | +-+-----+-- | +---+---+ +-+ |\n");
            printf("\t\t\t\t\t       |   |   |   |     | |   |         | |       |     |\n");
            printf("\t\t\t\t\t       | | | +-+ | +---+-+-+-+ | +-- +---+ | | ----+---+ |\n");
            printf("\t\t\t\t\t       | | | |   | |   |     | | |   |   |   |     |   | |\n");
            printf("\t\t\t\t\t       | | | | --+-+ | | --+ | +-+ +-+ --+ --+---+-| | | |\n");
            printf("\t\t\t\t\t       | |   |       |     |       |             |   |   |\n");
            printf("\t\t\t\t\t       +-+---+-------+-----+--- A -+-------------+---+---+\n");

            printf("\n\t\t\t\t\t       (a) A\n\t\t\t\t\t       (b) B\n\t\t\t\t\t       (c) C\n\t\t\t\t\t       --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer == 'a')
            {
                printf("\n\t\t\t             The face emerges from the wall again, and nods approvingly. It vanishes again,\n\t\t\t             shifting to the next puzzle.\n");
            }
            else
            {
                printf("\n\t\t\t             One of the pairs of braziers extinguishes themselves. You get an ominous feeling.\n");
                errors++;
            }
            break;
        case 1:
            printf("\t\t\t                                   +---+-|B|-+-------+-------+-+\n");
            printf("\t\t\t                                   |   |     |       |       | |\n");
            printf("\t\t\t                                   +-+ | +-- | | +---+ +-- | | |\n");
            printf("\t\t\t                                   | |   |   | | |     |   | | |\n");
            printf("\t\t\t                                   | +---+-+-+ | | +---+ --+ | |\n");
            printf("\t\t\t                                   |     | |   |   |   |   |   |\n");
            printf("\t\t\t       +-+-----------+-----+-------+ +-- | +---+ +-+ | +-  +-- +-----------------+---+---+-+\n");
            printf("\t\t\t       | |           |     |         |   |     | |   |     |   |                 |   |   | |\n");
            printf("\t\t\t       | | ----+-- | | --+ | | ----+-+-+ +-+-+ | | +-+-----+ --+---+ +-----+ --+ | | | | | |\n");
            printf("\t\t\t       |       |   | |   |   |     |   |   |A| | | |           |   | |     |   | | |   | | |\n");
            printf("\t\t\t       | +-+---+ +-+-+-+ +-+-+-+-+ | | +-- | | | | | --+---+-- | | | | +-+ +-- | | +---+ | |\n");
            printf("\t\t\t     YOU | |     |     |   |   | |   | |   | | | | |   |   |     | | | | | |   |   |   |   C\n");
            printf("\t\t\t       | | | ----+ | --+-- | | | +-+-+ | --+ | | | +---+ | +-+---+ +-+ | | | +-+---+ --+-- |\n");
            printf("\t\t\t       |   |       |         |     |   |     | | |       |   |         |     |         |   |\n");
            printf("\t\t\t       +---+-------+---------+-----+ --+-----+ | +-------+-+ +-+-------+-----+-----|E|-----+\n");
            printf("\t\t\t                                   |   |       |         |D|   |\n");
            printf("\t\t\t                                   | | | +---+-+---+---+ | +-+ |\n");
            printf("\t\t\t                                   | |   |   |     |   |     | |\n");
            printf("\t\t\t                                   | +---+ | +-- | | | +-----+ |\n");
            printf("\t\t\t                                   |       |     |   |         |\n");
            printf("\t\t\t                                   +-------+-----+---+---------+\n");

            printf("\n\t\t\t\t\t       (a) A\n\t\t\t\t\t       (b) B\n\t\t\t\t\t       (c) C\n\t\t\t\t\t       (d) D\n\t\t\t\t\t       (e) E\n\t\t\t\t\t       --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer == 'c')
            {
                printf("\n\t\t\t             The face emerges from the wall again, and nods approvingly. It vanishes again,\n\t\t\t             shifting to the next puzzle.\n");
            }
            else
            {
                printf("\n\t\t\t             One of the pairs of braziers extinguishes themselves. You get an ominous feeling.\n");
                errors++;
            }
            break;
        case 2:
            printf("\t\t\t\t       +-+-------------+------------\\YOU/+---+-+-----------+-------+\n");
            printf("\t\t\t\t       | |             |             | | |   | |           |       |\n");
            printf("\t\t\t\t       | +---------- +-+ +-------+ --+ | | | | | +---+-- | | --+ | |\n");
            printf("\t\t\t\t       | |           |   |       |     | | |     |   |   |     | | |\n");
            printf("\t\t\t\t       | +-+-+-+-- | | +-+ ------+-- | | +-+-----+-+ +-- +-+ --+ +-+\n");
            printf("\t\t\t\t       |   | | |   | | |             | |   |     | |     | |   | | |\n");
            printf("\t\t\t\t       | | | | +---+ | +-- | | | | --+ | --+-- --+ +---+-+ | +-+ | |\n");
            printf("\t\t\t\t       | |   | |     | |   | | | |   |           | |   |   | | |   |\n");
            printf("\t\t\t\t       +-+ --+ | --+ | | +-+-+-+-+---+---------+ | | | | | +-+ | --+\n");
            printf("\t\t\t\t       |       |   | |D| | |  =||-=[<O>]=-||=  |     | | |   |     |\n");
            printf("\t\t\t\t       | +-- | | | +-+-+ | |  |/ ___   ___ \\|  | +---+-+ +-+ +-+-- |\n");
            printf("\t\t\t\t       | |   | | | | |     |  ( ` _ ' | _ ` )  | |    A|   |   |   |\n");
            printf("\t\t\t\t       | +---+-+ +-+ | ----+   |    \\_/    |   | | +---+ --+-- +-- |\n");
            printf("\t\t\t\t       | |                 |  ,\\   _,. _   /.  | | |       |   |   |\n");
            printf("\t\t\t\t       | +-+-+ | | | +-- --+  /.\\ `  -  ` /.\\  | | | ------+-+ | +-+\n");
            printf("\t\t\t\t       C | | | | | | |     | ~  / \\ /|\\ / \\  ~ |   |         |   | |\n");
            printf("\t\t\t\t       +-+ | | +-+-+ +-+-- +---------+-----+---+ | | +-- --+-+ --+ |\n");
            printf("\t\t\t\t       |       | |     |             |     |   | | | |     | |   | |\n");
            printf("\t\t\t\t       +-- --+ | +---+-+ | --+-- --+-+-+-- | | +-+ +-+-+-+-+ | +-+ |\n");
            printf("\t\t\t\t       |     | |     |   |   |     |   |     |   | | | | |     |   |\n");
            printf("\t\t\t\t       +-- | +-+ --+ | +-+ --+-- --+-+ | ----+-+ +-+ | | +-- | +-+ |\n");
            printf("\t\t\t\t       |   | | |   |   | |   |       |         |         |   |   | |\n");
            printf("\t\t\t\t       | | | | +-- | | | +-- | --+ --+---------+ | +---- | | +-- | |\n");
            printf("\t\t\t\t       | | |   |   | | |     |   |               | |     | | |     |\n");
            printf("\t\t\t\t       +-+-+---+---+-+-+-----+---+---|B|---------+-+-----+-+-+--|E|+\n");

            printf("\n\t\t\t\t\t       (a) A\n\t\t\t\t\t       (b) B\n\t\t\t\t\t       (c) C\n\t\t\t\t\t       (d) D\n\t\t\t\t\t       (e) E\n\t\t\t\t\t       --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer == 'b')
            {
                printf("\n\t\t\t             The face emerges from the wall again, and nods approvingly. It vanishes again,\n\t\t\t             shifting to the next puzzle.\n");
            }
            else    // Issue a warning to the player about an incorrect guess
            {
                printf("\n\t\t\t             One of the pairs of braziers extinguishes themselves. You get an ominous feeling.\n");
                errors++;
            }
            break;
        default:
            break;
     }
}

void TD::puzzle2(int &errors)                 // Second puzzle function, a randomly selected riddle
{
    int riddlePicker = rand()%3;
    int temp = errors;
    char answer;

    printf("\n\t\t\t             P> \"For your next puzzle, I present to you a riddle.\"\n");

    switch(riddlePicker)    // Like with the mazes, select a random riddle and correct answer, then see if the player's guess is correct
    {
        case 0:
            // first riddle
            printf("\n\t\t\t             P> \"What is at the end of every 'rainbow'?\"\n");
            printf("\n\t\t\t             (a) Treasure.");
            printf("\n\t\t\t             (b) A small man in green.");
            printf("\n\t\t\t             (c) The letter W.");
            printf("\n\t\t\t               --> ");
            cin >> answer;
            
            inputCorrection(answer);
            
            if(answer != 'c')   { errors++; }
            break;
        case 1:
            // second riddle
            printf("\n\t\t\t             P> \"When forced from my home, I begin to grow eyes. However, no matter how many I\n\t\t\t             grow, I cannot see the face of my captors.\"\n");
            printf("\n\t\t\t             (a) A blind goblin.");
            printf("\n\t\t\t             (b) A potato.");
            printf("\n\t\t\t             (c) A prisoner of war.");
            printf("\n\t\t\t               --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer != 'b')   { errors++; }
            break;
        case 2:
            // third riddle
            printf("\n\t\t\t             P> \"I am an odd number. When one letter is removed from my name, I become 'even'.\n\t\t\t             Who am I?\"\n");
            printf("\n\t\t\t             (a) Three");
            printf("\n\t\t\t             (b) Eight");
            printf("\n\t\t\t             (c) Seven");
            printf("\n\t\t\t               --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer != 'c')   { errors++; }
            break;
        default:        // Default case should never occur, but if it does, the door has decided to skip the riddle portion
            printf("\n\t\t\t             P> \"Hmmm... I seem to be having trouble deciding upon a riddle. I apologize. I\n\t\t\t             shall give you this one for free.\"");
            break;
    }

    if (temp != errors) // Issue a warning to the player about an incorrect guess
    {
        printf("\n\n\t\t\t             A pair of braziers extinguishes. You begin to feel a bit anxious.\n");
    }


}

void TD::puzzle3(int &errors)                 // Third puzzle function, a Zebra puzzle with a randomly selected question
{
    char answer;
    int questionPicker = rand()%3;  // pick between 3 questions, but keep the puzzle the same for simplicity

    printf("\n\t\t\t             P> \"I suggest for this next riddle you perhaps use a bit of parchment to solve.\n\t\t\t             Your life may depend upon it.\"\n");\

    printf("\n\t\t\t   |>=====<?>=====+======<?>======+======<?>======+======<?>=======+========<?>========+=======<?>=======<|");
    printf("\n\t\t\t   |    SHIELDS   |    ANIMALS    |     COLORS    |     RACES      |      CASTLES      |    POSITIONS     |");
    printf("\n\t\t\t   |     Round    |     Eagle     |     Purple    |     Human      |   Castle Jabur    |  Rightmost Hill  |");
    printf("\n\t\t\t   |    Pavise    |     Lion      |     Blue      |      Elf       | Highslope Fortress|   Leftmost Hill  |");
    printf("\n\t\t\t   |     Kite     |     Bull      |     Green     |  Neanderthal   |  Cloudhaven Keep  |    Center Hill   |");
    printf("\n\t\t\t   |    Buckler   |     Shark     |      Red      |    Naledi      |   Igdslow Palace  | Center Left Hill |");
    printf("\n\t\t\t   |    Heater    |    Unicorn    |      Gold     |     Gnome      |   Castle Pance    | Center Right Hill|");
    printf("\n\t\t\t   |>=====<?>=====+======<?>======+======<?>======+======<?>=======+========<?>========+=======<?>=======<|\n");

    printf("\n\t\t\t             1. There are five castles and five knights, one from each castle. Each knight bears\n\t\t\t             their unique coat-of-arms on a unique type of shield. Each coat-of-arms consists of");
    printf("\n\t\t\t             exactly one color and one animal. No coat-of-arms share any animal or color with\n\t\t\t             another. Each castle occupies only one hill.");
    printf("\n\t\t\t             2. The Neanderthal Knight is from the Fortress with the Red Crest.");
    printf("\n\t\t\t             3. The Naledi Knight has the Unicorn Crest.");
    printf("\n\t\t\t             4. The knight of the Green crested Fortress bears the Round Shield.");
    printf("\n\t\t\t             5. The Elf Knight has the Pavise Shield.");
    printf("\n\t\t\t             6. The Fortress with the Blue coat-of-arms is to the direct Left of the Fortress\n\t\t\t             with the Green coat-of-arms.");
    printf("\n\t\t\t             7. Cloudhaven Keep has an Eagle on its coat-of-arms.");
    printf("\n\t\t\t             8. Castle Jabur has a purple coat-of-arms.");
    printf("\n\t\t\t             9. The knight of the Middle Fortress has a Heater shield.");
    printf("\n\t\t\t             10. The Human Knight is from the Leftmost castle.");
    printf("\n\t\t\t             11. Highslope Fortress is located next to the castle with the Purple coat-of-arms.");
    printf("\n\t\t\t             12. Castle Jabur is next to the fortress with the Lion coat-of-arms.");
    printf("\n\t\t\t             13. The Shield of the knight of Idgslow Palace is the Buckler.");
    printf("\n\t\t\t             14. The Gnome Knight is from Castle Pance.");
    printf("\n\t\t\t             15. The Human's Fortress is to the left of the Fortress whose knight has a\n\t\t\t             Gold coat-of-arms.");
    printf("\n\t\t\t             16. The Fortress with the Green coat-of-arms does not neighbor the Fortress\n\t\t\t             with an Eagle coat-of-arms.\n");

    printf("\n\t\t\t             P> \"Now with this information, I ask you: ");
    switch(questionPicker)
    {
        case 0:
            printf("Which knight bears the kite shield?\"\n");
            printf("\n\t\t\t             (a) The Neanderthal");
            printf("\n\t\t\t             (b) The Elf");
            printf("\n\t\t\t             (c) The Naledi");
            printf("\n\t\t\t             (d) The Human");
            printf("\n\t\t\t             (e) The Gnome");
            printf("\n\t\t\t               --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer != 'd')   // Issue a warning to the player about an incorrect guess
            { 
                printf("\n\n\t\t\t             A set of braziers extinguishes itself. The room grows darker.");
                errors++;
            }
            break;
        case 1:
            printf("Which Fortress bears the Shark upon its Coat-of-Arms?\"\n");
            printf("\n\t\t\t             (a) Castle Pance");
            printf("\n\t\t\t             (b) Castle Jabur");
            printf("\n\t\t\t             (c) Cloudhaven Keep");
            printf("\n\t\t\t             (d) Idgslow Palace");
            printf("\n\t\t\t             (e) Highslope Fortress");
            printf("\n\t\t\t               --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer != 'a')   // Issue a warning to the player about an incorrect guess
            { 
                printf("\n\n\t\t\t             A set of braziers extinguishes itself. The room grows darker.");
                errors++;
            }
            break;
        case 2:
            printf("Upon which hill does the Naledi Knight's Fortress rest?\"\n");
            printf("\n\t\t\t             (a) The far left hill");
            printf("\n\t\t\t             (b) The middle left hill");
            printf("\n\t\t\t             (c) The central hill");
            printf("\n\t\t\t             (d) The middle right hill");
            printf("\n\t\t\t             (e) The far right hill");
            printf("\n\t\t\t               --> ");
            cin >> answer;

            inputCorrection(answer);

            if(answer != 'd')   // Issue a warning to the player about an incorrect guess
            { 
                printf("\n\n\t\t\t             A set of braziers extinguishes itself. The room grows darker.");
                errors++;
            }
            break;
        default:
            break;
    }
}