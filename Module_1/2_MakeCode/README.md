# Cours 2 — MakeCode : lumière de vélo avec clignotants

## L'exercice

Suite du cours 1 dans MakeCode : ajouter une nouvelle interaction à la lumière de vélo.

## Ce que j'ai fait

J'ai repris le projet [Bike light](../1_MakeCode/) et j'y ai ajouté des **clignotants** déclenchés par les pads tactiles de la Circuit Playground Express :

- **Toucher A1** : une flèche verte s'allume sur la moitié gauche de l'anneau (LED 5 à 9), avec un dégradé de vert qui pointe vers la direction.
- **Toucher A2** : même chose sur la moitié droite (LED 0 à 4).
- La flèche clignote pendant environ 5 secondes, puis la lumière revient à son comportement normal.
- Pendant que le clignotant est actif, le programme continue de surveiller l'accéléromètre en arrière-plan. Le mode « en route / arrêt » du cours 1 reste donc à jour.

## Ma réflexion

Après le cours 1, la lumière indiquait seulement si le vélo roulait. J'avais un autre problème : je suis trop occupé à conduire mon vélo avec mes deux mains, et pendant un virage, lâcher une main pour signaler un changement de direction est difficile. C'est pourquoi j'ai décidé de créer une façon d'afficher clairement mon changement de direction. Le but était vraiment de rendre mon utilisation du vélo plus sécuritaire.

- **Pourquoi les pads tactiles** : ils sont déjà sur la carte et ne demandent qu'un petit geste, plus facile à faire en roulant qu'un vrai bouton.
- **Pourquoi du vert et une flèche** : le vert se distingue tout de suite du rouge de la lumière arrière, et la forme de flèche rend la direction lisible sans réfléchir.
- **Pourquoi un délai de 5 secondes** : le clignotant s'éteint tout seul après le virage. On n'a pas à penser à le désactiver, comme sur une voiture.
- **Pourquoi garder la détection de mouvement active** : quand le clignotant s'arrête, la lumière doit revenir au bon mode (en route ou à l'arrêt) sans bug.

## Le code

Je n'ai pas écrit ce code moi-même, je l'ai généré avec l'IA. J'ai décrit le comportement que je voulais, puis j'ai testé le résultat sur la carte et ajusté les valeurs et les couleurs. Les choix d'interaction viennent de moi.
