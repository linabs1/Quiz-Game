#include <stdio.h>   //Inclut les fonctions d'entrées/sorties (printf, scanf, etc.)
#include <stdlib.h>  //Inclut les fonctions de gestion mémoire et aléatoires (rand, srand, exit, etc.)
#include <time.h>  //Pour initialiser le générateur de nombres aléatoires avec time(NULL).
#include <string.h>  //pour les fonctions sur les chaînes de caractères (strcmp, strcpy…)
#define MAX_PLAYERS 300  //définit le nombre maximal de joueurs pouvant être stockés dans le tableau players.
#define JAUNE  "\x1b[93m"   // Texte en jaune
#define VERT   "\x1b[32m"   // Texte en vert
#define ROUGE  "\x1b[31m"   // Texte en rouge
#define ROSE_PASTEL  "\x1b[38;5;218m"  //Texte en rose pastel
#define VERT_CLAIR "\x1b[38;5;119m"    //Texte en vert clair
#define VERT_PASTEL "\x1b[38;5;152m"   //Texte en vert pastel
#define BLEU_CLAIR "\x1b[38;5;153m"  // Texte en bleu clair
#define VIOLET_CLAIR "\x1b[38;5;183m"  // Texte en violet clair
#define GRIS_FONCE "\x1b[90m"  //Texte en gris fonce
#define RESET  "\x1b[0m"    // Réinitialise la couleur et le style


 // Fonction pour afficher le menu principal et récupérer le choix du joueur
 int menu()
{ char c ; // Variable pour stocker le choix du joueur
    printf(VERT_CLAIR"____________________________________\n"RESET);
    printf(ROSE_PASTEL"        WELCOME TO THE GAME!        \n"RESET);
    printf(JAUNE"____________________________________\n"RESET);
    printf(ROSE_PASTEL"          GUESS TO WIN!!!!          \n"RESET);
    printf(VERT_CLAIR"____________________________________\n"RESET);
    printf(JAUNE"> Press S to start the game\n"RESET);  //Démarrer le quiz
    printf(JAUNE"> Press V to view the highest score\n"RESET);  //Voir le meilleur score d'un joueur précis
    printf(JAUNE"> Press R to reset score\n"RESET);  //Réinitialiser le score
    printf(JAUNE"> Press G to view the game rules\n"RESET);  //Voir les régles du jeu
    printf(JAUNE"> Press Q to quit\n"RESET);  //quitter le jeu
    scanf(" %c",&c);  // Lecture du choix du joueur

return c;  // Retourne le choix pour traitement dans main()
}

 // Définition d'une structure pour les questions du warm-up
typedef struct {
    char questions[300];   // Texte de la question
    char answers[4][100];  // Les 4 réponses possibles
    char correct;   // La réponse correcte (A/B/C/D)
} Question;

// Tableau contenant 10 questions du warm-up
Question questions[10]={
{"What is the capital of Italy?", {"A.Rome", "B.Florence", "C.Milan", "D.Venice"}, 'A'},
{"When Did World War II End?", {"A.1918", "B.1939", "C.1945", "D.1950"}, 'C'},
{"What's the Chemical Formula Of Water?", {"A.H2O", "B.O2", "C.CO2", "D.NaCL"}, 'A'},
{"How many continents are there on Earth??", {"A.5", "B.6", "C.7", "D.8"}, 'C'},
{"Who invented the telephone?", {"A.Nikola Tesla", "B.Alexander Graham Bell", "C.Thomas Edison", "D.Guglielmo Marconi"}, 'B'},
{"What was Beethoven's main instrument?", {"A.Violin", "B.Piano", "C.Guitar", "D.Harp"}, 'B'},
{"What is the main ingredient in guacamole?", {"A.Lettuce", "B.Peas", "C.Avocado", "D.Cucumber"}, 'C'},
{"Which country is famous for the pyramids?", {"A.Greece", "B.Egypt", "C.Mexico", "D.India"}, 'B'},
{"The currency of South Korea is the:", {"A.Yen", "B.Ringgit", "C.Won", "D.Yuan"}, 'C'},
{"Who is considered the father of modern physics?", {"A.Isaac Newton", "B.Galileo Galilei", "C.Nikola Tesla", "D.Albert Einstein"}, 'D'},
};

 // Structure pour les questions faciles avec un prix associé
