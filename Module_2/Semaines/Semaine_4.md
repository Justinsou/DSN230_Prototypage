# Semaine 4 — Assemblage et premiers tests (19 novembre)

## Ma contribution

### Sablage des planches

J'ai sablé les deux planches sur lesquelles on fixe les ESP32 et les pompes. Après le perçage, il restait de l'écorce et des résidus. Je voulais être sûr que ça n'abîme pas le matériel et qu'un bout de bois ne coupe pas un tie-wrap sans faire exprès pendant la présentation.

![Matériel du prototype sur la planche](../images/Matériel.jpeg)

### Assemblage

On a fixé les pompes sur la planche avec des tie-wraps et branché les tubes, la valve et l'ESP32.

![Assemblage des pompes sur la planche de bois](../images/Assemblage_palette_bois.jpeg)

## Mes expérimentations et problèmes

### Problème 1 : j'avais oublié la valve

J'avais oublié qu'il fallait utiliser une valve. Il m'a fallu une **deuxième carte DRV8833** pour contrôler 2 pompes et une valve, donc j'ai dû changer tout le montage sur la breadboard. En plus, le 3 V ne semblait pas fournir assez de courant : on a dû utiliser le 5 V.

J'ai appris que la valve a une sortie sur laquelle je peux brancher une pompe qui **aspire**. Ça permet de vraiment dégonfler le sac de plastique.

![ESP32 avec deux contrôleurs DRV8833](../images/2_motor.jpeg)

### Problème 2 : le sac ne fait que se dégonfler

Pendant le test, le sac de plastique ne faisait que se dégonfler. C'était un problème de branchement des tubes.

![Test du prototype](../images/Test-proto.jpeg)

## Mes observations

- Le montage avec plusieurs pompes est beaucoup plus compliqué que le mini projet du cours.
- Pour régler le problème des tubes, on a suivi le chemin de l'air tube par tube. Une pompe était branchée à l'envers : elle aspirait l'air du sac au lieu de le gonfler. En inversant son entrée et sa sortie, le sac a recommencé à se gonfler.
- Les pompes vibrent et font pas mal de bruit quand elles tournent toutes en même temps. Heureusement, les fils soudés et les tie-wraps ont bien tenu.
- Passer au 5 V a rendu les pompes beaucoup plus fortes. Avec le 3 V, elles tournaient à peine.

## Mes apprentissages et questions

- Le chemin de l'air (pompes → valve → sac) est aussi important que le code. Une erreur de tube peut faire croire que le code ne marche pas.
- Chaque pompe a une entrée et une sortie. Il faut les identifier avant de brancher, par exemple avec un bout de ruban de couleur.
- Il faut vérifier l'alimentation avant de chercher un bug ailleurs.
- **Questions** : est-ce que 2 pompes suffisent pour gonfler une méduse assez vite pour que ça ait l'air vivant? Comment cacher le bruit des pompes pendant la présentation? Et si un seul montage est déjà compliqué, comment on va faire pour 8 créatures?
