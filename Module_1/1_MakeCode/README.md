# Cours 1 — MakeCode : lumière de vélo

## L'exercice

Premier contact avec la Circuit Playground Express (CPX) et l'éditeur à blocs [MakeCode](https://makecode.adafruit.com/). Le but : programmer une lumière arrière de vélo qui réagit au mouvement.

## Ce que j'ai fait

J'ai utilisé l'accéléromètre de la carte pour savoir si le vélo roule ou s'il est arrêté :

- **Détection du mouvement** : à chaque boucle, le programme compare l'accélération sur X, Y et Z avec la lecture précédente. Il additionne les différences et lisse la valeur pour éviter que les petites vibrations déclenchent la lumière.
- **En route** : quand le mouvement dépasse un seuil (`seuilDepart = 250`), un point rouge tourne autour de l'anneau de LED avec une traînée qui s'estompe (rouge foncé → rouge vif).
- **À l'arrêt** : si le vélo reste calme pendant 2 tours complets de l'anneau, la lumière passe en mode clignotant (toutes les LED en rouge) pendant 10 flashs, puis s'éteint pour économiser la batterie.

## Ma réflexion

J'ai voulu créer une lumière de vélo parce que je suis un cycliste aguerri. Je cherchais à créer une lumière adaptée à mes besoins afin de ne pas me faire tuer sur la route. Je crains malheureusement souvent pour ma vie lorsque je suis à vélo. Je voulais une lumière qui assure ma sécurité, en mouvement et à l'arrêt.

- **Pourquoi l'accéléromètre** : c'est le capteur de la carte qui correspond le mieux à « le vélo bouge ». La lumière s'allume quand on part, sans que l'utilisateur ait à y penser.
- **Pourquoi lisser la valeur** : au début, la moindre vibration déclenchait la lumière. Faire une moyenne avec les lectures précédentes rend le comportement plus stable et plus prévisible.
- **Pourquoi un point qui tourne** : une lumière en mouvement attire plus l'œil d'un automobiliste qu'une lumière fixe. La traînée qui s'estompe rend l'effet plus fluide.
- **Pourquoi clignoter à l'arrêt** : quand on s'arrête à un feu, on est encore sur la route. Le clignotement garde le cycliste visible, puis la lumière s'éteint pour ne pas vider la batterie une fois le vélo stationné.

## Le code

Je n'ai pas écrit ce code moi-même, je l'ai généré avec l'IA. Avec les blocs de MakeCode, j'arrivais à faire fonctionner les idées de base, mais pas à obtenir l'effet que je voulais : le point qui tourne avec une traînée qui s'estompe, la détection de mouvement lissée et le passage automatique entre le mode « en route » et le mode « arrêt ». Ça demandait beaucoup de variables et de conditions imbriquées, difficiles à gérer en blocs.

J'ai donc décrit à l'IA le comportement que je voulais, puis j'ai testé le résultat sur la carte et ajusté les seuils et les couleurs jusqu'à ce que ça me convienne. Les choix d'interaction (quoi afficher, quand et pourquoi) viennent de moi. L'IA m'a surtout servi d'outil pour traduire ces idées en code.
