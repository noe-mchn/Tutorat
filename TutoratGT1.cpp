// Tutorat GT1 - Pointeurs, references et SDL3
// Remplacer chaque ____ par le code attendu.
// Les trous provoquent volontairement des erreurs de compilation.
// Choisir l'exercice ci-dessous : seul l'exercice choisi est compile.
#define EXERCICE 3

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#if EXERCICE == 1

// ================================================================
// EXERCICE 1 - Transfert de points
// ================================================================
// Completer cette fonction :
// - source est un pointeur vers le score a debiter ;
// - destination est une reference vers le score a crediter ;
// - si source est nul, ne rien faire ;
// - sinon, retirer montant a la source et l'ajouter a la destination.
// On suppose montant positif et le score source suffisant.
void transfererPoints(int* source, int& destination, int montant) {
    if (____ == nullptr) {
        return;
    }

    ____ -= montant;
    ____ += montant;
}

int main() {
    int alice = 30;
    int bob = 10;

    // Prendre l'adresse d'alice.
    int* selection = ____;

    // Creer une reference vers bob.
    int& destinataire = ____;

    transfererPoints(selection, destinataire, 5);
    std::cout << "Apres transfert : " << alice << " " << bob << '\n';
    // Attendu : 25 15

    int* copie = selection;
    selection = &bob;
    *copie += 2;

    std::cout << "Apres copie : " << alice << " " << bob << '\n';
    // A predire AVANT execution.

    transfererPoints(nullptr, destinataire, 10);
    std::cout << "Apres nullptr : " << alice << " " << bob << '\n';
    // A predire AVANT execution.

    return 0;
}

#elif EXERCICE == 2

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

