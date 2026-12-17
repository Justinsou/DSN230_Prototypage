# Réflexion 2 — Ce que j'ai trouvé le plus difficile

## Passer du mini projet à un vrai montage

En classe, pour le mini projet, on avait une pompe, une valve et le code des profs. Tout marchait assez bien. Mais quand on a voulu faire notre propre prototype avec plusieurs pompes, ça s'est compliqué : les branchements, les tubes, et même la préparation de la planche.

## Les problèmes que j'ai eus

### 1. Préparer la planche

On a fixé les ESP32 et les pompes sur des planches de bois. Après le perçage de la semaine d'avant, il restait de l'écorce et des résidus. J'ai sablé les deux planches pour ne pas abîmer le matériel, et pour qu'un bout de bois ne coupe pas un tie-wrap sans faire exprès pendant la présentation.

![Assemblage des pompes sur la planche de bois](../images/Assemblage_palette_bois.jpeg)

### 2. J'avais oublié la valve

Premier vrai problème : j'avais oublié qu'il fallait une valve. Avec la valve en plus, une seule carte DRV8833 ne suffisait plus. Il m'en a fallu une **deuxième** pour contrôler 2 pompes et une valve, donc j'ai dû refaire le montage sur la breadboard. En plus, le 3 V ne fournissait pas assez : il a fallu passer au 5 V.

![ESP32 avec deux contrôleurs DRV8833](../images/2_motor.jpeg)

### 3. Le sac ne faisait que se dégonfler

Deuxième problème : pendant nos tests, le sac ne faisait que se dégonfler. Ce n'était pas le code, c'était le **branchement des tubes**. L'air n'allait pas dans le bon sens entre les pompes, la valve et le sac.

![Test du prototype : tubes, pompes et sac](../images/Test-proto.jpeg)

### 4. Le plastique ne fait pas ce qu'on veut

La soudure plastique, c'est plus dur que ça en a l'air. On avait des idées de tentacules, mais c'était difficile de les rendre réelles avec le plastique. C'est pour ça qu'on pense passer à une autre solution, comme la fibre optique.

### 5. L'ampleur du projet

On voudrait avoir 8 créatures, mais on ne sait même pas si les pompes vont bien marcher avec seulement 2. Il faudrait refaire 2 montages comme celui qu'on a déjà, ce qui demande beaucoup de matériel. Et il faut encore trouver comment brancher tout ça au plafond, par-dessus nos têtes.

## Ce que j'ai fait pour m'en sortir

- J'ai pris le temps de comprendre comment marche la valve, au lieu de juste copier le montage du cours.
- J'ai ajouté une deuxième carte DRV8833 pour avoir assez de sorties.
- J'ai suivi le chemin de l'air dans les tubes pour trouver où était le problème.
- J'ai proposé à l'équipe d'utiliser un **Trello** pour mieux s'organiser et ne plus oublier de pièces ou d'étapes.

## Les questions qui me restent

- Comment **allumer** nos créatures ? Est-ce que la fibre optique peut remplacer les tentacules en plastique ?
- Comment bien **synchroniser** le tout : les pompes, la valve et la lumière, pour que ça ait l'air naturel ?
- Comment rendre les créatures **interactives**, pour qu'elles réagissent quand quelqu'un s'approche ou les touche ?
- Comment faire un montage assez solide pour qu'il tienne pendant toute la présentation ?
- Est-ce qu'on aura le temps et le matériel pour faire les 8 créatures ?

Ce sont les choses que je veux creuser pour le projet final. La prochaine étape, c'est de tester au plus vite un vrai prototype fini pour voir si ça répond à nos attentes.
