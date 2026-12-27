# Connect 4 - Tournament Edition (Console, C)

## Build and run
    gcc -Wall -Wextra -std=c99 -o connect4 main.c board.c game.c scoring.c history.c menu.c player.c input.c saveload.c records.c queries.c
    ./connect4          (on Windows: connect4.exe)
or just run `make`.

## Modules
| Module | Files | Owner |
|---|---|---|
| Board, display, game loop, main | board, game, main | Person 1 |
| Scoring, undo/redo, restart | scoring, history | Person 2 |
| Menus, registration, computer, input | menu, player, input | Person 3 |
| Save / load | saveload | Person 4 |
| Records, leaderboard, queries | records, queries | Person 5 |
| Shared structs and constants | common.h | everyone |

## Files created at run time
- `game_<id>.txt`   saved match (deleted when the match finishes)
- `saved_games.txt` list of Game IDs that currently have a save file
- `players.txt`     player profiles: Name|Age|Matches|Wins|Losses|Draws|HighestScore
- `match_history.txt` one line per finished match:
  GameID|DD/MM/YYYY HH:MM:SS|Mode|P1 name|P1 score|P2 name|P2 score|Outcome

## Scoring
When a piece is placed, the chain it belongs to is measured in each of the 4 lines
(horizontal, vertical, two diagonals). Chain of 4 = +100, 5 = +150, 6 or more = +200.
The FULL value is added to the player's score (extending a 4-chain to 5 adds 150 more).
Each move stores the points it earned, so Undo/Redo can subtract/add them exactly.