typedef struct{
   char questions[300];   // Texte de la question
   char answers[4][100];  // Les 4 réponses possibles
   char correct;   // La réponse correcte
   int prize;  // Prix de la question
} Question_easy;

 // Tableau de questions faciles (Challenge Round)
Question_easy quest[10]={
{"What color do you get when you mix Blue and Yellow?", {"A.Orange", "B.Brown", "C.Purple", "D.Green"}, 'D' ,300},
{"What Does 'CPU' Stand For?", {"A.Central Processing Unit", "B.Computer Personal Unit", "C.Control Programmer Unit", "D.Core Power Unit"}, 'A',300},
{"Which continent has the most countries?", {"A.Europe", "B.Asia", "C.Africa", "D.South America"}, 'C',300},
{"Who was the first President of the United States?", {"A.Lincoln", "B.George Washington", "C.Adams", "D.Jefferson"}, 'B',300},
{"Which country won the first FIFA World Cup in 1930?", {"A.Brazil", "B.Argentina", "C.Uruguay", "D.Italy"}, 'C',300},
{"Who founded Microsoft?", {"A.Jeff Bezos", "B.Bill Gates", "C.Elon Musk", "D.Mark Zuckerberg"}, 'B',300},
{"Humans and chimpanzees share about how much DNA?", {"A.98%", "B.55%", "C.40%", "D.75%"}, 'A',300},
{"The TV show Friends takes place in:", {"A.Chicago", "B.Los Angeles", "C.Miami", "D.New York"}, 'D',300},
{"What's the name of Harry Potter's school?", {"A.Hogwarts", "B.Evermore", "C.StarHell", "D.Moonlight Academy"}, 'A',300},
{"Which country invented karate?", {"A.China", "B.Thailand", "C.Korea", "D.Japan"}, 'D',300},
};

 // Structure pour les questions difficiles
typedef struct{
   char questions[300];  // Texte de la question
   char answers[4][100];  // Les 4 réponses possibles
   char correct;  // La réponse correcte
} Questions_hard;

// Tableau de questions difficiles (Challenge Round)
Questions_hard Quest[10]={
{"Dogga was originally a city of which ancient people?", {"A.Numidians", "B.Romans", "C.Byzantines ", "D.Phoenicians"}, 'A'},
{"What is the longest river in the world?", {"A.Amazon", "B.Nile", "C.Yangtze", "D.Mississippi"}, 'A'},
{"In which year did the Berlin Wall fall?", {"A.1987", "B.1989", "C.1991", "D.1993"}, 'B'},
{"Which country has the largest population in Africa?", {"A.Ethiopia", "B.Egypt", "C.Nigeria", "D.South Africa"}, 'C'},
{"Who wrote Harry Potter?", {"A.Stephen King", "B. J.K. Rowling", "C.Rick Riordan", "D.Suzanne Collins"}, 'B'},
{"What does 'www' stand for in a website address?", {"A.World Wide Web", "B.Wide World Web", "C.Web World Wide", "D.World Web Wide"}, 'A'},
{"Which country invented paper?", {"A.Egypt", "B.Greece", "C.China", "D.India"}, 'C'},
{"Which gas do plants absorb from the atmosphere?", {"A.Nitrogen", "B.Oxygen", "C.Hydrogen", "D.Carbon Dioxide"}, 'D'},
{"What is the primary language spoken in Brazil?", {"A.French", "B.Portuguese", "C.English", "D.Spanish"}, 'B'},
{"Which ocean is the coldest?", {"A.Pacific Ocean", "B.Atlantic Ocean", "C.Indian Ocean", "D.Arctic Ocean"}, 'D'},
};

 // Structure pour stocker les informations d’un joueur
