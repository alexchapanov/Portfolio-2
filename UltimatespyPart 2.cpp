
#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

enum GuardType
{
    NORMAL,
    PATROL
};

struct Guard
{
    int row;
    int col;
    char direction;
    GuardType type;
};

struct Door
{
    int row;
    int col;
    int group;
    bool open;
};

struct FloorSwitch
{
    int row;
    int col;
    int group;
};

string ToLower(string text)
{
    for (char& c : text)
        c = tolower(c);

    return text;
}

bool IsGuard(char c)
{
    return c == '<' || c == '>' || c == '^' || c == 'v';
}

bool IsBlocked(char tile)
{
    return tile == '#' || tile == 'D';
}

bool BlocksVision(char tile)
{
    return tile == '#' || tile == 'D';
}

bool OnSwitch(int row,
    int col,
    const vector<FloorSwitch>& switches,
    int& group)
{
    for (const FloorSwitch& s : switches)
    {
        if (s.row == row && s.col == col)
        {
            group = s.group;
            return true;
        }
    }

    return false;
}

void DisplayLevel(const vector<string>& level)
{
    for (const string& row : level)
        cout << row << endl;
}

void UpdateDoors(vector<string>& level,
    const vector<Door>& doors)
{
    for (const Door& d : doors)
    {
        if (d.open)
            level[d.row][d.col] = 'O';
        else
            level[d.row][d.col] = 'D';
    }
}

void UpdateSwitches(vector<string>& level,
    const vector<FloorSwitch>& switches)
{
    for (const FloorSwitch& s : switches)
    {
        if (level[s.row][s.col] == ' ')
        {
            level[s.row][s.col] = char('0' + s.group);
        }
    }
}

void RestoreTile(vector<string>& level,
    int row,
    int col,
    const vector<FloorSwitch>& switches,
    const vector<Door>& doors)
{
    // Restore a switch if one is here
    for (const FloorSwitch& s : switches)
    {
        if (s.row == row && s.col == col)
        {
            level[row][col] = char('0' + s.group);
            return;
        }
    }

    // Restore a door if one is here
    for (const Door& d : doors)
    {
        if (d.row == row && d.col == col)
        {
            level[row][col] = d.open ? 'O' : 'D';
            return;
        }
    }

    // Otherwise it's just empty floor
    level[row][col] = ' ';
}

void UpdateGuards(vector<string>& level,
    const vector<Guard>& guards)
{
    for (const Guard& g : guards)
    {
        level[g.row][g.col] = g.direction;
    }
}

void ToggleDoors(vector<string>& level,
    vector<Door>& doors,
    int group)
{
    for (Door& d : doors)
    {
        if (d.group != group)
            continue;

        d.open = !d.open;

        if (d.open)
            level[d.row][d.col] = 'O';
        else
            level[d.row][d.col] = 'D';
    }
}

void FindPlayer(const vector<string>& level, int& row, int& col)
{
    for (int r = 0; r < level.size(); r++)
    {
        for (int c = 0; c < level[r].size(); c++)
        {
            if (level[r][c] == '@')
            {
                row = r;
                col = c;
                return;
            }
        }
    }
}

vector<Guard> FindGuards(const vector<string>& level,
    const vector<pair<int, int>>& patrolGuards)
{
    vector<Guard> guards;

    for (int r = 0; r < level.size(); r++)
    {
        for (int c = 0; c < level[r].size(); c++)
        {
            if (IsGuard(level[r][c]))
            {
                Guard g;

                g.row = r;
                g.col = c;
                g.direction = level[r][c];
                g.type = NORMAL;

                for (const auto& p : patrolGuards)
                {
                    if (p.first == r && p.second == c)
                    {
                        g.type = PATROL;
                        break;
                    }
                }

                guards.push_back(g);
            }
        }
    }

    return guards;
}

bool PlayerSeen(const vector<string>& level)
{
    for (int r = 0; r < level.size(); r++)
    {
        for (int c = 0; c < level[r].size(); c++)
        {
            char tile = level[r][c];

            if (!IsGuard(tile))
                continue;

            if (tile == '>')
            {
                for (int x = c + 1; x < level[r].size(); x++)
                {


                    if (level[r][x] == '@')
                        return true;
                    if (BlocksVision(level[r][x]))
                        break;
                }
            }

            if (tile == '<')
            {
                for (int x = c - 1; x >= 0; x--)
                {
                    if (level[r][x] == '@')
                        return true;

                    if (BlocksVision(level[r][x]))
                        break;
                }
            }

            if (tile == '^')
            {
                for (int y = r - 1; y >= 0; y--)
                {
                    if (level[y][c] == '@')
                        return true;

                    if (BlocksVision(level[y][c]))
                        break;
                }
            }

            if (tile == 'v')
            {
                for (int y = r + 1; y < level.size(); y++)
                {
                    if (level[y][c] == '@')
                        return true;

                    if (BlocksVision(level[y][c]))
                        break;
                }
            }
        }
    }

    return false;
}

