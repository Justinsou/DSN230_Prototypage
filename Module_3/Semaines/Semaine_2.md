# Semaine 2 — Changement de direction : les Circuit Playground Express (26 novembre)

## Un accident : la breadboard brisée

J'avais scotché une breadboard à la planche. Quand j'ai voulu l'enlever, elle s'est brisée : le dessous s'est arraché et les contacts métalliques sont sortis. Il a fallu en prendre une nouvelle et tout rebrancher.

![Breadboard brisée en l'enlevant de la planche](../images/Breadboard_brisee.jpeg)

Leçon : ne pas coller une breadboard de façon permanente tant que le montage n'est pas final.

## Ma contribution

Après les limites du capteur PIR, j'ai changé d'approche : chaque créature a maintenant sa propre **Circuit Playground Express (CPX)**. La CPX sert à la fois de **capteur** (son accéléromètre détecte quand on bouge la créature) et de **lumière** (ses 10 LED).

L'ESP32 reste le « cerveau » de l'écosystème : il contrôle les pompes et la valve, et il dit aux CPX quand s'allumer ou s'éteindre.

## Mes expérimentations

### 1. Faire communiquer l'ESP32 et les CPX

Chaque CPX est reliée à l'ESP32 par 2 fils :

```mermaid
flowchart LR
    CPX["CPX (créature)"] -- "A3 : « on m'a bougée ! »" --> ESP32
    ESP32 -- "A2 : « éteins-toi / rallume-toi »" --> CPX
    ESP32 --> Pompes["2 pompes + valve"]
```

Le même code est téléversé sur toutes les CPX : [`CPX-v1.ino`](../Code/CPX/CPX-v1/CPX-v1.ino). Elles s'allument en **mauve** et envoient une impulsion à l'ESP32 quand l'accéléromètre détecte un mouvement.

Le 27 novembre, le premier prototype avec la CPX fonctionnait : [vidéo du premier prototype fonctionnel](../images/Premier_proto_adafruit_code_fonctionnel.MOV).

### 2. Un scénario d'écosystème

Code de l'ESP32 : [`ESP32-CPX-V1.ino`](../Code/ESP32-CPX/ESP32-CPX-V1/ESP32-CPX-V1.ino)

```mermaid
stateDiagram-v2
    Vie: Vie (respiration 6 s / 6 s, lumière mauve)
    Perturbation: Perturbation (la créature touchée s'éteint, puis les autres en cascade)
    Pause: Pause (tout éteint et figé 15 s)
    Eveil: Retour à la vie (gonflage + rallumage graduel)
    Vie --> Perturbation: une CPX bouge
    Perturbation --> Pause
    Pause --> Eveil
    Eveil --> Vie
```

- **Vie** : les créatures respirent en continu et l'ESP32 écoute les CPX en même temps. Plus de `delay()` qui bloque tout comme à la semaine 1.
- **Perturbation** : quand on touche une créature, elle s'éteint tout de suite. Les autres s'éteignent une par une dans un **ordre aléatoire**, comme si la peur se propageait dans l'écosystème.
- **Pause** : tout reste éteint et immobile pendant 15 s.
- **Retour à la vie** : la lumière revient doucement en même temps que le gonflage.

### 3. Des fondus plutôt que des allumages d'un coup

Sur les CPX, la lumière **s'éteint vite** (environ 0,6 s) mais **se rallume lentement** (environ 2 s). Ça donne un effet plus organique.

## Mes observations

- Le toucher fonctionne beaucoup mieux que le PIR : seule la créature qu'on bouge réagit, et il n'y a pas de temps de chauffe.
- J'ai commencé les tests avec **2 CPX** seulement (`NB_CPX = 2`) avant de passer à 4. C'était plus simple pour trouver les erreurs de branchement.
- L'extinction en cascade aléatoire donne vraiment l'impression d'un groupe d'êtres vivants, pas juste de lampes.
- Il y a beaucoup de fils : 2 fils par CPX, plus le GND commun et une résistance de 10 kΩ pour chaque entrée. Avec 4 créatures, ça devient vite mêlant.

## Mes apprentissages et questions

- Une même carte peut être capteur **et** actionneur. Ça simplifie l'installation.
- Penser en « états » (vie, perturbation, pause, éveil) m'a aidé à concevoir l'expérience avant d'écrire le code.
- **Questions** : comment faire passer tous ces fils jusqu'au plafond proprement? Est-ce que les créatures vont rester synchronisées si on les laisse tourner longtemps?

## Le code

J'ai utilisé l'IA pour m'aider à écrire le code. Le scénario (vie, peur qui se propage, pause, retour à la vie) vient de moi et de l'équipe. Je l'ai décrit, puis j'ai testé et ajusté.
