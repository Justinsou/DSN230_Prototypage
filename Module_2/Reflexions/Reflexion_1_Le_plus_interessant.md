# Réflexion 1 — Ce que j'ai trouvé le plus intéressant

## Donner vie à un objet avec de l'air

Ce que j'ai trouvé le plus intéressant dans le module 2, c'est de faire bouger quelque chose de mou juste avec de l'air. Avec une pompe, une valve et un sac de plastique, on arrive à faire un mouvement qui a l'air vivant. Ça peut ressembler à un tentacule, une plante qui bouge ou même un cœur qui pompe.

![Matériel du prototype : ESP32, pompes, valve et tubes](../images/Matériel.jpeg)

## Ce que j'ai appris

### Souder

J'ai appris à souder. C'est moi qui ai soudé les fils sur les 4 pompes de notre prototype.

Pourquoi souder ? Pendant les mini projets, on branchait les pompes avec des pinces crocodiles. Ce n'était pas fiable : avec les vibrations des pompes, les pinces bougeaient ou se détachaient, et on ne savait plus si un problème venait du code ou juste d'un mauvais contact. En soudant les fils, je m'assure que les connexions marchent tout le temps. Comme ça, quand quelque chose ne fonctionne pas, je sais que ce n'est pas le branchement.

Souder des fils, ça a l'air simple, mais ça ne l'est pas! C'était assez long et ça demandait beaucoup de concentration. C'est une compétence que je vais réutiliser pour le projet final.

![Moi en train de souder](../images/Soudage.jpeg)

![Les 4 pompes soudées](../images/Soudage_4_pompes.jpeg)

### La soudure plastique

J'ai aussi soudé les pellicules de plastique pour créer la forme de nos sacs. C'est là que j'ai vu que ce n'est pas évident de matérialiser nos idées. Dans notre tête, on imaginait des « tentacules » qui bougent de façon fluide. Mais en vrai, le plastique fait des plis, les soudures ne tiennent pas toujours et la forme ne se gonfle pas comme on l'avait imaginé.

On s'est rendu compte qu'on allait devoir trouver une autre solution pour faire les tentacules. Une piste qu'on explore, c'est la **fibre optique** : ça pourrait donner un effet de tentacules lumineuses, plus léger et plus facile à contrôler que le plastique.

### La valve et les pompes

Je pensais qu'une pompe suffisait. En fait, la valve a une sortie où on peut brancher une deuxième pompe qui **aspire** l'air. Comme ça, on peut vraiment dégonfler le sac au lieu d'attendre qu'il se vide tout seul. J'ai aussi compris que l'ESP32 ne peut pas alimenter les pompes directement : il envoie les commandes à un DRV8833, qui gère le courant des pompes et de la valve.

## Ce qui me donne envie d'aller plus loin

Quand le sac se gonfle et se dégonfle, on oublie que c'est juste du plastique et des tubes. On a vraiment l'impression que l'objet respire. C'est cet effet de vie que je veux garder pour le projet final.

Maintenant, j'ai envie de comprendre comment **allumer les créatures**, comment **tout synchroniser** (l'air, la lumière, le mouvement) et surtout comment les rendre **interactives**, pour qu'elles réagissent aux gens autour.

![Test du prototype avec le sac de plastique](../images/Test-proto.jpeg)