void InspectTile(const vector<string>& level,
    const vector<Guard>& guards)
{
    int row, col;

    cout << "Enter row: ";
    cin >> row;

    cout << "Enter column: ";
    cin >> col;

    cin.ignore();

    if (row < 0 || row >= level.size() ||
        col < 0 || col >= level[row].size())
    {
        cout << "\nThat location is outside the map.\n";
        return;
    }

    char tile = level[row][col];

    if (tile == '#')
    {
        cout << "\nWall\n";
    }
    else if (tile == 'D')
    {
        cout << "A closed security door blocks the path." << endl;
        return;
    }
    else if (tile == 'O')
    {
        cout << "An open security door." << endl;
        return;
    }
    else if (tile >= '1' && tile <= '9')
    {
        cout << "A floor switch for door group "
            << tile
            << "." << endl;
        return;
    }
    else if (tile == '$')
    {
        cout << "\nGoal\n";
    }
    else if (tile == '@')
    {
        cout << "\nPlayer\n";
    }
    else if (IsGuard(tile))
    {
        bool patrol = false;

        for (const Guard& g : guards)
        {
            if (g.row == row && g.col == col)
            {
                patrol = (g.type == PATROL);
                break;
            }
        }

        cout << "\nGuard\n";

        if (patrol)
            cout << "Movement: Patrol\n";
        else
            cout << "Movement: Normal\n";

        cout << "Facing: ";

        switch (tile)
        {
        case '>':
            cout << "Right";
            break;

        case '<':
            cout << "Left";
            break;

        case '^':
            cout << "Up";
            break;

        case 'v':
            cout << "Down";
            break;
        }

        cout << endl;
    }
    else
    {
        cout << "\nEmpty Space\n";
    }
}

bool MoveGuards(vector<string>& level,
    vector<Guard>& guards,
    vector<Door>& doors,
    const vector<FloorSwitch>& switches)
{
    

    for (Guard& g : guards)
    {
        int newRow = g.row;
        int newCol = g.col;

        switch (g.direction)
        {
        case '>': newCol++; break;
        case '<': newCol--; break;
        case '^': newRow--; break;
        case 'v': newRow++; break;
        }

        char destination = level[newRow][newCol];

        bool blocked =
            destination == '#' ||
            destination == 'D' ||
            IsGuard(destination);

        if (blocked)
        {
            // NORMAL guards reverse direction
            if (g.type == NORMAL)
            {
                switch (g.direction)
                {
                case '>': g.direction = '<'; break;
                case '<': g.direction = '>'; break;
                case '^': g.direction = 'v'; break;
                case 'v': g.direction = '^'; break;
                }
            }
            // PATROL guards turn clockwise
            else
            {
                switch (g.direction)
                {
                case '>': g.direction = 'v'; break;
                case 'v': g.direction = '<'; break;
                case '<': g.direction = '^'; break;
                case '^': g.direction = '>'; break;
                }
            }

            newRow = g.row;
            newCol = g.col;

            switch (g.direction)
            {
            case '>': newCol++; break;
            case '<': newCol--; break;
            case '^': newRow--; break;
            case 'v': newRow++; break;
            }

            destination = level[newRow][newCol];

            if (destination == '#' ||
                destination == 'D' ||
                IsGuard(destination))
            {
                level[g.row][g.col] = g.direction;
                continue;
            }
        }

        if (level[newRow][newCol] == '@')
            return true;

        RestoreTile(level,g.row,g.col,switches,doors);

        g.row = newRow;
        g.col = newCol;

        level[g.row][g.col] = g.direction;

        int group;

        if (OnSwitch(g.row, g.col, switches, group))
        {
            ToggleDoors(level, doors, group);

            UpdateDoors(level, doors);
            UpdateSwitches(level, switches);
            UpdateGuards(level, guards);

            level[g.row][g.col] = g.direction;
        }
    }

    return false;
}

