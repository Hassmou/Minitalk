Minitalk

This project has been created as part of the 42 curriculum by "hrhalmi"

# Description

Minitalk est un projet de l'école 42 qui explore la communication à un niveau très basique. Le but est de coder un programme Client et un programme Serveur capables de s'échanger des chaînes de caractères en utilisant uniquement des signaux UNIX.
Le Concept (Les Bases)

Imaginez que deux personnes sont dans des pièces séparées et ne peuvent communiquer qu'en allumant soit une lumière bleue, soit une lumière rouge. C'est exactement ce que fait Minitalk.

Les programmes n'ont le droit d'utiliser que deux signaux systèmes :

    SIGUSR1 (que nous associons au bit 0)

    SIGUSR2 (que nous associons au bit 1)

Pour envoyer un texte complexe, il faut le décomposer jusqu'à sa plus petite unité : le binaire.
Chaque caractère (un char en C) pèse 1 octet, soit 8 bits. Le client va lire chaque caractère du message, le découper en 8 bits (des 0 et des 1), et envoyer 8 signaux consécutifs au serveur. Le serveur attrape ces signaux un par un et les rassemble pour reformer et afficher le caractère d'origine.
⚙️ Mécanique Interne

Ce projet repose sur trois piliers fondamentaux de la programmation système en C :

    Le PID (Process ID) : C'est le "numéro de téléphone" unique de chaque programme en cours d'exécution sur l'ordinateur. Le Client a besoin du PID du Serveur pour savoir à qui envoyer les signaux avec la fonction kill().

    Les Opérations Bit à Bit (Bitwise) : L'utilisation des opérateurs de décalage (>>, <<) et du ET logique (&) permet au Client d'isoler chaque bit d'un caractère, et au Serveur d'utiliser le OU logique (|) pour "coller" les bits reçus et reconstruire la lettre.

    La Gestion des Signaux (sigaction) : Le serveur utilise une structure sigaction pour intercepter les signaux de manière sécurisée. Il met en place un "masque" (sigset_t) pour bloquer temporairement les autres signaux pendant qu'il traite un bit, évitant ainsi de perdre des informations si le client envoie ses signaux très rapidement.

# Instructions

- Utilisation
1. Compilation

Le projet utilise un Makefile pour compiler facilement les exécutables.
Bash

make

2. Lancement du Serveur

Lancez d'abord le serveur. Il s'exécutera en continu et affichera son PID.
Bash

./server

(Exemple de sortie : PID = 12345)
3. Lancement du Client

Dans un autre terminal, lancez le client en lui passant le PID du serveur et le message à envoyer.
Bash

./client <PID> "Votre message ici"

ou

ARG=$(python3 -c "print('A' * 100)"); ./client <PID> $ARG

(ici on execute mini-script python directement dans le bash pour generer un nombre exact de lettre)
(Exemple : ./client 12345 "Hello World!")


# Resources

-IA-
- Documentation pour le projet
- Description et affiche des man de chaque fonctions que nous avons besoin
- Aide pour la gestion des bits
- Liste les cas d'erreurs
- Aide pour tester mon code

-Video-
- Minitalk : Goku and King Kai having a minitalk using Unix signals and sigaction in C :
(https://www.youtube.com/watch?v=XqhY9WHahJQ&t=165s)