typedef struct {
    char first_name[50];   // Prénom du joueur
    char last_name[50];  // Nom du joueur
    int highest_score;  // Meilleur score du joueur
} player;

   // Tableau global pour stocker tous les joueurs
  player players[MAX_PLAYERS];
  int player_count = 0;  // Nombre actuel de joueurs dans le tableau

 // Fonction pour choisir n questions aléatoires sans répétition
 void choose(int asked[], int n)
{  srand(time(NULL)); // Initialiser le générateur aléatoire
    // Pour stocker les indices des questions déjà posées
   int i, j, random;
    for (i = 0; i < n; i++) {
        do {
            random = rand() % 10; // Choisir un indice de question entre 0 et 9
            // Vérifier que la question n'a pas déjà été choisie
            for (j = 0; j < i; j++)
            {
                if (asked[j] == random) break; // si la question est déjà choisie, on sort de cette boucle
            }
        } while (j != i); // Refaire si la question est déjà dans le tableau

        asked[i] = random ;} // Stocker la question choisie.
}

  // Fonction pour utiliser le joker 50/50
  void help5050(char answers[4][100], char correct)
 {
     int correctq = correct - 'A';  // Convertir la lettre en indice 0-3

    // choisir une mauvaise réponse au hasard
    int wrong;
    do {
        wrong = rand() % 4;
    } while (wrong == correctq);  // Refaire si c’est la bonne réponse

    printf("50/50 activated! Two wrong answers removed.\n");
    printf(" %s\n", answers[correctq]);  // Afficher la bonne réponse
    printf(" %s\n", answers[wrong]);  // Afficher un mauvais choix
}

  // Fonction pour quitter le jeu
 void quit()
 {
    printf(JAUNE"\n___________________________________\n"RESET);
    printf(JAUNE"    Thank you for playing! Goodbye!  \n"RESET);
    printf(JAUNE"_____________________________________\n\n"RESET);
    exit(0); // Terminer le programme
}

  // Fonction pour réinitialiser le score et les jokers
 int reset()
  {   char c;
      int score=0;   // Remise à zéro du score

      printf(VERT_PASTEL"RESETING SCORE...\n"RESET);
      printf("Your score has been reset to 0.00$\n");

     // Boucle pour retourner au menu ou quitter
     do { printf("Press M to display the menu, or Q to quit the game.\n");
              scanf(" %c",&c);
                if (c=='M'||c=='m')
                {
                    return 1;  // Retour au menu
                }else if (c=='Q'||c=='q')
                  {
                    quit();  // Quitter le jeu
                  } else {printf(GRIS_FONCE"Invalid Choice!!\n"RESET);}
                 } while (c!='M' && c!='m' && c!='Q' && c!='q');

  }

  // Variables globales pour le joueur actuel
  char first_name[50];
  char last_name[50];
  int score=0;
  int highest_score=0;
  int player_count;

  // Fonction pour sauvegarder ou mettre à jour le score d’un joueur
  void save()
  {
     int found = 0;  // Indicateur si le joueur existe déjà

    for(int i = 0; i < player_count; i++)
    {
        if(strcmp(players[i].first_name, first_name) == 0 && strcmp(players[i].last_name, last_name) == 0)
        {
            // Si le score actuel est supérieur au meilleur score enregistré du joueur
            if(score > players[i].highest_score)
                players[i].highest_score = score;  // Mise à jour si meilleur score
            found = 1;  // Indique que le joueur a été trouvé
            break; }  // Sort de la boucle
  }

   // Si le joueur n’existe pas, l’ajouter au tableau
   if(found !=1)
    {
        strcpy(players[player_count].first_name, first_name);  // Copie le prénom entré dans le champ first_name du nouveau joueur
        strcpy(players[player_count].last_name, last_name);  // Copie le nom de entré dans le champ last_name du nouveau joueur
        players[player_count].highest_score = score;   // Initialise le meilleur score du nouveau joueur avec le score actuel
        player_count++;  // Incrémente le nombre total de joueurs, car on vient d'ajouter un nouveau joueur
    }
  }


  // Fonction pour afficher le record du joueur actuel
  void show_record()
  {
     int found = 0;
    for(int i = 0; i < player_count; i++)  // Parcourt tous les joueurs enregistrés
    {
        // Compare le prénom et le nom du joueur courant avec ceux saisis
        if(strcmp(players[i].first_name, first_name) == 0 &&
           strcmp(players[i].last_name, last_name) == 0)
       {
            // Si le joueur est trouvé, affiche ses informations
            printf(ROUGE"\n===== PLAYER RECORD ====\n"RESET);
            printf("Player: %s %s\n", first_name, last_name);
            printf("Highest score: %d$\n", players[i].highest_score);
            printf(ROUGE"==========================\n"RESET);
            found = 1;
            break;
        }

  }
   // Si aucun joueur n'a été trouvé
   if(found!=1)
    {
        printf("No record found for %s %s\n", first_name, last_name);
    }}


 // Fonction pour afficher les règles du jeu
 int game_rules() {
    printf(JAUNE"___________________________________________________________________________________________________________\n"RESET);
    printf(ROSE_PASTEL"                                        QUIZ GAME RULES                                               \n"RESET);
    printf(JAUNE"___________________________________________________________________________________________________________\n\n"RESET);

    //Explication du jeu
    printf(VERT_CLAIR"Game Rules:\n"RESET);
    printf(BLEU_CLAIR"1. Warm-up Round: "RESET);
    printf("Answer at least 3 out of 5 questions correctly to advance to the Challenge Round.\n");
    printf("   No money is won in this round.\n");
    printf(BLEU_CLAIR"2. The Challenge round, "RESET);
    printf("there are 11 questions in total:\n");
    printf("   - You will answer 6 easy questions, each worth $300,000.\n");
    printf("   - Then you will face 5 harder questions, each with increasing prize amounts.\n");
    printf(BLEU_CLAIR"3. One mistake and you are eliminated from the game. All your winnings are lost.\n"RESET);
    printf(BLEU_CLAIR"4. Final Risk Option:\n"RESET);
    printf("   - After successfully answering all Challenge Round questions, you can choose to:\n");
    printf("     a) Walk away with your current winnings.\n");
    printf("     b) Risk it all to answer a tricky riddle and win $2.000.000 plus your current winnings.\n");
    printf("   - If your answer to the final riddle is wrong, you lose everything.\n\n");

    // Affichage des jokers disponibles
    printf(BLEU_CLAIR"Lifelines (Each can be used only once):\n"RESET);
    printf("1. Skip (Press 1) - Skip a question and automatically earn its prize.\n");
    printf("2. 50/50 (Press 2) - Remove 2 incorrect options, leaving only one wrong and the correct answer.\n");
    printf("3. Correct Answer (Press 3) - Reveal the correct answer and automatically earn the prize for that question.\n\n");

    printf(ROUGE"Remember: You can use each lifeline only once during the Challenge Round.\n"RESET);
    printf(ROUGE"Remember: Each question has 4 options, only one is correct. Choose wisely and enjoy the game!\n"RESET);
    printf(JAUNE"____________________________________________________________________________________________________________\n\n"RESET);

       // Demande de retour au menu ou de quitter
       char c;
         do { printf("Press M to display the menu, or Q to quit the game.\n");
                      scanf(" %c",&c);
                    if ((c=='M')||(c=='m'))
                        {
                          return 1;  // Retour au menu
                        }else if (c=='Q'||c=='q')
                                  {
                                      quit();  // Quitter le jeu
                                  } else {printf(GRIS_FONCE"Invalid Choice!!\n"RESET);}
                 } while (c!='M'&&c!='m'&&c!='Q'&&c!='q');
}

 //The Challenge Round
 int round2()
{   printf(JAUNE"____________________________________\n"RESET);
    printf(ROUGE"   Welcome To The Challenge Round!  \n"RESET);
    printf(JAUNE"____________________________________\n\n"RESET);
    printf("PS: The money goes up as the questions get tougher.\n");
    printf("More difficulty, More money!!\n\n");
    printf(ROUGE"ATTENTION!: Be careful! If you get a question wrong, it's game over!\n"RESET);

    int i,random;
    char c;  // Pour stocker la réponse du joueur
    int prize ;  // Pour stocker le prix de la question
    int asked[6];  // Tableau pour les indices des questions faciles tirées au hasard
    choose(asked,6);  // Sélectionne 6 questions aléatoires pour les questions faciles

   // Affichage des infos sur les jokers
   printf(JAUNE"_____________________________________\n\n"RESET);
   printf(GRIS_FONCE"You Have Access To 3 Lifelines.\n"RESET);
   printf(GRIS_FONCE"PS: Each lifeline can only be used once!\n"RESET);
   printf("Press Enter to continue...\n");
   getchar();  // Capture le '\n' restant
   getchar();  // Attend que l'utilisateur appuie sur Entrée
   printf(ROSE_PASTEL"Starting off light - here come the easy questions!\n\n"RESET);

    // Variables pour gérer l'utilisation des jokers
    int usedSkip = 0, used5050 = 0, usedCorrect_answer = 0;

       // --- Boucle pour les 6 questions faciles ---
      for (i=0;i<6;i++){
      random=asked[i];   // Sélectionne l'indice de la question
      int correct , wrong;
      char answers ;
      prize=quest[random].prize;  // Récupère le prix de la question

        // Affichage de la question et des options
        printf(JAUNE"____________________________________\n"RESET);
        printf(BLEU_CLAIR"Question %d/6: %s\n"RESET, i + 1, quest[random].questions);
        printf(" %s     %s\n", quest[random].answers[0] , quest[random].answers[1]);
        printf(" %s     %s\n", quest[random].answers[2], quest[random].answers[3]);
        printf("\nPick your answer or activate a lifeline!\n");
        printf(JAUNE"_____________________________________\n"RESET);

        // Affichage des jokers disponibles
        printf(VERT_CLAIR"Available lifelines:\n"RESET);
        //Affiche le joker si il n'a pas été utilisé
        if(usedSkip!=1) {printf("Press 1 To Skip A Question.\n");}
        if(used5050!=1) {printf("Press 2 To Remove 2 Options.\n");}
        if(usedCorrect_answer!=1) {printf("Press 3 To Show The Correct Answer.\n");}
        printf(JAUNE"_____________________________________\n"RESET);
        printf("Your answer: ");
        scanf(" %c", &c);  // Entrée du joueur

           // --- Gestion du joker Skip ---
           if(c == '1' && usedSkip!=1)
             {
                printf("You chose to skip this question.\n");
                usedSkip = 1;  // Marque le joker comme utilisé
                score = score + quest[random].prize;  // Ajoute le prix au score
                printf(ROSE_PASTEL"You win %d$.\n"RESET,prize);
                printf(ROSE_PASTEL"Your Current Score is: %d$\n"RESET,score);
                continue;  // Passe à la question suivante

                // --- Gestion du joker 50/50 ---
             }else if(c == '2' && used5050!=1)
             {
                 help5050(quest[random].answers,quest[random].correct);  // Supprime 2 mauvaises réponses
                 used5050=1;  // Marque le joker comme utilisé
                 printf("Your answer: ");
                 scanf(" %c",&c);  // Nouvelle réponse après 50/50

                 // --- Gestion du joker Correct Answer ---
             }  else if(c == '3' && usedCorrect_answer!=1)
             {
                printf("Correct_Answer lifeline used! The correct answer is %c.\n", quest[random].correct);
                usedCorrect_answer = 1;  // Marque le joker comme utilisé
                c = quest[random].correct;}  // Considère la réponse comme correcte

           // Vérification d'une entrée valide
           if(c!='A' && c!='a' && c!='B' && c!='b' && c!='C' && c!='c' && c!='D' && c!='d' && c!='1' && c!='2' && c!='3')
             {
                printf(GRIS_FONCE"Invalid choice!! Please enter A, B, C, D, or a lifeline.\n"RESET);
                i--; // Reposer la même question
                continue;
             }

         // Vérifier la réponse
        if (c == quest[random].correct || c == quest[random].correct + 32) // +32 pour accepter minuscules
        {
            printf(VERT"Correct!! You win %d$\n"RESET,prize);
               score = score + quest[random].prize;
            printf(ROSE_PASTEL"Your Current Score is: %d$\n"RESET,score);
            save();  //Sauvegarde le score

            // Mauvaise réponse => game over
        } else { printf(ROUGE"Incorrect! The correct answer was %c.\n", quest[random].correct);
                 printf("GAME OVER!!\n"RESET);
                 save();

                 // Retour menu ou quitter
                 do { printf("Press M to display the menu, or Q to quit the game.\n");
                      scanf(" %c",&c);
                    if ((c=='M')||(c=='m'))
                        {
                            return 1;
                        }else if (c=='Q'||c=='q')
                                  {
                                      quit();
                                  } else {printf("Invalid Choice!!\n");}
                 } while (c!='M'&&c!='m'&&c!='Q'&&c!='q');
                    }
      }

      // Passage aux 5 questions difficiles après les 6 faciles
      printf(JAUNE"____________________________________\n"RESET);
      printf(ROUGE"Ready for the tough round?\n\n"RESET);
      printf("Press Enter to continue...\n");
      getchar();  // capture le '\n' restant
      getchar();  // attend que l'utilisateur appuie sur Entrée

       // Boucle pour les questions difficiles (5 questions)
       for (i=0;i<5;i++){
       random=asked[i];  // Indice aléatoire pour les questions difficiles
       int prize[5]={500,1200,1400,1500,1600};  // Prix des questions difficiles

        // Afficher la question et les réponses pour les questions difficiles.
        printf(JAUNE"____________________________________\n"RESET);
        printf(BLEU_CLAIR"Question %d/5: %s\n"RESET, i + 1, Quest[random].questions);
        printf(" %s     %s\n", Quest[random].answers[0],Quest[random].answers[1]);
        printf(" %s     %s\n", Quest[random].answers[2],Quest[random].answers[3]);
        printf("\nPick your answer or activate a lifeline!\n");
        printf(JAUNE"_____________________________________\n"RESET);

        // Affichage des jokers restants
        printf(VERT_CLAIR"Available lifelines:\n"RESET);
        if(usedSkip!=1) {printf("Press 1 To Skip A Question.\n");}
        if(used5050!=1) {printf("Press 2 To Remove 2 Options.\n");}
        if(usedCorrect_answer!=1) {printf("Press 3 To Show The Correct Answer.\n");}
        printf(JAUNE"_____________________________________\n"RESET);
        printf("Your answer: ");
        scanf(" %c", &c);

            // Gestion des jokers (Skip / 50/50 / Correct Answer)
           if(c == '1' && usedSkip!=1)
             {
                printf("You chose to skip this question.\n");
                usedSkip = 1;
                score = score + prize[i];
                printf(ROSE_PASTEL"You win %d$.\n",prize[i]);
                printf("Your Current Score is: %d$\n"RESET,score);
                continue; // passer à la question suivante.
             }else if(c == '2' && used5050!=1)
             {
                 help5050(Quest[random].answers , Quest[random].correct);
                 used5050=1;
                 printf("Your answer: ");
                 scanf(" %c",&c);
             }  else if(c == '3' && usedCorrect_answer!=1)
             {
                printf("Correct Answer lifeline used! The correct answer is %c.\n", Quest[random].correct);
                usedCorrect_answer = 1;
                c = Quest[random].correct;}// considère la réponse comme correcte

           // Vérification de l'entrée
           if(c!='A' && c!='a' && c!='B' && c!='b' && c!='C' && c!='c' && c!='D' && c!='d' && c!='1' && c!='2' && c!='3')
             {
                printf(GRIS_FONCE"Invalid choice!! Please enter A, B, C, D, or a lifeline.\n"RESET);
                i--; // Reposer la même question
                continue;
             }

         // Vérifier la réponse
        if (c == Quest[random].correct || c == Quest[random].correct + 32) // +32 pour accepter minuscules
        {
            printf(VERT"Correct!! You win %d$\n"RESET,prize[i]);
                score = score + prize[i];
            printf(ROSE_PASTEL"Your Current Score is: %d$\n"RESET,score);
            save();
        } else { printf(ROUGE"Incorrect! The correct answer was %c.\n", Quest[random].correct);
                 printf("GAME OVER!!\n"RESET);
                 save();
                 do { printf("Press M to display the menu, or Q to quit the game.\n");
                      scanf(" %c",&c);
                    if ((c=='M')||(c=='m'))
                        {
                            return 1;
                        }else if (c=='Q'||c=='q')
                        {
                                      quit();
                        } else {printf(GRIS_FONCE"Invalid Choice!!\n"RESET);}
                 } while (c!='M'&&c!='m'&&c!='Q'&&c!='q');
                    }
    }

    // Après toutes les questions difficiles, le joueur peut tenter le riddle final
    printf(JAUNE"______________________________________________________________________________\n"RESET);
    printf(VIOLET_CLAIR"                        Well Done, You're Still In The Game!!                      \n");
    printf("                          Only The Best Make It This Far.                          \n"RESET);
    printf(JAUNE"______________________________________________________________________________\n"RESET);
    printf(BLEU_CLAIR"            'A tricky riddle lies ahead. Are you clever enough to claim it?'       \n\n");
    printf("Will you risk it all for '2.000$' , or walk away with what you've earned so far?\n"RESET);
    printf(ROUGE"\nNote: Fail and you lose everything. Succeed and the ultimate reward is yours!\n"RESET);
     char s;
     do {
          // Gestion du choix de continuer ou de prendre ses gains
         printf("Choose wisely: continue (C) or take your winnings (W): ");
         scanf(" %c", &s);

        //Vérification de l'entrée
        if (s != 'c' && s != 'C' && s != 'w' && s != 'W')
        {
            printf(GRIS_FONCE"Invalid choice! Please try again.\n"RESET);
        }
        } while (s != 'c' && s != 'C' && s != 'w' && s != 'W');

      // Si le joueur choisit 'c' ou 'C', il décide de continuer le jeu
      if (s=='c'||s=='C')
      {
          char answer[30];  // Déclare une chaîne pour stocker la réponse du joueur
          printf(VERT_CLAIR"\nWise decision! You're moving forward - here comes your riddle.\n"RESET);
          printf(JAUNE"_____________________________________________________________________________\n"RESET);
          printf(BLEU_CLAIR"I have cities, but no houses. I have mountains, but no trees. I have water, but no fish.\n");
          printf("What am I? (Write without spaces)\n"RESET);
          printf(JAUNE"_____________________________________________________________________________\n"RESET);
          printf("Your answer:");  // Demande la réponse du joueur
          scanf("%s",answer);  // Lit la réponse entrée par le joueur

              // Vérifie si la réponse est correcte (plusieurs variantes de "map")
             if (strcmp(answer,"map")==0 || strcmp(answer,"Map")==0 || strcmp(answer,"MAP")==0 || strcmp(answer,"amap")==0 || strcmp(answer,"AMAP")==0)
           {
               printf(VERT_CLAIR"Bingo! You nailed it!\n");  // Message de réussite
               printf("You won 2000$!!!\n"RESET);
               score = score + 2000;   // Ajoute 2000$ au score
               printf(ROSE_PASTEL"Congratulations! You've aced the quiz and claimed your reward!\n");
               printf("Your ultimate reward is: %d$ !!!\n"RESET, score);  //Afficher le score final
               save();  // Enregistre le score du joueur

           } else {printf(ROUGE"Unfortunately, that's incorrect. You walk away with nothing this time.\n");
                   printf("Don't worry, you can always try again!\n"RESET);
                    score = 0 ;  // Si la réponse est incorrecte, le score tombe à 0
                    printf(ROUGE"Your score is: %d$\n"RESET, score);}

          // Si le joueur choisit 'w' ou 'W', il décide de quitter avec ses gains
         } else if (s=='w' || s=='W')
         {
            printf(VERT_CLAIR"You chose to walk away with your winnings.\n");
            printf("Congratulations! Your score is: %d$ !\n"RESET, score);
            save();  // Enregistre le score actuel du joueur
         }

           // Retour au menu ou quitter
         do { printf("Press M to display the menu, or Q to quit the game.\n");
              scanf(" %c",&c);
                if (c=='M'||c=='m')
                {
                    return 1;
                }else if (c=='Q'||c=='q')
                  {
                    quit();
                  } else {printf(GRIS_FONCE"Invalid Choice!!\n"RESET);}
                 } while (c!='M' && c!='m' && c!='Q' && c!='q');


 return 0;
}
    char first_name[50];  // Déclare une chaîne de caractères pour stocker le prénom du joueur
    char last_name[50];  // Déclare une chaîne de caractères pour stocker le nom du joueur

 // --- ROUND 1 : Warm-up Round ---
 int round1()
{   printf(BLEU_CLAIR"Welcome to the Quiz Game!\n"RESET);
    printf(GRIS_FONCE"Please enter your first name (without spaces): "RESET);
    scanf("%s", first_name);  //Entrée du prénom
    printf(GRIS_FONCE"Please enter your last name (without spaces): "RESET);
    scanf("%s", last_name);  //Entrée du nom
    printf("Hello %s %s! let's see how smart you are!\n", first_name, last_name);
    // Affichage du titre du round
    printf(JAUNE"___________________________________________________________________________________\n"RESET);
    printf(ROUGE"                                 Warm-up Round!                                    \n"RESET);
    printf(JAUNE"___________________________________________________________________________________\n"RESET);
    printf(ROSE_PASTEL"PS: You must answer at least 3 questions correctly to jump to the Challenge Round ;) \n"RESET);

     int i,random,Score=0;
     char c;
     int asked[5];  // Tableau pour les indices des questions tirées au hasard
     choose(asked,5);  // Choisir 5 questions aléatoires

     // Boucle pour afficher chaque question
     for(i=0;i<5;i++){  // Afficher la question et les réponses
       random=asked[i];

        // Afficher la question et les réponses
        printf(JAUNE"_____________________________________\n\n"RESET);
        printf(BLEU_CLAIR"Question %d/5: %s\n"RESET, i + 1, questions[random].questions);
        printf(" %s   %s\n", questions[random].answers[0] , questions[random].answers[1]);
        printf(" %s   %s\n", questions[random].answers[2], questions[random].answers[3]);
        printf("Your answer: ");
        scanf(" %c", &c);

        // Vérifier la réponse
        if (c == questions[random].correct || c == questions[random].correct + 32) // +32 pour accepter minuscules
        {
            printf(VERT"Correct!! Keep going! You're almost there.\n"RESET);
               Score++;  // Augmente le score de 1

        //Vérification de l'entrée
        } else if (c!='A' && c!='a' && c!='B' && c!='b' && c!='C' && c!='c' && c!='D' && c!='d')
               {
                  printf(GRIS_FONCE"Invalid choice!! Please enter A, B, C, or D.\n"RESET);
                  i--;    // Repose la même question
                  continue;
               } else { printf(ROUGE"Incorrect! The correct answer was %c.\n"RESET, questions[random].correct);}
    }

      // Vérification si le joueur passe au Challenge Round
      if (Score >= 3)
     {
       printf(VERT"Congratulations! You answered %d/5 correctly. You Passed to The Challenge Round!!\n\n"RESET, Score);
       round2();  // Lancer le round 2
     } else { printf(ROUGE"Sorry, you answered only %d/5 correctly. You Lost! Maybe Next Time.\n"RESET, Score);

         // Retour au menu ou quitter
         char s;
         do { printf("Press M to display the menu, or Q to quit the game.\n");
              scanf(" %c",&s);
                if (s=='M'||s=='m')
                {
                    return 1;
                }else if (s=='Q'||s=='q')
                  {
                    quit();
                  } else {printf(GRIS_FONCE"Invalid Choice!!\n"RESET);}
                 } while (s!='M' && s!='m' && s!='Q' && s!='q');}

  return 0;
}


 // --- FONCTION MAIN ---
 int main ()
{   char c;

        while (1)
        { c = menu();  // Affiche le menu et récupère le choix de l'utilisateur
            switch (c)
            {case 'S': case 's': score=0;   // Réinitialiser le score avant de commencer
                                 round1();   // Lancer le jeu
                                 break ;
             case 'V': case 'v': show_record();  // Affiche le meilleur score du joueur actuel
                                 break;
             case 'R': case 'r': reset();  // Réinitialise le score
                                 break ;
             case 'G': case 'g': game_rules(); // Affiche les règles du jeu
                                 break ;
             case 'Q': case 'q': quit();  // Quitte le jeu
                                 break ;
              default : printf(GRIS_FONCE"\nInvalide Choice! Please enter S, V, R, H or Q.\n"RESET); //Vérification de l'entrée
                break; }}

  return 0 ;
}
