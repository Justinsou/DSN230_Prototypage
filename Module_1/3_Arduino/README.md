# Cours 3 — Arduino : minuteur de course

## L'exercice

Passage de MakeCode à l'IDE Arduino pour programmer la Circuit Playground Express en C++ avec la librairie `Adafruit_CircuitPlayground`.

## Ce que j'ai fait

Un **minuteur visuel de 30 secondes** qui utilise l'anneau de LED comme barre de progression :

- Au démarrage, les 10 LED sont vertes. Elles s'éteignent une à une au fur et à mesure que le temps passe.
- Quand le temps est écoulé, l'anneau clignote en rouge avec un son d'alarme pendant environ 3 secondes, puis le minuteur recommence.
- On peut **remettre le minuteur à zéro** à tout moment avec un des deux boutons de la carte (petit bip de confirmation).
- Le code utilise `millis()` plutôt que `delay()` pour mesurer le temps. La carte peut donc continuer de lire les boutons pendant que le minuteur tourne.

## Ma réflexion

La fin de semaine suivante, j'avais comme mission de ravitailler ma copine qui courait le marathon d'Ottawa. Je voulais un minuteur qu'on peut lire **d'un coup d'œil, sans chiffres**. J'allais devoir penser à beaucoup de choses en même temps : suivre sa position, savoir quoi lui donner, calculer la quantité de glucides qu'elle prenait par heure, son hydratation, et mes propres déplacements pour la rejoindre (métro, BIXI et mon vélo). Beaucoup de logistique, et au final, j'ai même couru les derniers kilomètres avec elle! Mon but était vraiment de réduire ma charge cognitive pendant que je l'aidais.

- **Pourquoi l'anneau de LED comme barre de progression** : la quantité de lumière restante montre directement combien de temps il reste. Pas besoin de lire ni de calculer quoi que ce soit, alors que j'avais déjà la tête pleine.
- **Pourquoi passer du vert au rouge** : le vert veut dire « tout va bien ». Le rouge clignotant avec un son signale clairement la fin, même si je ne regarde pas la carte parce que je suis occupé ailleurs.
- **Pourquoi le redémarrage automatique** : le minuteur repart tout seul, comme un rappel régulier. Je n'ai pas à penser à le relancer.
- **Pourquoi les deux boutons font la même chose** : avec les mains pleines (bouteilles, gels, vélo), n'importe quel bouton remet le minuteur à zéro. Je n'ai pas à chercher le bon bouton.

## Le code

Je n'ai pas écrit ce code moi-même : je l'ai généré avec l'IA. J'ai décrit le comportement que je voulais, puis j'ai testé le résultat sur la carte et ajusté le fonctionnement. Les choix d'interaction viennent de moi. Le code se trouve dans [`Projet-course/Projet-course.ino`](Projet-course/Projet-course.ino).
