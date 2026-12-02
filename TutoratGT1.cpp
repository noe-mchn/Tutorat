// Tutorat GT1 - Pointeurs, references et SDL3
// Remplacer chaque ____ par le code attendu.
// Les trous provoquent volontairement des erreurs de compilation.
// Choisir l'exercice ci-dessous : seul l'exercice choisi est compile.
#define EXERCICE 1

#include <iostream>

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
// SDL_RenderClear(renderer), SDL_RenderPresent(renderer)
// SDL_DestroyRenderer(renderer), SDL_DestroyWindow(fenetre)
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
    SDL_Window* fenetre = ____;

    // Detecter l'echec de creation.
    if (____) {
        std::cerr << "Fenetre : " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    // Creer le renderer associe a la fenetre.
    SDL_Renderer* renderer = ____;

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
        while (SDL_PollEvent(____)) {
            // Identifier la demande de fermeture en SDL3.
            if (evenement.type == ____) {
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
                    ____;
                    break;

                case SDLK_UP:
                    // Vers le haut : y doit diminuer.
                    ____;
                    break;

                case SDLK_DOWN:
                    rectangle.y += pas;
                    break;

                case SDLK_SPACE:
                    // Inverser le booleen bleu.
                    // Ignorer la repetition automatique de la touche.
                    if (!evenement.key.repeat) {
                        bleu = ____;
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

        // Effacer l'image precedente avec un fond sombre.
        SDL_SetRenderDrawColor(renderer, 25, 25, 35, 255);
        ____(renderer);

        // Choisir la couleur du rectangle.
        if (bleu) {
            SDL_SetRenderDrawColor(renderer, 50, 150, 255, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 150, 40, 255);
        }

        // Dessiner le rectangle : passer son adresse.
        SDL_RenderFillRect(renderer, ____);

        // Afficher l'image preparee.
        ____(renderer);

        SDL_Delay(16);
    }

    // Detruire le renderer AVANT la fenetre.
    ____(renderer);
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

#else
#error Choisir EXERCICE 1 ou 2.
#endif