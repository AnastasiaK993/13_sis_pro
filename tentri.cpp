using namespace std;
#include <string>
#include <iostream>
#include <conio.h>
#include <Windows.h>//ДЛЧ ПОТОКОВ И ОСТ

int currentTurn = 0;
 const wchar_t* MUTEX_NAME = L"Global\\Mutex";
 struct Enemy {
     long health = 900000000; // здоровье
     int resist = 44; // сопротивление атакам
     int damage = 73843; // урон обычной атакой
     int specialDamage = 150000; // урон спецатакой
     int attackCooldown = 5; // время между обычными атаками (сек)
     int specialCooldown = 10; // время между спецатаками (сек)


 };
 Enemy Monstr_object;

 struct Player {
     long health = 500000; // здоровье игрока
     int damage = 12000; // урон обычной атакой
     int specialDamage = 30000; // урон спецприёмом (опционально)
     int attackCooldown = 2; // время между обычными атаками (сек)
     int specialCooldown = 5; // время между спецатаками (сек)
     int defense = 20; // защита игрока (уменьшает урон босса)
     int dodgeChance = 15; // шанс уклониться от атаки босса (%)
     char name[64]; // имя игрока (для логов)
     int all_damage = 0;//сохраняю весь урон 
    
 public:
     void get_attack(int enemyDamage, int i)//приним любой урон
     {
         int shans = rand() % 100 + 1;
         if (!(shans <= dodgeChance))
         {
             enemyDamage -= defense;
             if (health >= enemyDamage)
             {
                 health -= enemyDamage;
                 cout << "удар нанесен, игрок" <<i<< "не уклонился "<< endl;
             }
             else
             {cout << "Умер "<<i << endl;
                 health = 0;
               
                 //death
             }
         }
         else
         {
             cout << "уклонение совершил " <<i<< endl;
         }
     }
     void specialDamage_Player()
     {
         int damage = specialDamage * (100 - Monstr_object.resist) / 100;
         if (Monstr_object.health > damage)
         {
             Monstr_object.health -= damage;
         }
         else
         {
             Monstr_object.health = 0;
         }
     }
     void Damage_Player()
     {
         int  damage1 = damage * (100 - Monstr_object.resist) / 100;
         if (Monstr_object.health > damage1)
         {
             Monstr_object.health -= damage1;
         }
         else
         {
             Monstr_object.health = 0;
         }
     }
     void info_Player(int i)
     {

         cout << "хп=" << health << endl;
         cout << "__________________________" << endl;
     }
 };

 int count_users;//сколько их написал пользоватль
 struct Node {
     Player data;
     Node* next;

     Node(Player val) : data(val), next(nullptr) {}
 };

 class LinkedList { //односвязочка..что бы обращаться потокам к юзерам...


 public:  Node* head;
       LinkedList() : head(nullptr) {}
       void push_back(Player val) {
           Node* newNode = new Node(val);
           if (head == nullptr) {
               head = newNode;
               return;
           }
           Node* temp = head;
           while (temp->next != nullptr) {
               temp = temp->next;
           }
           temp->next = newNode;
       }

       ~LinkedList() {
           while (head != nullptr) {
               Node* temp = head;
               head = head->next;
               delete temp;
           }
       }
 };

 LinkedList list;
  int skokalivelive_metod() {//МЕТОД СКОЛЬКО В ЖИВЫХ ИЗ ЛЮДЕЙ
      int skokalive = 0;
      Node* temp = list.head;
      while (temp != nullptr) {

          if (temp->data.health > 0)
          {
              skokalive++;
          }
          temp = temp->next;
      }
      return skokalive;
 }
  void sort_users_by_damage() {//МЕТОД СОРТИРОВОКИ 
      for (Node* i = list.head; i != nullptr; i = i->next) {
          for (Node* j = i->next; j != nullptr; j = j->next) {
              if (i->data.all_damage < j->data.all_damage) {
                  swap(i->data, j->data);
              }
          }
      }
  }

DWORD WINAPI time2_thre(LPVOID lpParam) //поток
{
    HANDLE hEvent = (HANDLE)lpParam;
  
    while (skokalivelive_metod() > 0 && Monstr_object.health > 0) {
        Sleep(2000);
        PulseEvent(hEvent);
      
      
    }
    return 0;
}
DWORD WINAPI time5_thre(LPVOID lpParam) //поток
{
    HANDLE hEvent = (HANDLE)lpParam;
    Sleep(50);
    while (skokalivelive_metod() > 0 && Monstr_object.health > 0) {
        Sleep(5000);
        PulseEvent(hEvent);
     
      
    }
    return 0;
}
DWORD WINAPI time10_thre(LPVOID lpParam) //поток
{
    HANDLE hEvent = (HANDLE)lpParam;

    while (skokalivelive_metod() > 0 && Monstr_object.health > 0) {
        Sleep(10000);
        PulseEvent(hEvent);
       
     
    }
    return 0;
} 
    HANDLE time2_ = CreateEvent(NULL, TRUE, FALSE, NULL);
    HANDLE time5_ = CreateEvent(NULL, TRUE, FALSE, NULL);
    HANDLE time10_ = CreateEvent(NULL, TRUE, FALSE, NULL);

    HANDLE timer;
    DWORD fortimer;
   
    HANDLE timer5;
    DWORD fortime5;

    HANDLE timer10;
    DWORD fortimer10;

  
