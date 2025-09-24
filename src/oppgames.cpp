#include <iostream>
#include <string>
#include <cstdlib>  // untuk rand()
#include <ctime>    // untuk time()
using namespace std;
using std::string;
using std::cout;
using std::endl;

class robotFighter{
private :
  string name;
  string skills1;
  string skills2;
  string skills3;
  string ultimate;
  string passiveSkills;
  string specialSkills;
  int health;
  int attackPower;
  int powerDefense;

  public:
  // constructor
  robotFighter(string n, string s1, string s2, string s3, string u, string pass, string spec, int h, int atk, int def){
    name = n;
    skills1 = s1;
    skills2 = s2;
    skills3 = s3;
    ultimate = u;
    passiveSkills = pass;
    specialSkills = spec;
    health = h;
    attackPower = atk;
    powerDefense = def;
  }

  // === Method Setter
  void setName(string n) {name :n;}
  void setSkills1(string s1) {skills1 :s1;}
  void setSkills2(string s2) {skills2 :s2;}
  void setSkills3(string s3) {skills3 :s3;}
  void setUltimate(string u) {ultimate :u;}
  void setPassiveSkills(string pass) {passiveSkills :pass;}
  void setSpecialSkills(string spec) {specialSkills :spec;}
  void setHealth(int h) {
    if (h<0){
      health = 0;
    }
    else if (h > 2000){
      health = 2000;
    } else {
      health = h;
    }
  }
  void setAttackPower(int atk) {
    if (atk<0){
      attackPower = 0;
    }
    else if (atk>0){
      attackPower = 500;
    } else {
      attackPower = atk;
    }
  }
  void setPowerDefense(int def) {
    if (def<0){
      powerDefense = 0;
    }
    else if (def>0){
      powerDefense = 1000;
    } else{
      powerDefense = def;
    }
  }
  // Method Getter
  string getName() { return name; }
  string getSkills1() { return skills1; }
  string getSkills2() { return skills2; }
  string getSkills3() { return skills3; }
  string getUltimate() { return ultimate; }
  string getPassiveSkills() { return passiveSkills; }
  string getSpecialSkills() { return specialSkills; }
  int getHealth() { return health; }
  int getattackPower() { return attackPower; }
  int getPowerDefense() { return powerDefense; }

  // method menampilkan identitas hero
  void setUpInAction(){
    cout << "Hello Introduce Me! " << name << endl;
    cout << "Skills : " << skills1 << "," << skills2 << "," << skills3 << endl;
    cout << "My Ultimate " << ultimate << endl;
    cout << "Passive Skills " << passiveSkills << endl;
    cout << "My Special Skills " << specialSkills << endl;
    cout << "My HP Bar is " << health << endl;
    cout << "Have a Attack Power! " << attackPower << endl;
    cout << "My Power Armor Defense " << powerDefense << endl;
    cout << "=======================" << endl;
  }

  // method aksi dari hero
  void actionHero(robotFighter& target, int skillChoice){
    int damage = 0;
    string skillName;
    switch(skillChoice){
      case 1 :
        damage = attackPower + 10;
        skillName = skills1;
        break;
      case 2 :
        damage = attackPower + 20;
        skillName = skills2;
        break;
      case 3 :
        damage = attackPower + 30;
        skillName = skills3;
        break;
      case 4 :
        damage = attackPower + 50;
        skillName = ultimate;
        break;
      default :
        cout << "Skills Not Valid!, Basic Attack " << endl;
        damage = attackPower;
        skillName = "Basic Attack";
    }
    // kurangi damage dengan powerDefense Target
    int actualDamage = damage - target.getPowerDefense() / 10;
    if (actualDamage < 0) actualDamage = 0;
    // kurangi health target
    int newHealth = target.getHealth() - actualDamage;
    target.setHealth(newHealth);

    cout << name << " Use Skills \"" << skillName << "\" ATTACKING! " << name << " Memberikan damage sebesar! " << actualDamage << " damage!" << endl;
    cout << target.getName() << " Sisa Health " << target.getHealth() << " Health" << endl;
  }
  bool isDead() {
    return health <= 0;
  }
};

void tampilkanMenuSkill(){
  cout << "Select Skills To Attacks : " << endl;
  cout << "1. Skill 1 " << endl;
  cout << "2. Skill 2 " << endl;
  cout << "3. Skill 3 " << endl;
  cout << "4. Ultimate " << endl;
  cout << "Pilihan : " << endl;
}

int main(){
  srand(time(0)); // seed random

  // membuat 2 objek hero robotFighter
robotFighter hero1(
  "Robocon ITS", 
  "Rocket Punch", 
  "Shield Bash", 
  "Mega Cannon", 
  "Super Blast",         // ultimate
  "immune to attacks",   // passiveSkills
  "Regeneration",        // specialSkills
  1500,                  // health
  200,                   // attackPower
  500                    // powerDefense
);
robotFighter hero2(
  "IRIS ITS", 
  "Hammer Strike", 
  "Flame Thrower", 
  "Earthquake", 
  "Titan Smash",         // ultimate
  "Armor Up",             // passiveSkills
  "Energy Shield",        // specialSkills
  1500,                  // health
  200,                   // attackPower
  500                    // powerDefense
);

cout << "==== Welcome To The Arena Fighting ====" << endl;
cout << "I'm The First Hero" << endl;
hero1.setUpInAction();
cout << "I will Destroy Hero 1" << endl;
hero2.setUpInAction();

int giliran = 1; // giliran hero 1 mulai

while (!hero1.isDead() && !hero2.isDead()) {
if (giliran == 1) {
  cout << "\nGiliran " << hero1.getName() << endl;
  tampilkanMenuSkill();
  int skillPilihan;
  cout << "Pilih skill 1 = Rocket Punch, 2 = Shield Bash, 3 = Mega Cannon "<< endl;
  cin >> skillPilihan;
  hero1.actionHero(hero2, skillPilihan);
  giliran = 2;
}
else{
  cout << "\nGiliran " << hero2.getName() << endl;
  tampilkanMenuSkill();
  int skillPilihan;
  cout << "Pilih skill (1 = Hammer Strike, 2 = Flame Thrower, 3 = Earthquake "<< endl;
  cin >> skillPilihan;
  hero2.actionHero(hero1, skillPilihan);
  giliran = 1;
}
}

cout << "\nPertarungan Selesai!!" << endl;
if (hero1.isDead()) {
  cout << hero1.getName() << " TELAH KALAH. " << hero2.getName() << " VICTORY !!" << endl;
}
else {
  cout << hero2.getName() << " TELAH KALAHH !!!. " << hero1.getName() << " VICTORY !!" << endl;
}

return 0;

}