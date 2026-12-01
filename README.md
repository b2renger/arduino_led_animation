
🇬🇧 [english translation](readme-en.md)

A crash course focused on led animation with arduino for designers

Dans ce document nous allons nous concentrer sur la création d'animations basées sur une timeline qui se joueront sur des leds de type neopixels; 

Cette ressource n'a pas vocation à être une introduction à arduino, vous pourrez trouver une ressource plus générale sur arduino et suivant ce lien : https://github.com/b2renger/Introduction_Arduino

Il peut-être intéressant de lire l'introduction du lien ci-dessus si vous ne connaissez absolument pas arduino avant de continuer; notament si vous souhaitez découvrir l'anatomie d'une carte arduino, les principes de base des broches d'entrée et sortie, ainsi que le logiciel permettant de programmer les cartes.


## TL;DR

- brancher un anneau ou un ruban de 16 leds en utilisant la pin 6 pour le "data in"
- installer la bibliothèque *Adafruit NeoPixel* depuis le gestionnaire de bibliothèques d'arduino
- télécharger ce dépôt en zip (bouton vert *Code* puis *Download ZIP*) et l'ajouter dans arduino par le menu *Croquis* -> *Inclure une bibliothèque* -> *Ajouter la bibliothèque .ZIP*
- ouvrir un exemple depuis le menu *Fichier* -> *Exemples* -> *LedAnimation* : ils sont commentés ligne par ligne et numérotés du plus simple au plus avancé

```c
#include <LedAnimation.h>

// quelques définitions de couleurs
// vous pouvez en ajouter d'autres au format RGB
Vec3 bleu = Vec3(0, 200, 255);
Vec3 noir = Vec3(0, 0, 0);

LedRing ring1(16, 6);  // nombre de leds, broche arduino
//LedRing ring2(16, 9);

void setup() {
  ring1.begin();  // démarrage de l'anneau
}

void loop() {
  timeline(5000);  // temps total de l'animation : elle boucle toutes les 5 secondes

  // créer des transitions à vous de jouer !
  ring1.transition(noir, bleu).from(0).to(2500);                   // du noir au bleu entre 0 et 2,5 secondes
  ring1.transition(bleu, noir).from(2500).to(5000).ease(SIN_OUT);  // retour au noir avec une dynamique différente

  // ou
  //ring1.animation_radiale();
  //ring1.chatoiement().hue(160, 270);
  //ring1.sunrise(noir, bleu).leds(FIRST_HALF);

  ring1.show();
}
```