void PlayLevel(vector<string> level,
    vector<Guard> guards,
    vector<Door>& doors,
    const vector<FloorSwitch>& switches)
{
    UpdateDoors(level, doors);
    UpdateSwitches(level, switches);

    while (true)
    {
        int playerRow, playerCol;
        FindPlayer(level, playerRow, playerCol);

        DisplayLevel(level);

        if (PlayerSeen(level))
        {
            cout << "\nMission Failed! You were spotted!\n";
            return;
        }

        cout << "\nMove (W/A/S/D or Inspect): ";

        string input;
        getline(cin, input);

        input = ToLower(input);

        if (input == "inspect")
        {
            InspectTile(level, guards);
            continue;
        }

        if (input.empty())
            continue;

        int newRow = playerRow;
        int newCol = playerCol;

        switch (input[0])
        {
        case 'w': newRow--; break;
        case 's': newRow++; break;
        case 'a': newCol--; break;
        case 'd': newCol++; break;
        default: continue;
        }

        char destination = level[newRow][newCol];

        if (IsBlocked(destination))
            continue;

        if (IsGuard(destination))
        {
            cout << "\nMission Failed!\n";
            return;
        }

        

        if (destination == '$')
        {
            cout << "\nMission Complete!\n";
            return;
        }

        RestoreTile(level,playerRow,playerCol,switches,doors);

        level[newRow][newCol] = '@';

        int group;

        if (OnSwitch(newRow, newCol, switches, group))
        {
            ToggleDoors(level, doors, group);

            UpdateDoors(level, doors);
            UpdateSwitches(level, switches);
            UpdateGuards(level, guards);

            level[newRow][newCol] = '@';
        }



        if (MoveGuards(level, guards, doors, switches))  
        {
            DisplayLevel(level);
            cout << "\nMission Failed! A guard caught you!\n";
            return;
        }

        if (PlayerSeen(level))
        {
            DisplayLevel(level);
            cout << "\nMission Failed! You were spotted!\n";
            return;
        }
    }
}

int main()
{
    vector<string> level1 =
    {
        "###############",
        "#@            #",
        "# ####### ### #",
        "# #     # #$# #",
        "# # >   # # # #",
        "# #     # # # #",
        "# ####### # # #",
        "#         #   #",
        "###############"
    };

    vector<Guard> level1Guards =
    {
        {4,4,'>',PATROL}
    };

    vector<Door> level1Doors =
    {
    };

    vector<FloorSwitch> level1Switches =
    {
    };

    vector<string> level2 =
    {
        "###################",
        "#@              $ #",
        "# ##### ####### # #",
        "# #   # #     # # #",
        "# # # # # ### # # #",
        "# # # >   #   # # #",
        "# # ####### ### # #",
        "# #             # #",
        "###################"
    };

    vector<Guard> level2Guards =
    {
        {5,6,'>',PATROL}
    };

    vector<Door> level2Doors =
    {
    };

    vector<FloorSwitch> level2Switches =
    {
    };

    vector<string> level3 =
    {
        "#####################",
        "#@                  #",
        "# 1            2    #",
        "######D#######D######",
        "#                  $#",
        "#                   #",
        "#####################"
    };

    vector<Guard> level3Guards =
    {
    };

    vector<Door> level3Doors =
    {
        {3,6,1,false},
        {3,14,2,false}
    };

    vector<FloorSwitch> level3Switches =
    {
        {2,2,1},
        {2,15,2}
    };

    vector<string> level4 =
    {
        "###################",
        "#@      D      $ #",
        "#               #",
        "#   >1          #",
        "#               #",
        "###################"
    };

    vector<Guard> level4Guards =
    {
        {3,4,'>',PATROL}
    };

    vector<Door> level4Doors =
    {
        {1,8,1,false}
    };

    vector<FloorSwitch> level4Switches =
    {
        {3,5,1}
    };
    while (true)
    {
        cout << "\nWelcome to Ultra-Spy!\n\n";
        cout << "1) Rectangle Patrol\n";
        cout << "2) Complex Patrol\n";
        cout << "3) Door Control\n";
        cout << "4) Guard Switch Puzzle\n";
        cout << "5) Quit\n\n";
        cout << "Choose a level: ";

        string choice;
        getline(cin, choice);
        choice = ToLower(choice);

        if (choice == "1" || choice == "rectangle patrol")
        {
            PlayLevel(level1,
                level1Guards,
                level1Doors,
                level1Switches);
        }
        else if (choice == "2" || choice == "complex patrol")
        {
            PlayLevel(level2,
                level2Guards,
                level2Doors,
                level2Switches);
        }
        else if (choice == "3" || choice == "door control")
        {
            PlayLevel(level3,
                level3Guards,
                level3Doors,
                level3Switches);
        }
        else if (choice == "4" || choice == "guard switch puzzle")
        {
            PlayLevel(level4,
                level4Guards,
                level4Doors,
                level4Switches);
        }
        else if (choice == "5" || choice == "quit")
        {
            cout << "\nThanks for playing Ultra-Spy!\n";
            break;
        }
        else
        {
            cout << "\nInvalid selection.\n";
        }
     };
    return 0;
}
