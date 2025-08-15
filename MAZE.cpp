#include <iostream>
#include <ctime>

void Maze(char grid[12][12]);
int Player_Move(char player, char grid [12][12], int &playerX, int &playerY, int &points, int &moves);
int Ghosts(char Ghost, char grid [12][12], int &ghostX, int &ghostY);

int main (){
    srand (time(0));
    int ghostX = 10;
    int ghostY= 10;

    int playerX = 7;
    int playerY = 0;

    char choice;
    char player = 'P';
    char Ghost = 'G';

    int points = 0;
    int moves = 0;

    char grid [12][12] = {
                    {'#', '#', '#', '#', '#', 'E', '#', '#', '#', '#', '#', '#'},
                    {'#', ' ', ' ', '*', '#', ' ', '#', ' ', '*', '#', '*', '#'},
                    {'#', ' ', '#', '#', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
                    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
                    {'#', ' ', ' ', ' ', '#', '#', ' ', '#', '#', '#', '#', '#'},
                    {'#', ' ', '#', '#', '#', ' ', ' ', ' ', '*', '#', '#', '#'},
                    {'#', ' ', '#', ' ', ' ', ' ', '#', ' ', '#', '#', ' ', '#'},
                    {'P', ' ', '#', '#', '#', '#', '#', ' ', ' ', '#', ' ', '#'},
                    {'#', ' ', ' ', ' ', ' ', ' ', '#', '*', ' ', ' ', ' ', '#'},
                    {'#', ' ', '#', '#', '#', ' ', '#', ' ', '#', '#', ' ', '#'},
                    {'#', ' ', ' ', '*', '#', '*', '#', ' ', '#', ' ', 'G', '#'},
                    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

  std::cout << "Do you want to play the Ghostly Maze ?(Y/N)" << '\n';
  std::cin >> choice;
  do{
    if(choice == 'N' || choice == 'n'){
      return 0;
  }
    else if(choice == 'Y' || choice == 'y'){
      std::cout << "loading..." << '\n';
  }
  }while(choice != 'Y' && choice != 'y');

    Maze(grid);
do{
  Maze(grid);
  Player_Move(player, grid, playerX, playerY, points, moves);
  Ghosts(Ghost, grid, ghostX, ghostY);
}while(grid[playerX][playerY] != 'G' && grid[playerX][playerY] != 'E');

  std::cout << " You used: " << moves << " moves.";
  std::cout << "You collected : " << score << " * " << '\n';

    return 0;
}

void Maze(char grid [12][12]){

    for(int i = 0; i < 12; i ++){
      for(int j = 0; j < 12; j++){
        std::cout << grid [i][j];
      }
      std::cout << '\n';
    }
}

int Player_Move(char player, char grid [12][12], int &playerX, int &playerY, int &points, int &moves){
  char movement;
  std::cout << "Use your keyboard (WASD) to move around." << '\n';
  std::cin >> movement;
  int newX = playerX;
  int newY = playerY;
  switch(movement){
    case 'W' : case 'w' : newX --;
      break;
    case 'A' : case 'a' : newY--;
      break;
    case 'S' : case 's' : newX++;
      break;
    case 'D' : case 'd' : newY++;
      break;
      default : std::cout << "Invalid choice !" << '\n';
  }

  if(grid[newX][newY] == ' '){
    grid[playerX][playerY] = ' '; //Empty the last place i was in.
    playerX = newX;
    playerY = newY;
    grid[playerX][playerY] = 'P'; //Show the new place i am in.
    moves++;
  }

  else if(grid[newX][newY] == '*'){
    grid[playerX][playerY] = ' '; //Empty the last place i was in.
    playerX = newX;
    playerY = newY;
    grid[playerX][playerY] = 'P'; //Show the new place i am in.
    points ++;
    moves++;
  }

  else if(grid[newX][newY] == 'E'){
    grid[playerX][playerY] = ' '; //Empty the last place i was in.
    playerX = newX;
    playerY = newY;
    grid[playerX][playerY] = 'P'; //Show the new place i am in.
    player = 'E';
    points ++;
    moves++;
    std::cout << " You win !" << '\n';
    return 0;
  }

  else if(grid[newX][newY] == 'G'){
    grid[playerX][playerY] = ' '; //Empty the last place i was in.
    playerX = newX;
    playerY = newY;
    grid[playerX][playerY] = 'G'; //Show the new place i am in.
    moves++;
    std::cout << " You were caught by the ghost." << '\n';
    return 0;
  }

  else if(grid[newX][newY] == '#'){
    std::cout << "You hit a wall." << '\n';
    return -1;
  }
  return 0;
}

int Ghosts(char Ghost,char grid [12][12], int &ghostX, int &ghostY){
  //Ghost always starts at position 11/11!
    int Movex[4] = {-1, 1, 0, 0}; // the movement posibility
    int Movey[4] = {0, 0, 1, -1};
      int move = rand() % 4;
      int newX = ghostX + Movex[move];
      int newY = ghostY + Movey[move];
if(newX >=0 && newX < 12 && newY >= 0 && newY < 12){
  if(grid[newX][newY] == ' ' || grid [newX][newY] == 'P'){
    grid[ghostX][ghostY] = ' '; //Empty the last place i was in.
    ghostX = newX;
    ghostY = newY;
    grid[ghostX][ghostY] = 'G'; //Show the new place i am in.
  }
  if(grid[newX][newY] == '#'){
    return -1;
  }

  if(grid[ghostX][ghostY] == 'P'){
        std::cout << "Player caught!" << '\n';
        return 0;
      }
    }
  return 0;

}