DWORD WINAPI EnemyThread(LPVOID l) //поток
{
    int x = (int)l;

    HANDLE hMutex = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUTEX_NAME);

    int skokalive = skokalivelive_metod();

    while (skokalive > 0 && Monstr_object.health > 0)
    {
        Sleep(10);

       
        HANDLE events[2] = { time5_, time10_ };

        DWORD wait = WaitForMultipleObjects(2, events, FALSE, INFINITE);
        WaitForSingleObject(hMutex, INFINITE);
        cout << "xп монстра =" <<Monstr_object.health<< endl;
        if (wait == WAIT_OBJECT_0)
        {
            int userTArger = rand() % skokalive;

            int alive = 0;
            int poz = 0;

            Node* temp = list.head;

            while (temp != nullptr)
            {
                if (temp->data.health > 0)
                {
                    if (alive == userTArger)
                    {
                        temp->data.get_attack(Monstr_object.damage, userTArger);
                        break;
                    }

                    alive++;
                }

                poz++;
                temp = temp->next;
            }
        }

        if (wait == WAIT_OBJECT_0+1)
        {
            cout << "Босс бьет ВСЕХ" << endl;

            Node* temp = list.head;
            int poz = 0;

            while (temp != nullptr)
            {
                if (temp->data.health > 0)
                {        cout << "ОБЩИЙ удар по" << poz << endl;
                    temp->data.get_attack(Monstr_object.specialDamage, poz);
            
                }

                temp = temp->next;
                poz++;
            }
        }

        ReleaseMutex(hMutex);

        skokalive = skokalivelive_metod();
    }
  
    return 0;
}

DWORD WINAPI UserThread(LPVOID l)
{
    int x = (int)l;
    HANDLE hMutex = OpenMutex(MUTEX_ALL_ACCESS, FALSE, MUTEX_NAME);

    while (skokalivelive_metod() > 0 && Monstr_object.health > 0)
    {
        HANDLE events[2] = { time2_, time5_ };

        DWORD wait = WaitForMultipleObjects(2, events, FALSE, INFINITE);
       
        WaitForSingleObject(hMutex, INFINITE);
        int poz = 0;
        Node* temp = list.head;

        while (temp != nullptr)
        {
            if (poz == x && temp->data.health > 0)
            {
                if (x == 0)
                {
                    cout << "--------------------------------------" << endl;
            }
                if (wait == 0)
                {
                   

                    temp->data.specialDamage_Player();
                    temp->data.all_damage += temp->data.specialDamage; Sleep(x * 10);

                    cout << "Игрок " << x << " спец атака"<<endl;
                    temp->data.info_Player(x);
                }
                else if (wait == 1+1)
                {
                   

                    temp->data.Damage_Player();
                    temp->data.all_damage += temp->data.damage; Sleep(x * 10);

                    cout << "Игрок " << x << " обычная атака"<<endl;  temp->data.info_Player(x);
                }

                break;
            }

            temp = temp->next;
            poz++;
        }

        ReleaseMutex(hMutex);

        Sleep(10);
    }

    return 0;
}




 
int main()
{
    HANDLE hMutex = CreateMutex(NULL, FALSE, MUTEX_NAME);
  
    srand(time(NULL));

    setlocale(0, "rus");
    
    cout <<"Сколько вы хотите игроков?" << endl;

    switch (_getch()) {
    case '1':
        count_users = 1;
        break; 
    case '2':
        count_users = 2;
        break;
    case '3':
        count_users = 3;
        break;
    case '4':
        count_users = 4;
        break;
    case '5':
        count_users = 5;
        break;
    case '6':
        count_users = 6;
        break;
    case '7':
        count_users = 7;
        break;
    case '8':
        count_users = 8;
        break;
    case '9':
        count_users = 9;
        break;
    default: 
        count_users = 1;
        cout << "игроков может быть от 1 до 10, установлено default количество игроков = 1" << endl;
        break;
    }
  
   timer = CreateThread(NULL, 0, time2_thre, time2_, 0, &fortimer);
    timer5 = CreateThread(NULL, 0, time5_thre, time5_, 0, &fortime5);
      timer10 = CreateThread(NULL, 0, time10_thre, time10_, 0, &fortimer10);
      if (time2_ == NULL || time5_ == NULL || time10_ == NULL) {//==NULL
          cout << "Ошибка создания ивентов!" << endl;
          return 1;
      }
    HANDLE whatever[9];
    DWORD memorywhere[9];
    for (int i = 0;i < count_users;i++)
    {
        Player player_user;
        list.push_back(player_user);
        whatever[i] = CreateThread(NULL, 0, UserThread, (void*)i, 0, &memorywhere[i]);  cout << "Игрок " << i<<" создался"<< endl;
 } 

   //создать монстра
    HANDLE handle;
    DWORD dwoord;

    handle= CreateThread(NULL, 0, EnemyThread, (LPVOID)(INT_PTR)9, 0, &dwoord);
    cout << "Монстр создался" << endl;

//ожидаю монстра
  WaitForMultipleObjects(count_users, whatever, true, INFINITE);
  WaitForSingleObject(timer5, INFINITE);
    WaitForSingleObject(timer10, INFINITE);
    CloseHandle(timer5);
    CloseHandle(timer10);
  WaitForSingleObject(handle, INFINITE);
  WaitForSingleObject(timer, INFINITE);
  CloseHandle(handle);
  CloseHandle(timer);
  CloseHandle(hMutex);
  //закрываю монстра
    for (int i = 0;i < count_users;i++)
    {
        CloseHandle(whatever[i]);
    }
    sort_users_by_damage();
    int pozi = 0;
    Node* temp = list.head;
    while (temp != nullptr) {

        cout<<"игрок "<<pozi<<". весь урон " << temp->data.all_damage << endl;
        temp = temp->next;pozi++;
    }
  
    return 0;
}
