// 10 - Fondu enchaîné et tête de lecture
//
// Deux outils :
//
// 1. .opacity(debut, fin) pour passer en douceur d'une animation à une autre.
//    Jusqu'ici, quand deux animations se jouent en même temps sur les mêmes leds,
//    la dernière écrite cache complètement l'autre. Avec .opacity() elle devient
//    plus ou moins transparente : 0 = invisible, 255 = elle recouvre tout.
//    On superpose donc deux animations pendant quelques secondes :
//      - celle du dessous, écrite en premier
//      - celle du dessus, écrite ensuite, avec .opacity()
//
// 2. timeline_goto(instant) pour commencer l'animation à l'instant de son choix,
//    et tester une partie sans attendre tout ce qui précède.
//
// Branchement : un anneau de 16 leds, "data in" sur la broche 6.

#include <LedAnimation.h>

Vec3 orange = Vec3(255, 90, 0);

LedRing ring1(16, 6);

void setup() {
  ring1.begin();

  // Pour travailler sur la fin de l'animation, enlevez les "//" de la ligne
  // suivante : au téléversement, et à chaque appui sur le bouton reset de la
  // carte, l'animation commencera à 13 secondes au lieu de 0.
  // (elle reprend ensuite à 0 quand elle arrive au bout de la timeline)
  //timeline_goto(13000);
}

void loop() {
  timeline(24000);

  // --- de 0 à 6 secondes : le chatoiement seul ---
  ring1.chatoiement().to(6000);

  // --- de 6 à 9 secondes : fondu du chatoiement vers le dégradé qui tourne ---
  // Dessous : le dégradé qui tourne. Il commence ici et continue jusqu'à 15 secondes.
  ring1.animation_radiale().from(6000).to(15000).turns(6);
  // Dessus : le chatoiement continue, mais son opacité descend de 255 à 0.
  // Il s'efface et laisse apparaître le dégradé.
  ring1.chatoiement().from(6000).to(9000).opacity(255, 0);

  // --- de 9 à 12 secondes : le dégradé seul ---
  // Rien à écrire : c'est la ligne animation_radiale() ci-dessus qui continue.

  // --- de 12 à 15 secondes : fondu du dégradé vers le chatoiement ---
  // Le chatoiement revient par-dessus : son opacité monte de 0 à 255.
  //   .ease(SIN_IN_OUT)   le fondu démarre et se termine en douceur
  ring1.chatoiement().from(12000).to(15000).opacity(0, 255).ease(SIN_IN_OUT);

  // --- de 15 à 18 secondes : le chatoiement seul ---
  ring1.chatoiement().from(15000).to(18000);

  // --- de 18 à 21 secondes : fondu du chatoiement vers une couleur fixe ---
  ring1.fixed_color(orange).from(18000).to(24000);
  ring1.chatoiement().from(18000).to(21000).opacity(255, 0);

  // --- de 21 à 24 secondes : fondu de la couleur fixe vers le chatoiement ---
  // (la couleur fixe est toujours en dessous : elle dure jusqu'à la fin)
  // L'animation recommence ensuite à 0 avec le chatoiement : la boucle ne se voit pas.
  ring1.chatoiement().from(21000).opacity(0, 255);

  ring1.show();
}

// A savoir :
// - mettez le chatoiement au-dessus, et l'autre animation en dessous. Le
//   chatoiement n'a ni début ni fin : on peut le couper en plusieurs lignes sans
//   que cela se voie. Ce n'est pas le cas d'un dégradé qui tourne ou d'une
//   transition, qui recommencent au début à chaque nouvelle ligne.
// - il faut toujours une animation en dessous pendant toute la durée du fondu.
//   Sans elle, l'animation se mélange avec sa propre image précédente et le
//   fondu est beaucoup trop rapide.
// - .opacity() fonctionne avec toutes les animations, y compris les vôtres
//   (cf. l'exemple 09), et se combine avec .ease() et .leds().
// - .value() éteint une animation vers le noir ; .opacity() la rend transparente
//   pour laisser voir ce qu'il y a en dessous.
// - timeline_reset(); ramène la tête de lecture à 0 : c'est la même chose que
//   timeline_goto(0). Par exemple pour relancer l'animation avec un bouton
//   branché sur la broche 2 (avec pinMode(2, INPUT_PULLUP); dans le setup()),
//   on écrit dans le loop(), juste après timeline() :
//     if (digitalRead(2) == LOW) timeline_reset();
