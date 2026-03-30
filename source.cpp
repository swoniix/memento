#include <iostream>
#include <string>

using namespace std;

class PlayerMemento
{
private:
  int health;
  int energy;
  int gold;
  int x;
  int y;

public:
  PlayerMemento()
  {
    health = 100;
    energy = 100;
    gold = 0;
    x = 0;
    y = 0;
  }

  PlayerMemento(int h, int e, int g, int px, int py)
  {
    health = h;
    energy = e;
    gold = g;
    x = px;
    y = py;
  }

  int getHealth() const { return health; }
  int getEnergy() const { return energy; }
  int getGold() const { return gold; }
  int getX() const { return x; }
  int getY() const { return y; }
};

class Player
{
private:
  int health;
  int energy;
  int gold;
  int x;
  int y;

public:
  Player(int h, int e, int g, int px, int py)
  {
    health = h;
    energy = e;
    gold = g;
    x = px;
    y = py;
  }

  void makeMove(int dx, int dy)
  {
    x += dx;
    y += dy;
    energy -= 15;
    gold += 20;
    health -= 5;
  }

  PlayerMemento save()
  {
    return PlayerMemento(health, energy, gold, x, y);
  }

  void restore(PlayerMemento memento)
  {
    health = memento.getHealth();
    energy = memento.getEnergy();
    gold = memento.getGold();
    x = memento.getX();
    y = memento.getY();
  }

  void printStatus()
  {
    cout << "HP: " << health << endl
         << " Energy: " << energy
         << endl
         << " Gold: " << gold << endl
         << " Pos: (" << "x: " << x << ", " << " y: " << y << ")" << endl;
  }
};

class SaveSlots
{
private:
  PlayerMemento slots[5];
  bool active[5];

public:
  SaveSlots()
  {
    for (int i = 0; i < 5; i++)
    {
      active[i] = false;
    }
  }

  void saveSlot(int index, PlayerMemento memento)
  {
    if (index >= 0 && index < 5)
    {
      slots[index] = memento;
      active[index] = true;
      cout << "Game saved in slot " << index << endl;
    }
    else
    {
      cout << "Invalid save slot" << endl;
    }
  }

  PlayerMemento loadSlot(int index)
  {
    if (index >= 0 && index < 5 && active[index])
    {
      cout << "Game loaded from slot " << index << endl;
      return slots[index];
    }
    cout << "Slot is empty or invalid" << endl;
    return PlayerMemento();
  }
};

int main()
{
  Player player(100, 100, 50, 0, 0);
  SaveSlots saves;
  player.printStatus();
  player.makeMove(10, 5);
  player.makeMove(2, -3);
  player.printStatus();
  saves.saveSlot(1, player.save());
  player.makeMove(15, 10);
  player.makeMove(0, -5);
  player.printStatus();
  saves.saveSlot(2, player.save());
  player.restore(saves.loadSlot(1));
  player.printStatus();
}