// ================================================================
// EXERCICE 2 - Un rectangle interactif avec SDL3
// ================================================================
// Objectif : une fenetre de 800 x 600 avec un rectangle colore.
// Fleches : deplacement de 10 pixels par evenement clavier.
// Espace : alterner entre orange et bleu.
// Echap ou croix : quitter proprement.
//
// Etapes conseillees :
// A. Creation et verification des ressources
// B. Fermeture et clavier
// C. Dessin et changement de couleur
// D. Nettoyage, essais et explications
//
// Aide SDL3 :
// SDL_CreateWindow(titre, largeur, hauteur, options)
// SDL_CreateRenderer(fenetre, nullptr)
// SDL_PollEvent(adresseEvenement)
// SDL_RenderFillRect(renderer, adresseRectangle)
// SDL_RenderClear(renderer),
// SDL_RenderPresent(renderer)
// SDL_DestroyRenderer(renderer),
// SDL_DestroyWindow(fenetre)
//
// SDL_Init renvoie true si l'initialisation reussit.
// Une creation de fenetre/renderer renvoie nullptr si elle echoue.
// Un SDL_FRect contient x, y, w et h (nombres flottants).

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Initialisation : " << SDL_GetError() << '\n';
        return 1;
    }

    // Creer une fenetre "Tutorat SDL3" de 800 x 600, options = 0.
    SDL_Window* fenetre = SDL_CreateWindow("titre", 800, 600, 0);

    // Detecter l'echec de creation.
    if (fenetre == nullptr) {
        std::cerr << "Fenetre : " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    // Creer le renderer associe a la fenetre.
    SDL_Renderer* renderer = SDL_CreateRenderer(fenetre, nullptr);

    if (renderer == nullptr) {
        std::cerr << "Renderer : " << SDL_GetError() << '\n';
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_FRect rectangle = { 360.0f, 260.0f, 80.0f, 80.0f };
    const float pas = 10.0f;
    bool enCours = true;
    bool bleu = false;
    SDL_Event evenement;

    while (enCours) {
        // Fournir l'adresse de la variable a remplir.
        while (SDL_PollEvent(&evenement)) {
            // Identifier la demande de fermeture en SDL3.
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }

            if (evenement.type == SDL_EVENT_KEY_DOWN) {
                switch (evenement.key.key) {
                case SDLK_ESCAPE:
                    enCours = false;
                    break;

                case SDLK_LEFT:
                    rectangle.x -= pas;
                    break;

                case SDLK_RIGHT:
                    // Deplacer le rectangle vers la droite.
                    rectangle.x += pas;
                    break;

                case SDLK_UP:
                    // Vers le haut : y doit diminuer.
                    rectangle.y -= pas;
                    break;

                case SDLK_DOWN:
                    rectangle.y += pas;
                    break;

                case SDLK_SPACE:
                    // Inverser le booleen bleu.
                    // Ignorer la repetition automatique de la touche.
                    if (!evenement.key.repeat) {
                        bleu = !bleu;
                    }
                    break;
                }
            }
        }

        // L'origine (0, 0) est en haut a gauche.
        // BONUS, une fois l'exercice termine :
        // empecher le rectangle de sortir de la fenetre.
        // Limites : x entre 0 et 800 - rectangle.w,
        //           y entre 0 et 600 - rectangle.h.

        if (rectangle.x < 0)
        {
            rectangle.x = 0;
        }

        if (rectangle.x > 800 - rectangle.w)
        {
            rectangle.x = 800 - rectangle.w;
        }

        if (rectangle.y < 0)
        {
            rectangle.y = 0;
        }

        if (rectangle.y > 600 - rectangle.h)
        {
            rectangle.y = 600 - rectangle.h;
        }

        // Effacer l'image precedente avec un fond sombre.
        SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
        SDL_RenderClear(renderer);

        // Choisir la couleur du rectangle.
        if (bleu) {
            SDL_SetRenderDrawColor(renderer, 50, 150, 255, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 150, 40, 255);
        }

        // Dessiner le rectangle : passer son adresse.
        SDL_RenderFillRect(renderer, &rectangle);

        // Afficher l'image preparee.
        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    // Detruire le renderer AVANT la fenetre.
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}

// A verifier :
// [ ] Le rectangle orange apparait sur un fond sombre.
// [ ] Les quatre fleches deplacent le rectangle.
// [ ] Espace change sa couleur a chaque nouvel appui.
// [ ] Les anciennes positions ne laissent pas de traces.
// [ ] Echap et la croix ferment l'application.

#elif EXERCICE == 3

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

//
// Modifier directement la position du rectangle.
// Puis l'empecher de sortir de la fenetre.
//
// Exemple : dx = -10 et dy = 0 deplace vers la gauche.
void deplacer(SDL_FRect& rectangle, float dx, float dy) {
    rectangle.x += ____;
    rectangle.y += ____;

    // Limites gauche et haute.
    if (rectangle.x < 0) {
        rectangle.x = ____;
    }

    if (rectangle.y < 0) {
        rectangle.y = ____;
    }

    // Limites droite et basse :
    // tenir compte des dimensions du rectangle !
    if (rectangle.x > 800 - rectangle.w) {
        rectangle.x = ____;
    }

    if (rectangle.y > 600 - rectangle.h) {
        rectangle.y = ____;
    }
}
//
// Si le pointeur est nul, ne rien faire.
// Sinon, replacer le rectangle au centre.
//
// Aide : (*rectangle).x donne acces a sa coordonnee x.
void recentrer(SDL_FRect* rectangle) {
    if (____ == nullptr) {
        return;
    }

    (*rectangle).x = (800 - (*rectangle).w) / ____;
    (*rectangle).y = (600 - (*rectangle).h) / ____;
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* fenetre =
        SDL_CreateWindow("Deplacement et limites", 800, 600, 0);

    if (fenetre == nullptr) {
        std::cerr << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(fenetre, nullptr);

    if (renderer == nullptr) {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_FRect joueur = { 0.0f, 0.0f, 80.0f, 80.0f };

    // Transmettre l'adresse du rectangle pour le centrer.
    recentrer(____);

    const float pas = 10.0f;
    bool enCours = true;
    SDL_Event evenement;

    while (enCours) {
        // Donner a SDL l'adresse de la variable a remplir.
        while (SDL_PollEvent(____)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }

            if (evenement.type == SDL_EVENT_KEY_DOWN) {
                switch (evenement.key.key) {
                case SDLK_ESCAPE:
                    enCours = false;
                    break;

                case SDLK_LEFT:
                    // Reference : passer directement joueur.
                    deplacer(joueur, -pas, 0);
                    break;

                case SDLK_RIGHT:
                    deplacer(joueur, ____, 0);
                    break;

                case SDLK_UP:
                    deplacer(joueur, 0, ____);
                    break;

                case SDLK_DOWN:
                    deplacer(joueur, 0, ____);
                    break;

                case SDLK_R:
                    // Pointeur : passer l'adresse de joueur.
                    recentrer(____);
                    break;
                }
            }
        }

        // Fond sombre.
        SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
        SDL_RenderClear(renderer);

        // Rectangle orange.
        SDL_SetRenderDrawColor(renderer, 255, 150, 40, 255);
        SDL_RenderFillRect(renderer, &joueur);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();

    return 0;
}

#elif EXERCICE == 4

#include <iostream>
#include <string>
#include <random>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

constexpr int LARGEUR = 800;
constexpr int HAUTEUR = 600;
constexpr Uint64 DUREE = 20000; // Millisecondes : 20 secondes.

// FOURNI : place la cible entierement dans la fenetre.
void placerCible(SDL_FRect& cible) {
    static std::mt19937 generateur{ std::random_device{}() };

    std::uniform_int_distribution<int> hasardX(
        0, LARGEUR - static_cast<int>(cible.w)
    );
    std::uniform_int_distribution<int> hasardY(
        0, HAUTEUR - static_cast<int>(cible.h)
    );

    cible.x = static_cast<float>(hasardX(generateur));
    cible.y = static_cast<float>(hasardY(generateur));
}

// A COMPLETER : verifier si le clic est dans la cible.
//
// Le point doit etre :
// - a droite du bord gauche et a gauche du bord droit ;
// - sous le bord haut et au-dessus du bord bas.
//
// On inclut les bords gauche/haut et exclut droite/bas.
// const signifie que cette fonction ne modifie pas cible.
bool toucheCible(float x, float y, const SDL_FRect& cible) {
    return x >= cible.x
        && x < ____
        && y >= ____
        && y < ____;
}

// A COMPLETER : reinitialiser les variables du jeu.
// Les references permettent de modifier les variables de main.
void recommencer(int& score, Uint64& debut, SDL_FRect& cible) {
    score = ____;
    debut = ____;
    placerCible(cible);
}

int main(int argc, char* argv[]) {
    // Initialisation fournie.
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* fenetre = SDL_CreateWindow(
        "Clique sur la cible !", LARGEUR, HAUTEUR, 0
    );

    if (fenetre == nullptr) {
        std::cerr << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(fenetre, nullptr);

    if (renderer == nullptr) {
        std::cerr << SDL_GetError() << '\n';
        SDL_DestroyWindow(fenetre);
        SDL_Quit();
        return 1;
    }

    SDL_FRect cible = { 0, 0, 80, 80 };
    int score = 0;
    Uint64 debut = 0;

    recommencer(score, debut, cible);

    bool enCours = true;
    SDL_Event evenement;
    std::string ancienTitre;

    while (enCours) {
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                enCours = false;
            }

            if (evenement.type == SDL_EVENT_KEY_DOWN) {
                if (evenement.key.key == SDLK_ESCAPE) {
                    enCours = false;
                }

                // Recommencer avec R.
                // Ignorer la repetition automatique de la touche.
                if (evenement.key.key == SDLK_R
                    && !evenement.key.repeat) {
                    recommencer(____, ____, ____);
                }
            }

            // 1. Detecter un appui sur un bouton de la souris.
            if (evenement.type == ____) {
                // 2. Accepter uniquement le bouton gauche.
                if (evenement.button.button == ____) {
                    Uint64 tempsEcoule = SDL_GetTicks() - debut;

                    // 3. Accepter les clics seulement avant la fin.
                    if (tempsEcoule < ____) {
                        // 4. Tester les coordonnees du clic.
                        if (toucheCible(
                            ____,
                            ____,
                            cible
                        )) {
                            // 5. Ajouter un point.
                            ____;

                            // 6. Donner une nouvelle position.
                            ____(cible);
                        }
                    }
                }
            }
        }

        // 7. Calculer le temps depuis le debut de la partie.
        Uint64 tempsEcoule = ____ - debut;
        bool partieTerminee = tempsEcoule >= DUREE;

        // Affichage du score et du temps dans le titre : fourni.
        // On evite une soustraction negative avec Uint64.
        Uint64 secondesRestantes = partieTerminee
            ? 0
            : (DUREE - tempsEcoule + 999) / 1000;

        std::string titre =
            "Score : " + std::to_string(score)
            + " | Temps : " + std::to_string(secondesRestantes)
            + " s";

        if (partieTerminee) {
            titre += " | Termine ! R pour rejouer";
        }

        if (titre != ancienTitre) {
            SDL_SetWindowTitle(fenetre, titre.c_str());
            ancienTitre = titre;
        }

        // Fond sombre.
        SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
        SDL_RenderClear(renderer);

        // 8. Gris a la fin ; orange pendant la partie.
        if (____) {
            SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        }
        else {
            SDL_SetRenderDrawColor(renderer, 255, 150, 40, 255);
        }

        // 9. Dessiner la cible en transmettant son adresse.
        SDL_RenderFillRect(renderer, ____);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();

    return 0;
}

#else
#error Choisir EXERCICE 1 ou 2.
#endif