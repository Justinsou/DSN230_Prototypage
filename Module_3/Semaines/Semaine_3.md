# Semaine 3 — Synchroniser la lumière avec la respiration (3 décembre)

## Ma contribution

Cette semaine, j'ai amélioré le prototype pour que **la lumière et l'air bougent ensemble**, et j'ai revu le rôle des pompes.

## Mes expérimentations

### 1. Une lumière qui respire

Code des CPX : [`CPX-v2.ino`](../Code/CPX/CPX-v2/CPX-v2.ino)

Avant, la lumière mauve restait fixe pendant la respiration. Maintenant, elle suit le cycle des pompes, qui dure 13 s :

| Phase | Durée | Lumière |
| --- | --- | --- |
| Gonflage | 6 s | monte |
| Pause en haut | 0,5 s | reste forte |
| Dégonflage | 6 s | descend |
| Pause en bas | 0,5 s | reste faible |

J'ai aussi changé la couleur pour du **blanc**, et la lumière ne s'éteint jamais complètement pendant la respiration (elle descend à 15 %).

Pour que ça ait l'air naturel, la lumière suit une courbe douce au lieu d'une ligne droite. Elle est aussi corrigée pour l'œil humain, qui ne perçoit pas la luminosité de façon linéaire :

```cpp
float douceur(float u) {
  return 0.5 - 0.5 * cos(PI * u);
}

niveau = pow(niveau, 2.2); // correction perceptuelle
```

### 2. Garder la synchro

Les CPX et l'ESP32 n'ont pas d'horloge commune. Pour éviter qu'ils se décalent, chaque fois que l'ESP32 rallume les CPX, elles **recalent le début de leur cycle** sur ce signal.

Une limite : les durées sont écrites dans les deux codes. Si je change la durée de respiration dans l'ESP32, je dois aussi la changer dans les CPX et retéléverser.

### 3. Les 2 pompes aspirent ensemble

Code de l'ESP32 : [`ESP32-CPX-V2.ino`](../Code/ESP32-CPX/ESP32-CPX-V2/ESP32-CPX-V2.ino)

Avant, une pompe gonflait et l'autre aspirait. Maintenant, **les 2 pompes aspirent en même temps** pendant le dégonflage. Pendant le gonflage, les pompes sont arrêtées et c'est la valve qui laisse l'air revenir. Pour ça, j'ai déplacé le tuyau de l'ancienne pompe à gonfler sur son **entrée d'air**.

### 4. Passage à 4 CPX

On est passés de 2 à **4 créatures** branchées sur l'ESP32. Les entrées des CPX 3 et 4 ont été déplacées des GPIO 36 et 39 vers les GPIO **18 et 19**.

## Mes observations

- La lumière qui respire avec l'air, c'est ce qui donne le plus l'effet « vivant » jusqu'à maintenant. Quand les deux sont synchronisés, on oublie la mécanique.
- Avec une seule pompe, le dégonflage était trop lent et pas assez visible. Avec les deux pompes qui aspirent, le mouvement est beaucoup plus marqué.
- Les CPX 3 et 4 ne réagissaient pas de façon fiable sur les GPIO 36 et 39. Ça a marché une fois déplacées sur 18 et 19.
- Garder les mêmes valeurs dans deux codes différents, c'est facile à oublier. J'ai ajouté un avertissement en haut du code des CPX.

## Mes apprentissages et questions

- La synchronisation, ce n'est pas juste démarrer en même temps : il faut **recaler régulièrement**, sinon tout finit par se décaler.
- La perception de la lumière n'est pas linéaire. Une petite correction change beaucoup le rendu.
- Sur l'ESP32, toutes les broches ne se valent pas : il faut vérifier lesquelles conviennent avant de câbler.
- **Questions** : comment passer de 4 à 8 créatures avec un seul ESP32? Est-ce que les pompes auront assez de force pour plusieurs créatures à la fois? Comment cacher le bruit des pompes pendant la présentation?

## Le code

J'ai utilisé l'IA pour m'aider à écrire le code. J'ai décidé du comportement (lumière blanche qui respire, synchro avec l'air, les deux pompes qui aspirent), puis j'ai testé et ajusté sur le montage.