On enchaîne des fonctions séparées par des points : tout ce que vous ne précisez pas prend une valeur par défaut. Toutes les possibilités sont listées dans la partie [5. La bibliothèque LedAnimation](#5-la-bibliothèque-ledanimation), y compris comment [passer en douceur d'une animation à une autre](#56-passer-en-douceur-dune-animation-à-une-autre) et [tester une partie d'une longue animation](#57-tester-une-partie-de-lanimation) sans attendre le début.

Le reste de ce document explique comment tout cela fonctionne. Les anciennes versions "tout dans un seul fichier" sont toujours disponibles dans [code/tldr_code](code/tldr_code/tldr_code.ino) et [code/tldr_code_chatoiement](code/tldr_code_chatoiement/tldr_code_chatoiement.ino).


## Contenu

<!-- vscode-markdown-toc -->
1. [Brancher un anneau ou ruban de Leds](#1-brancher-un-anneau-ou-ruban-de-leds)
	* 1.1. [Installation de la bibliothèque](#11-installation-de-la-bibliothèque)
	* 1.2. [Programmer les leds manuellement](#12-programmer-les-leds-manuellement)
	* 1.3. [Utiliser une boucle pour assigner toutes les leds](#13-utiliser-une-boucle-pour-assigner-toutes-les-leds)
	* 1.4. [Le mode de couleur HSB](#14-le-mode-de-couleur-hsb)
2. [Programmation avancée](#2-programmation-avancée)
	* 2.1. [Animation radiale](#21-animation-radiale)
	* 2.2. [Noise](#22-noise)
3. [Créer des transitions](#3-créer-des-transitions)
	* 3.1. [Des structures de codes à savoir utiliser](#31-des-structures-de-codes-à-savoir-utiliser)
		* 3.1.1. [Un structure pour stocker les couleurs](#311-un-structure-pour-stocker-les-couleurs)
		* 3.1.2. [Gérer le temps](#312-gérer-le-temps)
		* 3.1.3. [Des fonctions pour réaliser des transitions](#313-des-fonctions-pour-réaliser-des-transitions)
	* 3.2. [Transitions disponibles](#32-transitions-disponibles)
	* 3.3. [Transition simple](#33-transition-simple)
	* 3.4. [Un programme complet de transitions pour un anneau](#34-un-programme-complet-de-transitions-pour-un-anneau)
	* 3.5. [Alterner des transitions de couleurs pleines et des animations pixel par pixel](#35-alterner-des-transitions-de-couleurs-pleines-et-des-animations-pixel-par-pixel)
4. [Brancher et assigner plusieurs anneaux](#4-brancher-et-assigner-plusieurs-anneaux)
	* 4.1. [Deux anneaux - alimentation par arduino](#41-deux-anneaux--alimentation-par-arduino)
	* 4.2. [Deux anneaux - exemple complet](#42-deux-anneaux--exemple-complet)
	* 4.3. [Trois anneaux - alimentation externe](#43-trois-anneaux--alimentation-externe)
5. [La bibliothèque LedAnimation](#5-la-bibliothèque-ledanimation)
	* 5.1. [Installation et exemples](#51-installation-et-exemples)
	* 5.2. [Structure d'un programme](#52-structure-dun-programme)
	* 5.3. [Les animations](#53-les-animations)
	* 5.4. [Les réglages](#54-les-réglages)
	* 5.5. [Choisir les leds](#55-choisir-les-leds)
	* 5.6. [Passer en douceur d'une animation à une autre](#56-passer-en-douceur-dune-animation-à-une-autre)
	* 5.7. [Tester une partie de l'animation](#57-tester-une-partie-de-lanimation)
	* 5.8. [Ecrire sa propre animation](#58-ecrire-sa-propre-animation)
	* 5.9. [Les pièges à éviter](#59-les-pièges-à-éviter)
	* 5.10. [Différences avec le code des parties 3 et 4](#510-différences-avec-le-code-des-parties-3-et-4)

<!-- vscode-markdown-toc-config
	numbering=true
	autoSave=true
	/vscode-markdown-toc-config -->
<!-- /vscode-markdown-toc -->



##  1. <a name='BrancherunanneauourubandeLeds'></a>Brancher un anneau ou ruban de Leds

Il faut comprendre qu'un anneau de leds consomme du courant et qu'une carte arduino ne peut fournir qu'une certaine quantité de courant, et donc à partir d'un certain nombre il faudra avoir recours à une alimentation externe. Mais nous détaillerons ça plus tard.

Commençons donc par brancher notre premier anneau, directement sur la carte :

![branchement simple en direct](./assets/fritzing_neopixel_1.PNG)

Nous pouvons maintenant ouvrir le logiciel [arduino](https://www.arduino.cc/en/software), afin de programmer !

[**^ Home**](#contenu)

###  1.1. <a name='Installationdelabibliothque'></a>Installation de la bibliothèque

Afin de pouvoir adresser des couleurs aux leds il faut utiliser une bibliothèque logicielle dédiée au type de leds utiliser.

Il faut donc l'installer via **le gestionnaire de bibliothèques**, accessible depuis le menu *Croquis* -> *Inclure une bibliothèque* -> *Gérer les bibliothèques*.

![menu chargement de bibliothèque](./assets/menu_library.PNG)

Puis, dans le champ de recherche taper "neopixels" et choisir la bibliothèque *Adafruit NeoPixel*

![sélection de bibliothèque](./assets/gestionnaire_lib.PNG)

[**^ Home**](#contenu)

###  1.2. <a name='Programmerlesledsmanuellement'></a>Programmer les leds manuellement

Pour commencer à produire de la lumière le plus simple est d'adresser les leds manuellement en utilisant l'index de la led que nous voulons éclairer. L'index étant un chiffre correspondant au numéro de la led sur l'anneau.


```c
// inclure la bibliothèque nécessaire
#include <Adafruit_NeoPixel.h>

// initialiser l'anneau de leds avec 16 leds connectés sur la pin 6
#define NUMPIXELS 16

Adafruit_NeoPixel ring1 = Adafruit_NeoPixel(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800); 
// notre anneau est maintenant représenté par l'alias "ring1"

void setup() {
  // intialiser l'anneau  
  ring1.begin(); 
}

void loop() {
    // donner une couleur à certains pixels en RGB (max = 255)
    // 0 -> rouge
    ring1.setPixelColor(0, ring1.Color(255, 0, 0)); 

    // 1 -> vert
    ring1.setPixelColor(1, ring1.Color(0, 255, 0)); 
    // 2 -> bleu
    ring1.setPixelColor(2, ring1.Color(0, 0, 255));
    // 3 -> blanc
    ring1.setPixelColor(3, ring1.Color(255, 255, 255)); 
    // 4 -> noir
    ring1.setPixelColor(4, ring1.Color(0, 0, 0)); // noir
    // 5 -> jaune
    ring1.setPixelColor(5, ring1.Color(255, 255, 0));
    // 6 -> rose
    ring1.setPixelColor(6, ring1.Color(255, 0, 255));
    // 7 -> turquoise
    ring1.setPixelColor(6, ring1.Color(0, 255, 255));
    // on actualise le ruban de led 
    ring1.show(); 
}
```

Vous devriez alors obtenir ce résultat :
![](./assets/exemple01.jpg)

Rien que pour 16 leds ce processus est un peu fastidieu; imaginez alors en avoir 32 ou 400 ! et ne parlons même pas des animations potentielles que nous souhaiterions créer ... 

[**^ Home**](#contenu)

###  1.3. <a name='Utiliserunebouclepourassignertouteslesleds'></a>Utiliser une boucle pour assigner toutes les leds

En programmation nous pouvons utiliser une **boucle for** pour répéter une action plusieures fois.

Une boucle for s'écrit comme cela :

```c
for ( /* conditions à remplir */ ){
  /*
  code à éxécuter tant que les conditions sont vérifiées
  */
}
```

il est donc important de bien identifier les parenthèses - qui servent à délimiter les conditions d'éxécution du code, qui lui est entre accolades.

D'un point de vue pratique, les conditions vont être exprimée en 3 étapes :

- on va créer une variable (ici un nombre entier) et on va lui donner une valeur de démarrage :
  ```
  int cpt = 0;
  ```
  => notre variable s'appelle 'cpt' (pour compteur), et elle vaut zéro au début.

- on exprime ensuite la condition d'arrêt :
  ```
  cpt < 30;
  ```
  => si jamais i dépasse 29 on s'arrête et on sort de la boucle for; on continuera alors l'éxécution du programme de manière séquentielle (ligne par ligne).

- finalement on définit la manière dont notre compteur évolue après chaque éxécution du code entre accolades, par exemple :
  ```
  cpt = cpt + 5;
  ```
  => à chaque fois que le code est éxécuté on augmente notre variable cpt de 5.

Du coup, en écrivant : 
  ```c
  for (int cpt = 0 ; cpt < 30 ; cpt = cpt +5){

  }
  ```
Le code entre les accolades, sera éxécuté :
  - un première fois avec cpt valant 0
  - une deuxième fois avec cpt valant 5
  - etc
  - un cinquième fois avec cpt valant 25

A la sixième fois *cpt* vaudra 30 et ne sera donc plus strictement inférieur à 30. On sortira alors de la boucle pour éxécuter le code directement en dessous.

Si nous appliquons cela à nos leds, cela donne :

```c
// inclure la bibliothèque nécessaire
#include <Adafruit_NeoPixel.h>

// initialiser l'anneau de leds avec 16 leds connectés sur la pin 6
#define NUMPIXELS 16

Adafruit_NeoPixel ring1 = Adafruit_NeoPixel(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800);
// notre anneau est maintenant représenté par l'alias "ring1"

void setup() {
  // intialiser l'anneau
  ring1.begin();
}

void loop() {
  // on répéte une ligne de code pour chaque led
  // c'est à dire de la led à l'index 0 jusqu'à la led 15.
  for (int i = 0 ; i < NUMPIXELS ; i ++) {
    // pour la led à l'index i, on lui applique la couleur rouge
    ring1.setPixelColor(i, ring1.Color(255, 0, 0));
  }
  ring1.show();
}

```
Traditionellement, on utilise *i* car c'est plus court à écrire que *cpt*, mais on peut utiliser n'importe quel lettre ou mot.
![](./assets/exemple02.jpg)


Du coup on peut utiliser la valeur de notre compteur pour créer des dégradés. On peut utiliser la valeur que prend *i* à chaque répétition (dans notre cas elle augmente de 1), pour calculer d'autres nombres que l'on pourra utiliser pour nos composantes rgb.

```c
// inclure la bibliothèque nécessaire
#include <Adafruit_NeoPixel.h>

// initialiser l'anneau de leds avec 16 leds connectés sur la pin 6
#define NUMPIXELS 16

Adafruit_NeoPixel ring1 = Adafruit_NeoPixel(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800);
// notre anneau est maintenant représenté par l'alias "ring1"

void setup() {
  // intialiser l'anneau
  ring1.begin();
}

void loop() {
  // on répéte une ligne de code pour chaque led
  // c'est à dire de la led à l'index 0 jusqu'à la led 15.
  for (int i = 0 ; i < NUMPIXELS ; i ++) {
    // pour la led à l'index i, on lui applique une couleur
    // dominante bleue, mais dont la composante rouge augmente
    // au fur et à mesure jusqu'à 255 et dont la composante
    // bleue diminue jusqu'à 0
    // map permet de calculer pour i compris entre 0 et NUMPIXELS
    // une valeur a comprise entre 0 et 255.
    int a = map(i, 0, NUMPIXELS, 0, 255);
    int b = 255 - a;
    ring1.setPixelColor(i, ring1.Color(a, 0, b));
  }
  ring1.show();
}
```
Ici la fonction map permet de faire un calcul qui est une simple règle de proportionalité (ou règle de trois)

On range dans une variable appelée *a*, le résultat du calcul effectué par [*map*](https://www.arduino.cc/reference/en/language/functions/math/map/), puis on utilise cette variable pour la composante rouge de notre calcul.
On calcule aussi une variable appelée *b* qui sera le "miroir" de *a* par rapport à la valeur max de 255.

![](./assets/exemple02b.jpg)


[**^ Home**](#contenu)

###  1.4. <a name='LemodedecouleurHSB'></a>Le mode de couleur HSB

Le mode RGB a ses limites, il permet de faire beaucoup de choses, mais il existe un autre mode appelé HSB pour : Hue Saturation Brightness. Cela signifie qu'en lieu et place de spécifier les composantes rouges, vertes et bleues, nous pouvons définir des couleur grâce à leur teinte, leur saturation et leur luminosité.

- la teinte est traditionellement exprimée entre 0 et 360 dans les sélecteurs de couleurs que vous pourrez trouver en ligne. Ici elle sera exprimée entre 0 et 65535 (soit 2 puissance 16 pour avoir une finisse de sélection 16 bit).
- la saturation qui représente en réalité l'intensité des couleurs est traditionellement exprimée entre 0 et 100 ici elle sera exprimée entre 0 et 255. Si la saturation est à 0 nous aurons du blanc et si elle est à 255 nous aurons des couleurs pleines - très saturées.
- la luminosité est aussi traditionnellement exprimée entre 0 et 100 et encore une fois elle sera ici exprimée entre 0 et 255. Si la luminosité est à 0 nous aurons des leds éteintes (noires), si elle est à 255 nous aurons des leds allumées au maximum de leur puissance.

![](./assets/HSV_schema.png)

Il est alors très facile de créer un dégradé de teinte en utilisant une boucles for :

```c
// inclure la bibliothèque nécessaire
#include <Adafruit_NeoPixel.h>

// initialiser l'anneau de leds avec 16 leds connectés sur la pin 6
#define NUMPIXELS 16

Adafruit_NeoPixel ring1 = Adafruit_NeoPixel(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800);
// notre anneau est maintenant représenté par l'alias "ring1"

void setup() {
  // intialiser l'anneau
  ring1.begin();
}

void loop() {
  // on répéte une ligne de code pour chaque led
  // c'est à dire de la led à l'index 0 jusqu'à la led 15.
  for (int i = 0 ; i < NUMPIXELS ; i ++) {
    int teinte = map(i, 0, NUMPIXELS, 0, 65535);
    uint32_t rgbcolor = ring1.ColorHSV(teinte, 255,255);
    ring1.setPixelColor(i, rgbcolor);
  }
  ring1.show();
}
```

![](assets/exemple_03.jpg)

Il est aussi possible de faire un dégradé de saturation ou de luminosité. Mais attention pour obtenir un dégradé qui perceptuellement soit valable il faut utiliser une correction gamma (suivez [ce lien pour en savoir plus](https://learn.adafruit.com/led-tricks-gamma-correction)).

C'est souvent valable pour des dégradés dans les couleurs pastelles.


```c
// inclure la bibliothèque nécessaire
#include <Adafruit_NeoPixel.h>

#define NUMPIXELS 16

// initialiser l'anneau de leds avec 16 leds connectés sur la pin 6
Adafruit_NeoPixel ring1 = Adafruit_NeoPixel(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800);
// notre anneau est maintenant représenté par l'alias "ring1"

void setup() {
  // intialiser l'anneau
  ring1.begin();
}

void loop() {
  // on répéte une ligne de code pour chaque led
  // c'est à dire de la led à l'index 0 jusqu'à la led 15.
  for (int i = 0 ; i < NUMPIXELS ; i ++) {
    int sat = map(i, 0, NUMPIXELS, 0, 255);
    //uint32_t rgbcolor = ring1.ColorHSV(0, sat,255); // sans correction
    uint32_t rgbcolor = ring1.gamma32(ring1.ColorHSV(0, sat, 255));// avec correction
    ring1.setPixelColor(i, rgbcolor);
  }
  ring1.show();
}
```
Sans correction :

![](assets/exemple03_nogamma.jpg)

Avec correction :

![](assets/exemple03_gamma.jpg)


[**^ Home**](#contenu)


##  2. <a name='Programmationavance'></a>Programmation avancée
Nous allons maintenant nous concentrer sur des animations un peu plus complexes qui vont assigner des valeurs différentes à chaque led d'un anneau.

###  2.1. <a name='Animationradiale'></a>Animation radiale

Nous allons réaliser cette animation :

![](./assets/exemple_05_radial.gif)

L'idée est assez simple nous reprenons le principe du dégradé en mode HSB sur l'anneau complet.

Nous allons ensuite créer un décalage (ou *offset*) qui lui va être changé par une timeline.

Il va falloir ensuite que nous attribuons la bonne teinte au bon pixel. Nous allons ajouter le *i* de notre boucle for à notre variable *offset* qui va donc augmenter de 1 entre 0 et le nombre de pixels que nous avons (*NUMPIXELS*).

Il faut cependant que le résultat de *i+offset* reste compris entre 0 et NUMPIXELS. L'astuce pour cela est d'utiliser l'opérateur *modulo* exprimé par le caractère '%' qui calcule le reste de la division euclidienne (explication simple à venir ...)

En gros si je fais un modulo 16 sur une valeur qui augmente de 1 à chaque calcul : j'obtiendrai un compteur qui augmente de 1 à chaque fois et lorsque j'arrive à 16 ou des multiples de 16 le résultat sera toujours zéro :

Si je fais mes divisions :
- 0 / 16 => cela vaut zéro et le reste vaut 0.
- 1 / 16 => cela vaut toujours zéro mais le reste vaut 1. 
- 2 / 16 => toujours zéro mais le reste vaut 2.
- ...
- 15 / 16 => toujours zéro mais le reste vaut 15.
- 16 / 16 => la division vaut 1 et le reste vaut 0.
- 17 / 16 => 1 et le reste vaut 1.
- ...
- 31 / 16 => 1 et le reste vaut 15.
- 32 / 16 => 2 et le reste vaut 0.
- etc.

Du coup :
```
(i + offset) % NUMPIXELS
```
donnera toujours un résultat entre 0 et NUMPIXELS ce qui était notre but.


[**^ Home**](#contenu)

###  2.2. <a name='Noise'></a>Noise

Nous allons maintenant nous intéresser à une autre technique, permettant d'obtenir des rendu plus organiques / ondulants.

![](./assets/exemple_05_noise.gif)

L'idée est d'utiliser un algorithme de noise (qui permet d'obtenir des nombres aléatoires cohérents entre eux).
Pour vous donner une idée de ce que cela peu donner graphiquement, vous pouvez regarder ce tableau pinterest : https://www.pinterest.fr/vigo_spooliga/perlin-noise/

Pour cela nous allons encore importer un nouvelle bibliothèque qui n'est pas non plus disponnible dans le gestionnaire arduino.

Elle se trouve ici : https://github.com/jshaw/SimplexNoise

Comme pour la bibliothèque *Tween* vous pouvez cliquer sur le bouton vert *Code* et choisir *dowload as zip*.

Puis dans arduino vous sélectionnez le menu *Croquis* puis *inclure une bibliothèque* et *ajouter la bibliothèqe .ZIP* pour pouvoir choisir le fichier zip que vous venez de télécharger.

D'un point de vue code, c'est un peu plus compliqué à utiliser ...

Dans l'animation ci-dessus nous controllons une variation de teinte dans des couleurs bleutées et nous controllons aussi la luminosité générale de chacun des pixels.

Le *noise* est un algorithme qui dépend du temps, il va donc falloir lui fournir des variables qui augmentent lentement, plus ces variables augmentent longtemps, plus le résultat sera "souple" visuellement, plus elles augmentent vite plus le résultat sera "sacadé".

```c

#include <Adafruit_NeoPixel.h>
#include <SimplexNoise.h>

#define PIN        6
#define NUMPIXELS 16
Adafruit_NeoPixel ring1(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// initialiser la bibliothèque pour le noise
SimplexNoise sn;

double nx;
double x = 0.0;

double ny;
double y = 0.0;


void setup() {

  ring1.begin(); 

  // obtenir des valeurs aléatoires au lancement du programme
  x= analogRead(0)/10.;
  y= analogRead(2)/ 10.;
}

void loop() {

  // on augmente les variables x et y lentement
  x += 0.005;
  y += 0.001;

  // on parcourt tous les pixels
  for (int i = 0; i < NUMPIXELS; i++) {

    // on calcule une valeur de noise (comprise entre 0 et 1)
    nx = sn.noise(x, i); 
    // on retransforme cette valeur en une valeur comprise entre 0 et 255
    int br = map(nx * 100, -100, 100, 0, 255); 

    // on fait de même avec notre seconde valeur.
    ny = sn.noise(y, i*2);
    // on retransforme pour avoir des valeurs entre 160 et 270
    // référentiel de la roue chromatique
    int h = map(ny*100, -100, 100, 160, 270);
    // on retransforme enfin pour avoir des valeurs entre 0 et 65535
    // dans le référentiel des anneaux de leds.
    int h1 = map(h, 0, 360, 0, 65535);
    
    ring1.setPixelColor(i, ring1.gamma32(ring1.ColorHSV (h1, 255, br)));
  }
  ring1.show();   


}
```
Ici vous pouvez jouer avec différentes valeurs pour obtenir des rendus différents.
Par exemple :

- *x += 0.005;* : vous pouvez changer la valeur 0.005 par une valeur plus grande ou plus petite
- idem pour *y += 0.001;*
- *nx = sn.noise(x, i);* : essayez de remplacer *i* par *i*5* ou *i*0.25* et d'autre valeurs
- idem pour *ny = sn.noise(y, i*2);*


[**^ Home**](#contenu)

##  3. <a name='Crerdestransitions'></a>Créer des transitions

> **Cette partie explique comment les transitions fonctionnent "sous le capot".** Tout le code qu'elle détaille est aujourd'hui regroupé dans la bibliothèque *LedAnimation*, qui s'utilise beaucoup plus simplement : voir la partie [5. La bibliothèque LedAnimation](#5-la-bibliothèque-ledanimation). Ne mélangez pas les deux manières de faire dans un même programme : le code de cette partie ne doit pas être copié dans un programme qui contient `#include <LedAnimation.h>`.

Pour créer des transitions nous allons utiliser du code qu'il n'est pas nécessaire de comprendre, mais qu'il est nécessaire de savoir utiliser !

Nous allons quand même détailler un peu le code à des fins pédagogiques pour ceux qui veulent aller un peu plus loin.

L'idée est d'avoir une structure de donnée permettant de stocker les couleurs sous forme de variables et d'avoir une série de fonctions qui auront des effets directes sur un anneau de led.

Vous trouverez à la fin de cette section un exemple de code complet et fonctionnel que vous n'aurez qu'à modifier plus tard.



[**^ Home**](#contenu)

###  3.1. <a name='Desstructuresdecodessavoirutiliser'></a>Des structures de codes à savoir utiliser

####  3.1.1. <a name='Unstructurepourstockerlescouleurs'></a>Un structure pour stocker les couleurs

Une structure permet de créer un nouveau type de données. Ces données seront des vecteurs à trois composantes car les couleurs ont trois composantes que l'on soit en RGB ou en HSB.

Voici à quoi va ressembler notre structure de données :
```c
struct Vec3 {
  float c1;
  float c2;
  float c3;
  Vec3()
    : c1(0), c2(0), c3(0) {}
  Vec3(const float c1, const float c2, const float c3)
    : c1(c1), c2(c2), c3(c3) {}
};
```

Ces quelques lignes de code doivent être ajoutées tout au début de votre programme juste après avoir importé la bibliothèque adafruit pour les leds neopixel.

Cette structure va nous permettre de pouvoir définir des couleurs de cette manière :

```c
Vec3 bleu = Vec3(0, 200, 255);
Vec3 orange = Vec3(255, 105, 0);
Vec3 noir = Vec3(0, 0, 0);
Vec3 rose = Vec3(220, 0, 120);
```

Plus tard nous pourrons du coup directement utiliser les noms des couleurs pour les afficher sur nos anneaux.
Il suffit de copier/coller une ligne et de modifier les composantes à votre guise que ce soit en RGB ou en HSB.

Pour trouver des couleurs exprimées en rgb ou hsb vous pouvez vous rendre ici :
https://color.adobe.com/fr/create/color-wheel

[**^ Home**](#contenu)

####  3.1.2. <a name='Grerletemps'></a>Gérer le temps

Il faudra arriver à gérer les timing des animations pour cela nous allons exprimer tous les temps en millisecondes.

Le premier truc qu'il nous faut sont des variables capables de stocker le temps écoulé depuis le début du programme et de boucler sur un temps défini.

Ces deux lignes de code seront à copier au début de la fonction loop() :

```c
long totalTime = 5000;
long dur = millis() % totalTime;
```

*totalTime* : permet de définir le temps au bout duquel on souhaite boucler; ici 5000 ms soit 5 secondes. Vous pouvez donc changer la valeur 5000 à la valeur nécessaire pour votre animation.

*dur* : est le temps actuel nous allons l'utiliser pour le passer à nos fonction d'animation pour que celles-ci puissent s'executer dans les timings définis.

[**^ Home**](#contenu)

####  3.1.3. <a name='Desfonctionspourraliserdestransitions'></a>Des fonctions pour réaliser des transitions

Nous allons pouvoir réaliser différents type de transitions, d'une manière générale nous allons utiliser des équations mathématiques qui s'appellent des courbes de easing et qui permettent d'avoir des transitions avec des dynamiques différentes.

D'une manière générale le code d'une fonction de easing ressemble à cela :

```c
// transition linéaire d'une couleur à une autre pendant une durée donnée
void transition_lin(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    float r = map(currentTime, 0, 1000, startC.c1, endC.c1);
    float g = map(currentTime, 0, 1000, startC.c2, endC.c2);
    float b = map(currentTime, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
```
Il n'est pas nécessaire de le comprendre intégralement, mais il faut comprendre comment l'utiliser :)


Nous disposerons de différentes fonctions, mais il est possible d'en créer d'autres.

Pour avoir accès au différentes transitions vous devez copier/coller le code ci-dessous dans votre programme, tout en bas sous l'accolade fermante du *void loop(){}* :

```c

// pas de transition : une couleur fixe pendant un durée
void fixed_color(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 c) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(c.c1, c.c2, c.c3));
    }
  }
}

// transition linéaire d'une couleur à une autre pendant une durée donnée
void transition_lin(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    float r = map(currentTime, 0, 1000, startC.c1, endC.c1);
    float g = map(currentTime, 0, 1000, startC.c2, endC.c2);
    float b = map(currentTime, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}

// transitions : https://easings.net/
// transition sine
void transition_sine_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = -(cos(PI * currentTime) - 1) / 2.;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_sine_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = 1 - cos((currentTime * PI) / 2.);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_sine_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = sin((currentTime * PI) / 2);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
// Transition circ
void transition_circ_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = currentTime < 0.5 ? (1 - sqrt(1 - pow(2 * currentTime, 2))) / 2 : (sqrt(1 - pow(-2 * currentTime + 2, 2)) + 1) / 2;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_circ_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = 1 - sqrt(1 - pow(currentTime, 2));
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_circ_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  sqrt(1 - pow(currentTime - 1, 2));
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
// Transition exponentielle
void transition_expo_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  currentTime == 0
                      ? 0
                      : currentTime == 1
                               ? 1
                               : currentTime < 0.5 ? pow(2, 20 * currentTime - 10) / 2
                               : (2 - pow(2, -20 * currentTime + 10)) / 2;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_expo_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  currentTime == 1 ? 1 : 1 - pow(2, -10 * currentTime);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_expo_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =   currentTime == 0 ? 0 : pow(2, 10 * currentTime - 10);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}

```


###  3.2. <a name='Transitionsdisponibles'></a>Transitions disponibles

Une fois le code ci-dessus copié/collé, vous pouvez réaliser des transitions.

Les fonctions disponibles sont alors :
- fixed_color : pour une couleur fixe
- transition_lin : pour une transition linéaire d'une couleur à une autre.
- transition_sine_InOut
- transition_sine_In
- transition_sine_Out
- transition_circ_InOut
- transition_circ_In
- transition_circ_Out
- transition_expo_InOut
- transition_expo_In
- transition_expo_Out

Vous pouvez vous référer à cette page pour comprendre comment fonctionnent les différentes fonctions de easing : https://easings.net/


[**^ Home**](#contenu)


###  3.3. <a name='Transitionsimple'></a>Transition simple

Ici nous avons réalisé des transitions linéaires, mais il est possible d'utiliser des courbes de **easing** qui permettent de gérer des accélération et ralentissements.


Quand on a le code ci-dessus dans notre programme, on peut alors écrire :

```c
transition_lin(&ring1, NUMPIXELS, dur, 0, 2500, noir, bleu);
```

Pour créer une transition lumineuse :
  - &ring1 -> sur les leds nommées ring1
  - NUMPIXELS -> 16 leds dans notre cas - cf initialisation des leds
  - dur -> le temps actuel
  - 0 -> la transition démarre quand dur vaut 0 ms
  - 2500 -> elle se finie quand dur vaut 2500 ms
  - elle commence au noir
  - elle finie au bleu

La plupart des transitions fonctionnent de cette façon avec ces mêmes arguments à préciser entre les parenthèse.

[**^ Home**](#contenu)

###  3.4. <a name='Unprogrammecompletdetransitionspourunanneau'></a>Un programme complet de transitions pour un anneau
![](./assets/transition.gif)

```c
// la bibliothèque pour les leds
#include <Adafruit_NeoPixel.h>

// la structure de données pour stocker les couleurs
struct Vec3 {
  float c1;
  float c2;
  float c3;
  Vec3()
    : c1(0), c2(0), c3(0) {}
  Vec3(const float c1, const float c2, const float c3)
    : c1(c1), c2(c2), c3(c3) {}
};

// quelques définitions de couleurs
Vec3 bleu = Vec3(0, 200, 255);
Vec3 orange = Vec3(255, 105, 0);
Vec3 noir = Vec3(0, 0, 0);
Vec3 rose = Vec3(220, 0, 120);

// initialisation des leds
#define NUMPIXELS 16
Adafruit_NeoPixel ring1(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800); // nombre de leds, broche arduino, type de leds


void setup() {

  ring1.begin();// démarrage de l'anneau

}

void loop() {
  // gestion du temps
  long totalTime = 8000; // temps total de l'animation
  long dur = millis() % totalTime; // timing

  // créer des transitions

  // transition linéaires au bleu
  transition_lin(&ring1, NUMPIXELS, dur, 0, 2500, noir, bleu);

  // flash de couleurs fixes
  fixed_color(&ring1, NUMPIXELS, dur, 2500, 2600, noir);
  fixed_color(&ring1, NUMPIXELS, dur, 2700, 2800, bleu);
  fixed_color(&ring1, NUMPIXELS, dur, 2900, 3000, noir);
  fixed_color(&ring1, NUMPIXELS, dur, 3000, 3100, rose);
  fixed_color(&ring1, NUMPIXELS, dur, 3100, 3200, noir);
  fixed_color(&ring1, NUMPIXELS, dur, 3200, 3300, rose);
  fixed_color(&ring1, NUMPIXELS, dur, 3300, 3400, bleu);
  fixed_color(&ring1, NUMPIXELS, dur, 3400, 3500, rose);
  fixed_color(&ring1, NUMPIXELS, dur, 3500, 4000, noir);
  // flashs rapides (on utilise une boucle for pour répéter plusieures fois un flash) sur une durée totale d'une seconde
  for (int i = 0 ; i < 20 ; i += 4) {
    fixed_color(&ring1, NUMPIXELS, dur, 4000 + i * 50, 4000 + (i + 1) * 50, bleu);
    fixed_color(&ring1, NUMPIXELS, dur, 4000 + (i + 2) * 50, 4000 + (i + 3) * 50, noir);
  }
  //retour au noir
  transition_sine_Out(&ring1, NUMPIXELS, dur, 5000, 7500, bleu, noir);
  fixed_color(&ring1, NUMPIXELS, dur, 7500, 8000, noir);

  ring1.show();


}

// pas de transition : une couleur fixe pendant un durée
void fixed_color(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 c) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(c.c1, c.c2, c.c3));
    }
  }
}

// transition linéaire d'une couleur à une autre pendant une durée donnée
void transition_lin(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    float r = map(currentTime, 0, 1000, startC.c1, endC.c1);
    float g = map(currentTime, 0, 1000, startC.c2, endC.c2);
    float b = map(currentTime, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}

// transitions : https://easings.net/
// transition sine
void transition_sine_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = -(cos(PI * currentTime) - 1) / 2.;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_sine_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = 1 - cos((currentTime * PI) / 2.);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_sine_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = sin((currentTime * PI) / 2);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
// Transition circ
void transition_circ_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = currentTime < 0.5 ? (1 - sqrt(1 - pow(2 * currentTime, 2))) / 2 : (sqrt(1 - pow(-2 * currentTime + 2, 2)) + 1) / 2;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_circ_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t = 1 - sqrt(1 - pow(currentTime, 2));
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_circ_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  sqrt(1 - pow(currentTime - 1, 2));
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
// Transition exponentielle
void transition_expo_InOut(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  currentTime == 0
               ? 0
               : currentTime == 1
               ? 1
               : currentTime < 0.5 ? pow(2, 20 * currentTime - 10) / 2
               : (2 - pow(2, -20 * currentTime + 10)) / 2;
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_expo_Out(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =  currentTime == 1 ? 1 : 1 - pow(2, -10 * currentTime);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}
void transition_expo_In(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, Vec3 startC, Vec3 endC) {
  if (t > startT && t < endT) {
    float currentTime = map(t, startT, endT, 0, 1000) / 1000.;
    float t =   currentTime == 0 ? 0 : pow(2, 10 * currentTime - 10);
    float r = map(t * 1000, 0, 1000, startC.c1, endC.c1);
    float g = map(t * 1000, 0, 1000, startC.c2, endC.c2);
    float b = map(t * 1000, 0, 1000, startC.c3, endC.c3);
    for (int i = 0; i < n ; i++) {
      strip->setPixelColor(i, strip->Color(r, g, b));
    }
  }
}

```
[**^ Home**](#contenu)

###  3.5. <a name='Alternerdestransitionsdecouleurspleinesetdesanimationspixelparpixel'></a>Alterner des transitions de couleurs pleines et des animations pixel par pixel

En vous basant sur la manière dont les transitions ci-dessus sont écrites il devrait être possible d'écrire des animations spécifiques comme vues dans la partie "programmation avancée" !

Par exemple en considérant cette fonction générique on peut facilement l'adapter  pour exécuter le code souhaité :
```c
void animation_specifique (Adafruit_NeoPixel *strip, int n, float t, float startT, float endT) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);



    /*
    * Ecrire ici du code spécifique à votre animation
    * vous pouvez notament utiliser le mode HSB
    */
    
  }
}
```

Ici pour réaliser une animation de dégradé radial en rotation !

```c
void animation_radiale(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    int ledsOffset = map(currentTime, 0, 1000, 0, n * 8); // 8 représenter le nombre de tours pendant la durée de l'animation
    for (int i = 0 ; i < n ; i++) {
      float teinteHSB = map(i, 0, n, 100, 235); // on veut une teinte entre 100 et 235 pour notre dégradé 
      float teinteLeds = map(teinteHSB, 0, 360, 0, 65535); // on transforme dans le référentiel led 
      strip->setPixelColor((i + ledsOffset) % n, strip->gamma32(strip->ColorHSV(teinteLeds, 255, 255))); // on applique la couleur
    }
  }
}
``` 
Ici pour réaliser une fonction à partir de l'exemple du Noise (ici chatoiement), où `x` et `y` sont incrémentés lentement dans la `loop()` :
```c
void chatoiement(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, float h1, float h2) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    x += 0.005; // x et y n'incrémentent que pendant l'animation
    y += 0.001;
    for (int i = 0; i < n; i++) {
      nx = sn.noise(x, i);
      int valeur = map(nx * 100, -100, 100, 0, 255);  //la valeur des leds chatoie entre 0 et 255
      ny = sn.noise(y, i * 2);
      int teinte = map(ny * 100, -100, 100, h1, h2);                                   //la teinte est entre les valeurs h1 et h2 dans les arguments de la fonction
      int teinte1 = map(teinte, 0, 360, 0, 65535);                                     // on transforme dans le référentiel led
      strip->setPixelColor(i, strip->gamma32(strip->ColorHSV(teinte1, 255, valeur)));  // on applique la couleur
    }
  }
}
```

Ici à partir de la fonction précédente de chatoiement pour réaliser une transition dans la valeur ( = luminosité) totale de l'anneau afin d'éteindre ou d'allumer l'anneau dans le chatoiement :
```c
void chatoiement_valeur(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, float h1, float h2, float valeur1, float valeur2) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    x += 0.005; // x et y n'incrémentent que pendant l'animation
    y += 0.001;
    for (int i = 0; i < n; i++) {
      nx = sn.noise(x, i);
      float valeur = map(currentTime, 0, 1000, valeur1, valeur2);     //la valeur passe de valeur1 à valeur2 pendant la durée de la transition
      float noiseValeur = map(nx * 100, -100, 100, 0, 1000) / 1000.;  //on crée un noise entre 0 et 1 pour la valeur finale
      ny = sn.noise(y, i * 2);
      int teinte = map(ny * 100, -100, 100, h1, h2);  //la teinte est entre les valeurs h1 et h2 dans les arguments de la fonction
      int teinte1 = map(teinte, 0, 360, 0, 65535);
      strip->setPixelColor(i, strip->gamma32(strip->ColorHSV(teinte1, 255, noiseValeur * valeur)));  // on applique la couleur avec la valeur qui chatoie et qui passe de valeur1 à valeur2
    }
  }
}

```

Ici à partir de la fonction précédente de chatoiement pour réaliser une transition de la couleur ( = teinte) afin de changer la couleur dans le chatoiement :
```c
void chatoiement_color(Adafruit_NeoPixel *strip, int n, float t, float startT, float endT, float h_debut_1, float h_debut_2, float h_fin_1, float h_fin_2) {
  if (t > startT && t < endT) {
    int currentTime = map(t, startT, endT, 0, 1000);
    x += 0.005; // x et y n'incrémentent que pendant l'animation
    y += 0.001;
    for (int i = 0; i < n; i++) {
      nx = sn.noise(x, i);
      int valeur = map(nx * 100, -100, 100, 0, 255);  //la valeur des leds chatoie entre 0 et 255
      ny = sn.noise(y, i * 2);
      int h1 = map(currentTime, 0, 1000, h_debut_1, h_fin_1);
      int h2 = map(currentTime, 0, 1000, h_debut_2, h_fin_2);
      int teinte = map(ny * 100, -100, 100, h1, h2);  //
      int teinteFinale = map(teinte, 0, 360, 0, 65535);
      strip->setPixelColor(i, strip->gamma32(strip->ColorHSV(teinteFinale, 255, valeur)));  // on applique la couleur avec la valeur qui chatoie et qui passe de valeur1 à valeur2
    }
  }
}
```

[**^ Home**](#contenu)

##  4. <a name='Brancheretassignerplusieursanneaux'></a>Brancher et assigner plusieurs anneaux

###  4.1. <a name='Deuxanneauxalimentationpararduino'></a>Deux anneaux : alimentation par arduino

Pour brancher plusieurs anneaux en même temps, vous pouvez suivre le schéma de cablage suivant :

![](./assets/fritzing_neopixel_2.PNG)

Nous avons donc deux anneaux branchés sur les broches 6 et 9,

Ensuite il nous reste à adapter le reste du code pour afficher des choses sur les deux anneaux en passant le nom de l'anneau aux fonctions d'animation :)

###  4.2. <a name='Deuxanneauxexemplecomplet'></a>Deux anneaux : exemple complet

> Le même principe avec la bibliothèque *LedAnimation* : exemple [08_deux_anneaux](examples/08_deux_anneaux/08_deux_anneaux.ino).



[**^ Home**](#contenu)

###  4.3. <a name='Troisanneauxalimentationexterne'></a>Trois anneaux : alimentation externe

Pour ajouter une troisième source de lumière il faudra avoir recours à une alimentation externe pour avoir plus de courant disponible. Voici le schéma de branchement qui vous permettra de réaliser le circuit électrique nécessaire.

![](./assets/fritzing_neopixel_3.PNG)

Normalement en vous inspirant du code pour deux anneaux vous devriez réussir à l'adapter pour 3 anneaux, car vous savez déjà beaucoup de choses !

Pour dimensionner une alimentation il faut compter qu'une led consomme au maximum 60mA lorsqu'elle est allumée en blanc. Théoriquement si on allume toutes les leds d'un anneau en blanc on consomme donc 0,96 A. Pour deux anneaux 1,92 A et pour 3 anneaux.


[**^ Home**](#contenu)


##  5. <a name='LabibliothqueLedAnimation'></a>La bibliothèque LedAnimation

La bibliothèque *LedAnimation* regroupe dans un seul fichier, [src/LedAnimation.h](src/LedAnimation.h), les principes détaillés dans les parties précédentes : vous n'avez plus besoin de copier/coller de longues fonctions dans vos programmes, ni de passer une longue liste d'arguments à chacune.

Une animation s'écrit sur une ligne, en enchaînant des fonctions avec des points :

```c
ring1.transition(noir, bleu).from(0).to(2500).ease(SIN_IN_OUT);
```

- *ring1* -> sur les leds nommées ring1
- *transition(noir, bleu)* -> l'animation à jouer
- *.from(0).to(2500).ease(SIN_IN_OUT)* -> les réglages, dans l'ordre que vous voulez. Ceux que vous n'écrivez pas gardent leur valeur par défaut.

L'animation la plus courte possible est donc `ring1.chatoiement();`

[**^ Home**](#contenu)

###  5.1. <a name='Installationetexemples'></a>Installation et exemples

- installer la bibliothèque *Adafruit NeoPixel* depuis le gestionnaire de bibliothèques (cf. [1.1](#11-installation-de-la-bibliothèque))
- télécharger ce dépôt en zip : bouton vert *Code* puis *Download ZIP*

- dans arduino, menu *Croquis* -> *Inclure une bibliothèque* -> *Ajouter la bibliothèque .ZIP* et choisir le fichier téléchargé

![](./assets/Import_zip.PNG)

Les exemples sont alors disponibles dans le menu *Fichier* -> *Exemples* -> *LedAnimation*. Ils sont commentés ligne par ligne et numérotés du plus simple au plus avancé :

| exemple | contenu |
|---|---|
| [01_premiere_animation](examples/01_premiere_animation/01_premiere_animation.ino) | le programme le plus court possible, expliqué ligne par ligne |
| [02_transitions](examples/02_transitions/02_transitions.ino) | placer des transitions et des couleurs fixes dans le temps, répéter avec une boucle for |
| [03_dynamiques](examples/03_dynamiques/03_dynamiques.ino) | comparer les dynamiques (easing) sur les deux moitiés de l'anneau |
| [04_selection_de_leds](examples/04_selection_de_leds/04_selection_de_leds.ino) | n'utiliser qu'une partie des leds : sélections toutes prêtes, intervalle, liste de numéros |
| [05_animation_radiale](examples/05_animation_radiale/05_animation_radiale.ino) | le dégradé qui tourne : teintes, nombre de tours, sens de rotation |
| [06_chatoiement](examples/06_chatoiement/06_chatoiement.ino) | le chatoiement : teintes, changement de teinte, vitesse, allumage et extinction |
| [07_sunrise](examples/07_sunrise/07_sunrise.ino) | une transition led par led |
| [08_deux_anneaux](examples/08_deux_anneaux/08_deux_anneaux.ino) | synchroniser deux anneaux |
| [09_animation_perso](examples/09_animation_perso/09_animation_perso.ino) | écrire ses propres animations et les rendre réglables |
| [10_fondu_enchaine](examples/10_fondu_enchaine/10_fondu_enchaine.ino) | passer en douceur du chatoiement à une autre animation, commencer la timeline à l'instant de son choix |

[**^ Home**](#contenu)

###  5.2. <a name='Structuredunprogramme'></a>Structure d'un programme

- `#include <LedAnimation.h>` tout en haut
- vos couleurs : `Vec3 bleu = Vec3(0, 200, 255);` (rouge, vert, bleu entre 0 et 255, cf. [3.1.1](#311-un-structure-pour-stocker-les-couleurs))
- `LedRing ring1(16, 6);` : un anneau de 16 leds sur la broche 6. C'est un *Adafruit_NeoPixel* : `ring1.setPixelColor()`, `ring1.ColorHSV()` etc. vus dans les parties 1 et 2 fonctionnent toujours.
- `ring1.begin();` dans le *setup()*
- `timeline(5000);` au début du *loop()* : le temps total de l'animation en millisecondes, qui boucle. Cela remplace les variables *totalTime* et *dur*.
- vos animations, une par ligne
- `ring1.show();` à la fin du *loop()*

Pour plusieurs anneaux, on ajoute une ligne `LedRing ring2(16, 9);`, un `ring2.begin();` et un `ring2.show();` : tous les anneaux partagent la même timeline.

Pour commencer l'animation ailleurs qu'au début pendant vos tests : `timeline_goto(8000);` dans le *setup()*, cf. [5.7](#57-tester-une-partie-de-lanimation).

[**^ Home**](#contenu)

###  5.3. <a name='Lesanimations'></a>Les animations

| animation | effet | réglages spécifiques |
|---|---|---|
| `fixed_color(couleur)` | une couleur fixe | |
| `transition(couleur1, couleur2)` | passe d'une couleur à une autre, toutes les leds en même temps | |
| `sunrise(couleur1, couleur2)` | passe d'une couleur à une autre led par led, en partant de la led 0 et en faisant le tour de l'anneau des deux côtés à la fois | |
| `animation_radiale()` | un dégradé de teintes qui tourne | `.hue(100, 235)` `.turns(8)` |
| `chatoiement()` | luminosité et teinte de chaque led ondulent grâce au noise | `.hue(160, 270)` `.hueTo()` `.speed(1)` |
| `play(fonction)` | votre propre animation, cf. [5.8](#58-ecrire-sa-propre-animation) | tous |

Les valeurs entre parenthèses dans la dernière colonne sont les valeurs par défaut.

[**^ Home**](#contenu)

###  5.4. <a name='Lesrglages'></a>Les réglages

Ces réglages fonctionnent avec toutes les animations :

| réglage | effet | par défaut |
|---|---|---|
| `.from(ms)` | début de l'animation en millisecondes | 0 |
| `.to(ms)` | fin de l'animation en millisecondes | la fin de la timeline |
| `.ease(dynamique)` | LIN, SIN_IN_OUT, SIN_IN, SIN_OUT, CIRC_IN_OUT, CIRC_IN, CIRC_OUT, EXPO_IN_OUT, EXPO_IN, EXPO_OUT (cf. https://easings.net/) | LIN |
| `.leds(...)` | n'utiliser qu'une partie des leds, cf. [5.5](#55-choisir-les-leds) | toutes |
| `.value(debut, fin)` | la luminosité générale au début et à la fin, entre 0 et 255, pour allumer ou éteindre progressivement n'importe quelle animation | 255, 255 |
| `.opacity(debut, fin)` | l'opacité au début et à la fin, entre 0 (invisible) et 255 (recouvre tout), pour un fondu enchaîné avec l'animation écrite au-dessus dans le programme | 255, 255 |
| `.dithering(true)` | adoucit les variations très lentes : chaque led change de niveau à un moment différent de ses voisines (cf. [5.9](#59-les-pièges-à-éviter)) | `false` |

Ceux-ci ne sont utilisés que par certaines animations (cf. le tableau précédent) et par les vôtres :

| réglage | effet | par défaut |
|---|---|---|
| `.hue(h1, h2)` | les teintes utilisées, entre 0 et 360 | selon l'animation |
| `.hueTo(h1, h2)` | les teintes à la fin de l'animation, pour changer de couleur en cours de route | les mêmes que `.hue()` |
| `.turns(nombre)` | le nombre de tours pendant l'animation ; un nombre négatif tourne dans l'autre sens | 8 |
| `.speed(vitesse)` | 2 = deux fois plus vite, 0.5 = deux fois plus lent | 1 |
| `.colors(couleur1, couleur2)` | deux couleurs, pour vos propres animations | noir, noir |

Quelques exemples :

```c
ring1.fixed_color(rose).from(2500).to(2600);                   // un flash de 100 ms
ring1.transition(noir, bleu).to(2500).ease(EXPO_IN);           // de 0 à 2,5 secondes
ring1.sunrise(noir, orange).from(1000).to(4000);               // led par led
ring1.animation_radiale().hue(0, 60).turns(-2).ease(SIN_OUT);  // pendant toute la timeline, à l'envers
ring1.chatoiement().to(3000).value(0, 255);                    // le chatoiement s'allume
ring1.chatoiement().from(3000).hueTo(0, 60).speed(2);          // puis change de teinte, deux fois plus vite
```

Entre deux animations, s'il y a un "trou" dans le temps, les leds gardent leur dernière couleur. Si deux animations se jouent en même temps sur les mêmes leds, c'est la dernière écrite dans le programme qui gagne.

Sauf si on lui donne une opacité avec `.opacity()` : elle se mélange alors avec celle écrite au-dessus d'elle, ce qui permet de passer en douceur d'une animation à une autre, cf. [5.6](#56-passer-en-douceur-dune-animation-à-une-autre).

[**^ Home**](#contenu)

###  5.5. <a name='Choisirlesleds'></a>Choisir les leds

Par défaut une animation utilise toutes les leds. `.leds()` permet de n'en utiliser qu'une partie, de trois manières :

```c
ring1.transition(noir, bleu).leds(EVEN);             // une sélection toute prête
ring1.transition(noir, bleu).leds(4, 11);            // de la led 4 à la led 11
ring1.transition(noir, bleu).leds({ 0, 4, 5, 9 });   // une liste de numéros, entre accolades

int croix[] = { 0, 4, 8, 12 };                       // une liste rangée dans une variable ...
ring1.transition(noir, bleu).leds(croix);            // ... pour la réutiliser
```

Les sélections toutes prêtes :

| sélection | leds utilisées |
|---|---|
| `FULL` | toutes (valeur par défaut) |
| `EVEN` | les leds paires : 0, 2, 4 ... |
| `ODDS` | les leds impaires : 1, 3, 5 ... |
| `FIRST_HALF` | la première moitié de l'anneau |
| `SECOND_HALF` | la seconde moitié de l'anneau |

Les leds sont numérotées à partir de 0 : un anneau de 16 leds va de 0 à 15. Les leds qui ne sont pas sélectionnées ne sont pas modifiées : on peut donc jouer deux animations différentes en même temps sur deux parties du même anneau.

```c
ring1.chatoiement().hue(0, 40).leds(FIRST_HALF);
ring1.chatoiement().hue(160, 270).leds(SECOND_HALF);
```

Une liste de numéros ne peut contenir que des numéros entre 0 et 255.

[**^ Home**](#contenu)

###  5.6. <a name='Passerendouceurduneanimationuneautre'></a>Passer en douceur d'une animation à une autre

Quand une animation se termine et qu'une autre commence, le changement est instantané. C'est rarement un problème entre deux transitions de couleurs (la seconde repart de la couleur d'arrivée de la première), mais cela se voit quand on passe du chatoiement à un dégradé qui tourne ou à une couleur fixe : l'image saute d'un coup.

Le réglage `.opacity(debut, fin)` permet de faire un *fondu enchaîné* : pendant quelques secondes les deux animations se jouent en même temps, et l'une s'efface progressivement pour laisser voir l'autre.

- `.opacity(255, 0)` : l'animation est entièrement visible au début, invisible à la fin. Elle s'efface.
- `.opacity(0, 255)` : l'inverse. Elle apparaît.

Une animation avec une opacité se mélange avec ce qui est déjà affiché sur les leds, c'est-à-dire avec l'animation écrite **au-dessus d'elle dans le programme**. On écrit donc toujours deux lignes : d'abord l'animation du dessous, puis celle du dessus avec `.opacity()`.

```c
void loop() {
  timeline(18000);

  // de 0 à 6 secondes : le chatoiement seul
  ring1.chatoiement().to(6000);

  // de 6 à 9 secondes : fondu du chatoiement vers le dégradé qui tourne
  ring1.animation_radiale().from(6000).to(15000);             // dessous : le dégradé commence, il dure jusqu'à 15 secondes
  ring1.chatoiement().from(6000).to(9000).opacity(255, 0);    // dessus : le chatoiement s'efface en 3 secondes

  // de 9 à 12 secondes : le dégradé seul (la ligne animation_radiale() continue)

  // de 12 à 15 secondes : fondu du dégradé vers le chatoiement
  ring1.chatoiement().from(12000).to(15000).opacity(0, 255);  // dessus : le chatoiement réapparaît en 3 secondes

  // de 15 à 18 secondes : le chatoiement seul
  ring1.chatoiement().from(15000);

  ring1.show();
}
```

A retenir :

- **il faut toujours une animation en dessous**, écrite avant, et active pendant toute la durée du fondu. Sans elle, l'animation se mélange avec sa propre image précédente et le fondu est beaucoup trop rapide.
- **mettez le chatoiement au-dessus** et l'autre animation en dessous. Le chatoiement n'a ni début ni fin : on peut le couper en plusieurs lignes (seul, puis en fondu) sans que cela se voie. Un dégradé qui tourne, une transition ou un sunrise recommencent au début à chaque nouvelle ligne : il vaut mieux les écrire en une seule ligne qui couvre le fondu et la suite, comme `animation_radiale()` dans l'exemple.
- `.opacity()` fonctionne avec toutes les animations, y compris les vôtres, et se combine avec les autres réglages : `.ease(SIN_IN_OUT)` pour un fondu qui démarre et se termine en douceur, `.leds(FIRST_HALF)` pour ne fondre qu'une partie de l'anneau.
- **ne confondez pas avec `.value()`** : `.value(255, 0)` éteint l'animation vers le noir, `.opacity(255, 0)` la rend transparente et laisse voir celle du dessous.

L'exemple [10_fondu_enchaine](examples/10_fondu_enchaine/10_fondu_enchaine.ino) reprend ce principe et y ajoute un fondu vers une couleur fixe.

[**^ Home**](#contenu)

###  5.7. <a name='Testerunepartiedelanimation'></a>Tester une partie de l'animation

Avec une animation d'une minute, attendre 50 secondes à chaque téléversement pour vérifier la fin devient vite pénible. Deux fonctions déplacent la *tête de lecture*, c'est-à-dire l'instant de la timeline qui est en train d'être joué :

| fonction | effet |
|---|---|
| `timeline_goto(50000);` | place la tête de lecture à 50 secondes. L'animation continue ensuite normalement à partir de là, puis reprend à 0 quand elle arrive au bout de la timeline |
| `timeline_reset();` | ramène la tête de lecture à 0 : c'est la même chose que `timeline_goto(0);` |

Pour tester, on écrit `timeline_goto()` dans le *setup()* :

```c
void setup() {
  ring1.begin();
  timeline_goto(50000);  // pour les tests : on commence à 50 secondes
}
```

Au téléversement, et à chaque appui sur le bouton *reset* de la carte, l'animation commence alors à 50 secondes. Une fois les tests terminés, supprimez la ligne (ou mettez `//` devant) pour que l'animation reparte du début.

Ces fonctions servent aussi à déclencher l'animation avec un bouton ou un capteur. Dans le *loop()* elles doivent toujours être dans un `if` : écrites telles quelles, elles seraient appelées à chaque tour et la tête de lecture resterait bloquée au même instant.

```c
void setup() {
  ring1.begin();
  pinMode(2, INPUT_PULLUP);  // un bouton entre la broche 2 et GND
}

void loop() {
  timeline(60000);
  if (digitalRead(2) == LOW) timeline_reset();  // bouton appuyé : on recommence au début
  // ... vos animations
  ring1.show();
}
```

Tous les anneaux partagent la même timeline : ils sont donc tous déplacés en même temps. Le chatoiement, lui, ne dépend pas de la tête de lecture : son ondulation continue simplement là où elle en était.

[**^ Home**](#contenu)

###  5.8. <a name='Ecriresapropreanimation'></a>Ecrire sa propre animation

Une animation est une simple fonction qui donne une couleur aux leds. Vous pouvez écrire la vôtre directement dans votre programme (au-dessus du *setup()*), sans toucher à la bibliothèque :

```c
// un arc-en-ciel qui s'allume
void arc_en_ciel(Anim &a) {
  float luminosite = a.mix(0, 255);      // de 0 à 255 pendant l'animation
  for (int i = 0; i < a.n; i++) {        // pour chaque led
    float teinte = 360. * i / a.n;       // une teinte qui dépend du numéro de la led
    a.pixel(i, hsv(teinte, 255, luminosite));
  }
}
```

puis la jouer avec `play()`. Tous les réglages restent utilisables :

```c
ring1.play(arc_en_ciel).from(0).to(3000).ease(SIN_IN).leds(FIRST_HALF);
```

Une animation s'écrit toujours sous la forme `void nom(Anim &a) { ... }`. Dans la fonction, *a* donne accès à :

| | |
|---|---|
| `a.n` | le nombre de leds |
| `a.t` | l'avancement de l'animation, de 0 (début) à 1 (fin). La dynamique `.ease()` est déjà appliquée |
| `a.ms` | le temps écoulé depuis le début de l'animation, en millisecondes |
| `a.mix(x, y)` | un nombre qui va de x à y pendant l'animation (fonctionne aussi avec deux couleurs *Vec3*) |
| `a.pixel(i, couleur)` | donner une couleur à la led numéro i |
| `a.fill(couleur)` | donner une couleur à toutes les leds |

Une couleur s'écrit soit avec un *Vec3* (rouge, vert, bleu), soit avec `hsv(teinte, saturation, luminosité)` : teinte de 0 à 360, saturation et luminosité de 0 à 255.

Les réglages `.from()` `.to()` `.ease()` `.leds()` `.value()` et `.opacity()` sont appliqués automatiquement : il n'y a rien à écrire dans la fonction pour qu'ils fonctionnent. Les autres réglages servent à transmettre des valeurs à votre fonction, pour la rendre réglable sans la modifier :

| réglage | dans la fonction |
|---|---|
| `.colors(c1, c2)` | `a.color1` `a.color2` |
| `.hue(h1, h2)` | `a.hue1` `a.hue2` |
| `.hueTo(h1, h2)` | `a.hueTo1` `a.hueTo2` |
| `.turns(k)` | `a.nTurns` |
| `.speed(k)` | `a.speedK` |

Par exemple :

```c
// un clignotement entre les deux couleurs données avec .colors()
void clignotement(Anim &a) {
  if ((a.ms / 150) % 2 == 0) {   // une alternance toutes les 150 millisecondes
    a.fill(a.color1);
  } else {
    a.fill(a.color2);
  }
}
```

```c
ring1.play(clignotement).from(3000).to(5000).colors(rose, noir);
ring1.play(clignotement).from(5000).to(7000).colors(blanc, noir).leds(EVEN);
```

L'exemple [09_animation_perso](examples/09_animation_perso/09_animation_perso.ino) contient ces deux animations et une troisième plus avancée (une comète). Les animations de la bibliothèque sont écrites exactement de cette manière dans la partie 6 du fichier [src/LedAnimation.h](src/LedAnimation.h) : vous pouvez les copier dans votre programme, les renommer et les modifier.

[**^ Home**](#contenu)

###  5.9. <a name='Lespigesviter'></a>Les pièges à éviter

- **Les temps s'écrivent en millisecondes, directement.** `.to(2.5)` ne veut pas dire 2,5 secondes mais 2 millisecondes : écrivez `.to(2500)`. Et écrivez `timeline(60000)` plutôt que `timeline(60 * 1000)` : sur une carte arduino uno ce calcul dépasse le plus grand nombre entier possible et l'animation ne se jouera pas.
- **Une ligne = une animation.** Ne rangez pas une animation dans une variable (`Anim a = ring1.transition(...)`) : elle se joue à la fin de sa ligne, au point-virgule.
- **`(Anim &a)` avec le "&"** quand vous écrivez votre propre animation. Sans lui, le programme peut se téléverser sans erreur sur une carte uno mais l'animation ne fonctionnera pas.
- **Ne mélangez pas avec le code des parties 3 et 4.** Un programme qui contient `#include <LedAnimation.h>` ne doit pas contenir aussi la structure *Vec3*, les variables *LIN*, *SIN_IN* ... ou les anciennes fonctions `transition(LIN, &ring1, NUMPIXELS, ...)` : la compilation échouerait.
- **`ring1.show()` à la fin du *loop()*** : sans lui rien ne s'allume.
- **`.opacity()` a besoin d'une animation en dessous**, écrite avant elle et active en même temps (cf. [5.6](#56-passer-en-douceur-dune-animation-à-une-autre)).
- **`timeline_goto()` dans le *loop()* doit être dans un `if`**, sinon l'animation reste figée (cf. [5.7](#57-tester-une-partie-de-lanimation)). Et pensez à l'enlever du *setup()* après vos tests.

[**^ Home**](#contenu)

###  5.10. <a name='Diffrencesaveclecodedesparties3et4'></a>Différences avec le code des parties 3 et 4

Si vous adaptez un ancien programme :

| avant | maintenant |
|---|---|
| `Adafruit_NeoPixel ring1(NUMPIXELS, 6, NEO_GRB + NEO_KHZ800);` | `LedRing ring1(16, 6);` |
| `long totalTime = 5000; long dur = millis() % totalTime;` | `timeline(5000);` |
| `transition(SIN_OUT, &ring1, NUMPIXELS, dur, 0, 2500, noir, bleu);` | `ring1.transition(noir, bleu).from(0).to(2500).ease(SIN_OUT);` |
| `fixed_color(&ring1, NUMPIXELS, dur, 0, 500, rose);` | `ring1.fixed_color(rose).from(0).to(500);` |
| `animation_radiale(LIN, &ring1, NUMPIXELS, dur, 0, 5000, 100, 235);` | `ring1.animation_radiale().from(0).to(5000).hue(100, 235);` |
| `chatoiement(LIN, &ring1, NUMPIXELS, dur, 0, 5000, 160, 270);` | `ring1.chatoiement().from(0).to(5000).hue(160, 270);` |
| `chatoiement_valeur(..., 160, 270, 0, 255);` | `ring1.chatoiement().hue(160, 270).value(0, 255);` |
| `chatoiement_color(..., 160, 255, 0, 60);` | `ring1.chatoiement().hue(160, 255).hueTo(0, 60);` |

Le rendu n'est pas strictement identique :

- le chatoiement n'a plus besoin de la bibliothèque *SimplexNoise* : un noise est inclus. Son dessin est un peu différent, et sa vitesse ne dépend plus de la rapidité de la carte : elle se règle avec `.speed()`.
- la correction gamma (cf. [1.4](#14-le-mode-de-couleur-hsb)) est appliquée à toutes les animations, y compris `fixed_color` : une couleur fixe et la fin d'une transition vers cette couleur sont donc identiques.
- une led n'a que 256 niveaux par couleur : dans une variation très lente de luminosité (plusieurs minutes), on voit chaque changement de niveau. Le *dithering* l'adoucit, il est désactivé par défaut : ajoutez `.dithering(true)` à une animation, ou `ring1.dithering(true);` dans le `setup()` pour toutes les animations d'un anneau. Chaque led arrondit alors sa valeur à un moment différent de ses voisines (*dithering*). Dans une couleur très sombre, deux leds voisines peuvent donc avoir un niveau d'écart ; avec un diffuseur cela ne se voit pas.
- une animation est active dès l'instant `.from()` inclus, jusqu'à l'instant `.to()` exclu : deux animations qui se suivent s'enchaînent sans image perdue.

[**^ Home**](#contenu)
