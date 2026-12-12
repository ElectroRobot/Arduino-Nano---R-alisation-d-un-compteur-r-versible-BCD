const int brochesBCD[4] = {2, 3, 4, 5};
const int btnPlus = 8;
const int btnMoins = 9;

int compteur = 0;

int etatPrecedentPlus = LOW;
int etatPrecedentMoins = LOW;

void setup() {
  for (int i = 0; i < 4; i++) {
    pinMode(brochesBCD[i], OUTPUT);
  }

  pinMode(btnPlus, INPUT);
  pinMode(btnMoins, INPUT);

  afficherBCD(compteur);
}

void loop() {
  int etatActuelPlus = digitalRead(btnPlus);
  int etatActuelMoins = digitalRead(btnMoins);

  if (etatPrecedentPlus == LOW && etatActuelPlus == HIGH) {
    compteur++;
    if (compteur > 9) {
      compteur = 0;
    }
    afficherBCD(compteur);
    delay(50); // Anti-rebond
  }

  if (etatPrecedentMoins == LOW && etatActuelMoins == HIGH) {
    compteur--;
    if (compteur < 0) {
      compteur = 9;
    }
    afficherBCD(compteur);
    delay(50); // Anti-rebond
  }

  // Sauvegarde des états en cours
  etatPrecedentPlus = etatActuelPlus;
  etatPrecedentMoins = etatActuelMoins;
}

void afficherBCD(int chiffre) {
  for (int bit = 0; bit < 4; bit++) {
    int valeurBit = bitRead(chiffre, bit);
    digitalWrite(brochesBCD[bit], valeurBit);
  }
}