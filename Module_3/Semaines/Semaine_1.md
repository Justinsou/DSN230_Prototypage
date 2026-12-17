# Semaine 1 — Premier prototype pneumatique et capteur de mouvement (19 novembre)

## Ma contribution

Cette semaine, j'ai travaillé sur le **code du système pneumatique** : faire respirer une créature avec 2 pompes et une valve, puis la faire réagir quand quelqu'un s'approche.

## Mes expérimentations

### 1. Le premier prototype : un cycle de respiration

Code : [`PremierProto.ino`](../Code/PremierProto/PremierProto.ino)

Le montage du module 2 (ESP32 + 2 cartes DRV8833 + 2 pompes + valve) tourne en boucle :

1. **Gonfler** pendant 5 s (pompe qui gonfle + valve ouverte)
2. **Tenir** pendant 3 s (pompes arrêtées, la valve garde l'air)
3. **Dégonfler** pendant 3,5 s (pompe qui aspire)
4. **Attendre** 1 s

Pour ne plus me tromper dans les tubes comme au module 2, j'ai noté le branchement directement dans le code :

```cpp
/*
  Tubes
    embout qui souffle  -> port plastique
    port du milieu      -> chambre
    port métal          -> embout qui aspire
*/
```

### 2. Tester un capteur de mouvement (PIR)

Code : [`testCapteurmouvement.ino`](../Code/testCapteurmouvement/testCapteurmouvement.ino)

Avant de l'intégrer au prototype, j'ai testé le capteur seul : il allume une LED quand il détecte un mouvement. Le capteur a besoin d'environ **45 secondes de chauffe** au démarrage, sans que personne ne bouge devant.

### 3. Relier le capteur à la respiration

Code : [`Proto2_LED_capteur.ino`](../Code/Proto2_LED_capteur/Proto2_LED_capteur/Proto2_LED_capteur.ino)

Quand le capteur détecte un mouvement, la créature fait un cycle complet (gonfler, tenir, dégonfler). Le code réagit seulement au **moment où le mouvement commence**, pour ne pas relancer le cycle en boucle quand quelqu'un reste devant.

```cpp
if (etatMouvement == HIGH && dernierEtatMouvement == LOW) {
  activerSysteme();
}
```

## Mes observations

- La respiration fonctionne bien : avec la valve qui garde l'air pendant la pause, le mouvement a l'air plus naturel.
- Le capteur PIR n'était pas idéal pour notre projet :
  - les 45 s de chauffe sont longues chaque fois qu'on redémarre la carte ;
  - il détecte n'importe qui dans la pièce, pas juste la personne qui touche la créature ;
  - pendant le cycle (environ 12 s), le code ne peut plus rien détecter, parce qu'il attend avec des `delay()`.
- Le système était trop « mécanique » : soit tout est arrêté, soit un cycle complet. Ça ne donnait pas l'impression d'une créature vivante.

## Mes apprentissages et questions

- Tester chaque composant seul avant de tout assembler fait gagner beaucoup de temps.
- Un `delay()` bloque tout le programme. Pour une créature qui réagit, il faudra un code qui écoute en continu.
- **Question** : quel capteur serait mieux pour qu'une créature réagisse **quand on la touche**, et pas juste quand on passe à côté?

## Le code

Comme au module 1, j'ai utilisé l'IA pour m'aider à écrire le code. J'ai décrit le comportement voulu, puis j'ai testé sur le montage et ajusté les durées.
