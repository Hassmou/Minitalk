*This project has been created as part of the 42 curriculum by hrhalmi.*

# 📡 Minitalk

## 📖 Description

**Minitalk** est un projet du cursus 42 dont l'objectif est de concevoir un programme d'échange de données entre un **client** et un **serveur** en utilisant exclusivement les **signaux UNIX** (`SIGUSR1` et `SIGUSR2`).

Ce projet permet d'explorer la communication inter-processus (IPC) sous UNIX, la manipulation des bits (*bitwise operations*) pour encoder des caractères, la gestion des gestionnaires de signaux via `sigaction`, ainsi que la synchronisation entre processus pour éviter la perte de signaux.

### ⚙️ Fonctionnement : Encodage Bit à Bit et Signaux UNIX

La communication repose sur la décomposition binaire de chaque caractère (8 bits pour l'ASCII standard, ou jusqu'à 32 bits / multi-octets pour l'Unicode) envoyée un bit à la fois du client vers le serveur :

```mermaid
sequenceDiagram
    participant S as 🖥️ Serveur (PID: 4242)
    participant C as 💻 Client

    Note over S: Démarrage & affichage du PID
    S->>S: Attente des signaux (pause / sigaction)
    
    loop Pour chaque caractère de la chaîne (8 bits)
        C->>S: Envoie SIGUSR1 (bit = 0) ou SIGUSR2 (bit = 1)
        Note over S: Reconstruit l'octet via décalage binaire (<<)
        S-->>C: Accusé de réception (ACK via SIGUSR1) [Bonus]
    end

    Note over S: Octet complet ('\0' atteint) -> Affichage rapide
```

* **Protocole binaire :** Le client parcourt chaque caractère de la chaîne et envoie `SIGUSR1` pour un bit à `0` et `SIGUSR2` pour un bit à `1`.
* **Reconstruction côté serveur :** À chaque signal reçu, le serveur décale les bits d'une variable tampon (`<< 1` ou `|= (1 << bit)`) jusqu'à reconstituer l'octet complet, puis affiche le caractère.
* **Synchronisation & Bonus :** Comme Linux ne met pas en file d'attente plusieurs signaux identiques simultanés, le serveur renvoie un signal d'acquittement (`ACK`) au client après chaque bit traité (ou utilise un délai `usleep` adapté) afin de garantir une transmission rapide et sans perte, y compris pour les caractères **Unicode**.

---

## 🛠️ Instructions

### 1. Compilation

Compilez les deux exécutables (`server` et `client`) via le `Makefile` à la racine du dépôt :

```bash
# Compilation de la partie obligatoire
make
```

### 2. Exécution

1. **Lancez d'abord le serveur** dans un premier terminal afin d'obtenir son identifiant de processus (`PID`) :
   ```bash
   ./server
   ```
   *Sortie exemple :* `Server PID: 4242`

2. **Lancez ensuite le client** dans un second terminal en lui passant le `PID` du serveur et le message à transmettre :
   ```bash
   ./client 4242 "Hello, 42! Communication via UNIX signals 🚀"
   ```

* Le serveur affiche immédiatement la chaîne reçue et reste en écoute pour recevoir les messages des clients suivants sans avoir besoin d'être redémarré.

---

## 📚 Resources

### 📖 Documentation & Références

* **Pages de manuel UNIX (`man`) :** `man 2 kill`, `man 2 sigaction`, `man 7 signal`, `man 3 usleep`, `man 2 getpid`.
* **Opérations bit à bit en C :** Masques binaires et opérateurs de décalage (`<<`, `>>`, `&`, `|`) pour la sérialisation d'octets.
* **Encodage UTF-8 / Unicode :** Gestion des caractères multi-octets sur 1 à 4 octets.

### 🤖 Utilisation de l'IA

* **Compréhension des concepts :** Étude du fonctionnement de `sigaction` (notamment `siginfo_t` pour récupérer le `PID` de l'émetteur) et des limites de mise en file d'attente des signaux sous Linux.
* **Débogage & Tests :** Vérification de la robustesse lors de l'envoi de chaînes très longues (plusieurs milliers de caractères), test des caractères spéciaux/Unicode et contrôle de l'absence de fuites mémoire avec `valgrind`.