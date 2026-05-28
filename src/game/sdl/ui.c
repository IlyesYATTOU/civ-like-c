#include "ui.h"
#include <stdio.h>
#include <string.h>

static void Citymenu_Layout(Citymenu* cm, App* app) {
    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    if (cm->state == CITYMENU_STATE_UNITS) {
        cm->panel = (SDL_Rect){ 0, 0, w, h };
        
        int button_w = (int)(200 * scale_x);
        int button_h = (int)(50 * scale_y);
        int gap = (int)(15 * scale_y);

        if (cm->button_count > 0) {
            // Bouton Creer a gauche
            cm->buttons[0].rect = (SDL_Rect){ w / 4 - button_w / 2, h / 2, button_w, button_h };
            
            // Autres boutons a droite
            int right_start_y = h / 2 - button_h;
            for (int i = 1; i < cm->button_count; i++) {
                cm->buttons[i].rect = (SDL_Rect){ 3 * w / 4 - button_w / 2, right_start_y + (i-1)*(button_h + gap), button_w, button_h };
            }
        }
        return;
    }

    int x1 = (int)(60 * scale_x);
    int y1 = (int)(500 * scale_y); 
    int x2 = (int)(204 * scale_x);
    int y2 = (int)(100 * scale_y);

    int panel_x = (x1 < x2) ? x1 : x2;
    int panel_y = (y1 < y2) ? y1 : y2;

    int panel_w = abs(x2 - x1);
    int panel_h = abs(y2 - y1);

    cm->panel = (SDL_Rect){ panel_x, panel_y, panel_w, panel_h };

    int padding_x = (int)(18 * scale_x);
    int padding_y = (int)(18 * scale_y);
    int gap = (int)(10 * scale_y);
    int button_h = (int)(44 * scale_y);
    int button_w = cm->panel.w - 2 * padding_x;
    
    // layout des boutons
    if (cm->button_count >= 4) {
        int half_w = (button_w - gap) / 2;
        int start_y = cm->panel.y + cm->panel.h - padding_y - 3 * button_h - 2 * gap;
        
        cm->buttons[0].rect = (SDL_Rect){
            cm->panel.x + padding_x,
            start_y,
            half_w,
            button_h
        };
        cm->buttons[1].rect = (SDL_Rect){
            cm->panel.x + padding_x + half_w + gap,
            start_y,
            half_w,
            button_h
        };
        cm->buttons[2].rect = (SDL_Rect){
            cm->panel.x + padding_x,
            start_y + button_h + gap,
            button_w,
            button_h
        };
        cm->buttons[3].rect = (SDL_Rect){
            cm->panel.x + padding_x,
            start_y + 2 * (button_h + gap),
            button_w,
            button_h
        };
        
        for (int i = 4; i < cm->button_count; i++) {
             cm->buttons[i].rect = (SDL_Rect){0, 0, 0, 0};
        }
    } else {
        int start_y = cm->panel.y + cm->panel.h - padding_y - cm->button_count * (button_h + gap);
        int min_y = cm->panel.y + (int)(165 * scale_y);
        if (start_y < min_y) {
            start_y = min_y;
        }

        for (int i = 0; i < cm->button_count; i++) {
            cm->buttons[i].rect = (SDL_Rect){
                cm->panel.x + padding_x,
                start_y + i * (button_h + gap),
                button_w,
                button_h
            };
        }
    }
}

void Citymenu_AddButton(Citymenu* cm, const char* label, CitymenuAction action) {
    if (cm == NULL || label == NULL) {
        return;
    }

    if (cm->button_count >= CITYMENU_MAX_BUTTONS) {
        return;
    }

    cm->buttons[cm->button_count].rect = (SDL_Rect){0, 0, 0, 0};
    cm->buttons[cm->button_count].label = label;
    cm->buttons[cm->button_count].action = action;
    cm->button_count++;
}

void Citymenu_SetState(Citymenu* cm, CitymenuState state) {
    if (!cm) return;
    cm->state = state;
    cm->button_count = 0;
    
    if (state == CITYMENU_STATE_MAIN) {
        Citymenu_AddButton(cm, "U", CITYMENU_ACTION_UNITS);
        Citymenu_AddButton(cm, "B", CITYMENU_ACTION_BUILDING);
        Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_UNITS) {        Citymenu_AddButton(cm, "D", CITYMENU_ACTION_MOVE_UNIT);
        Citymenu_AddButton(cm, "A", CITYMENU_ACTION_ATTACK_UNIT);
        Citymenu_AddButton(cm, "Retour", CITYMENU_ACTION_BACK);
        Citymenu_AddButton(cm, "Fermer", CITYMENU_ACTION_CLOSE);
    } else if (state == CITYMENU_STATE_MOVE) {
        Citymenu_AddButton(cm, "Annuler", CITYMENU_ACTION_UNITS);
    } else if (state == CITYMENU_STATE_ATTACK) {
        Citymenu_AddButton(cm, "Annuler", CITYMENU_ACTION_UNITS);
    }
}

int Citymenu_Init(Citymenu* cm, App* app)
{
    if (cm == NULL || app == NULL) {
        return 0;
    }

    cm->visible = 0;
    cm->selected_city = NULL;
    cm->selected_unit = NULL;
    cm->selection = CITYMENU_ACTION_NONE;
    cm->panel = (SDL_Rect){0, 0, 0, 0};
    cm->font = NULL;
    cm->background = NULL;
    cm->main_sprite = NULL;

    cm->background = IMG_LoadTexture(app->renderer, "static/ui/menuTuile.png");
    if (cm->background == NULL) {
        return 0;
    }

    cm->main_sprite = IMG_LoadTexture(app->renderer, "static/ui/main_sprite.png");
    if (cm->main_sprite == NULL) {
        return 0;
    }

    cm->font = TTF_OpenFont("static/fonts/CitadelOfBlackrose.ttf", 24);
    if (cm->font == NULL) {
        return 0;
    }

    Citymenu_SetState(cm, CITYMENU_STATE_MAIN);

    Citymenu_Layout(cm, app);
    return 1;
}

void Citymenu_Destroy(Citymenu* cm)
{
    if (cm == NULL) {
        return;
    }

    if (cm->background != NULL) {
        SDL_DestroyTexture(cm->background);
        cm->background = NULL;
    }

    if (cm->main_sprite != NULL) {
        SDL_DestroyTexture(cm->main_sprite);
        cm->main_sprite = NULL;
    }

    if (cm->font != NULL) {
        TTF_CloseFont(cm->font);
        cm->font = NULL;
    }
}

static void render_background(SDL_Renderer *renderer, SDL_Texture *texture) {
    if (renderer == NULL || texture == NULL) {
        return;
    }
    SDL_RenderCopy(renderer, texture, NULL, NULL); // on le place en pleine ecran vu que le sprite est prevu a cet effet
}


static void render_text(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color color, const char *text) { // Affiche du texte à l'écran à la position (x, y) avec la couleur spécifiée
    if (renderer == NULL || font == NULL || text == NULL) {
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    if (surface == NULL) {
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    SDL_Rect dest = {x, y, (int)(surface->w * scale_x), (int)(surface->h * scale_y)};
    SDL_RenderCopy(renderer, texture, NULL, &dest);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

static void render_button(SDL_Renderer *renderer, TTF_Font *font, const CitymenuButton *button, int selected)
{
    if (renderer == NULL || font == NULL || button == NULL) {
        return;
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    if (selected) {
        SDL_SetRenderDrawColor(renderer, 70, 90, 120, 240);
    } else {
        SDL_SetRenderDrawColor(renderer, 45, 45, 70, 230);
    }
    SDL_RenderFillRect(renderer, &button->rect);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, button->label, white);
    if (surface == NULL) {
        return;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture == NULL) {
        SDL_FreeSurface(surface);
        return;
    }

    int text_w, text_h;
    SDL_QueryTexture(texture, NULL, NULL, &text_w, &text_h);

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    text_w = (int)(text_w * scale_x);
    text_h = (int)(text_h * scale_y);

    SDL_Rect dest = {
        button->rect.x + (button->rect.w - text_w) / 2,
        button->rect.y + (button->rect.h - text_h) / 2,
        text_w,
        text_h
    };
    SDL_RenderCopy(renderer, texture, NULL, &dest);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm, Game* game) {
    (void)map;
    (void)cam;

    TTF_Font *lowerFont = TTF_OpenFont("static/fonts/AppleGaramond.ttf", 20);

    if (app == NULL || cm == NULL || game == NULL) {
        return;
    }

    if (!cm->visible || cm->font == NULL || cm->button_count <= 0) {
        return;
    }

    Citymenu_Layout(cm, app);

    SDL_Renderer* renderer = app->renderer;
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    if (cm->state == CITYMENU_STATE_UNITS) {
        render_background(renderer, cm->main_sprite);
    } else {
        render_background(renderer, cm->background);
    }

    SDL_Color white = {255, 255, 255, 255};
    SDL_Color muted = {150, 150, 150, 150};
    char buf[128];

    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    float scale_x = (float)w / 800.0f;
    float scale_y = (float)h / 600.0f;

    if (cm->state == CITYMENU_STATE_MOVE) {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Deplacement");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, "Selectionnez une");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(95 * scale_y), white, "case de destination");
    } else if (cm->state == CITYMENU_STATE_ATTACK) {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Attaque");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, "Selectionnez un");
        render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(95 * scale_y), white, "ennemi a attaquer");
    
    } else if (cm->state == CITYMENU_STATE_UNITS) {

        // =========================
        // DEBUG ZONES UI
        // =========================

        SDL_Rect left_zone = {
            528,
            527,
            935,
            130
        };

        SDL_Rect right_zone = {
            w / 2 + w / 12,
            h / 8,
            w / 3,
            h - (h / 4)
        };

        // Fond transparent
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

        // Zone gauche
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 120);
        SDL_RenderFillRect(renderer, &left_zone);

        // Contour gauche
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &left_zone);

        // Zone droite
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 120);
        SDL_RenderFillRect(renderer, &right_zone);

        // Contour droite
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderDrawRect(renderer, &right_zone);
        // Ligne jaune au milieu
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_RenderDrawLine(renderer, w / 2, h/8, w / 2, h-h/8);
        
        // =========================
        // Fin debug zones UI
        //  =========================


        // Côté gauche (Création)
        render_text(renderer, cm->font, w / 4 - (int)(50 * scale_x), (int)(100 * scale_y), white, "Creer Unite");

        // Côté droit (Informations et Actions)
        int right_x = 3 * w / 4 - (int)(100 * scale_x);
        int text_y = (int)(100 * scale_y);

        render_text(renderer, cm->font, right_x - 70, text_y, white, "Menu Unite");

        if (cm->selected_unit != NULL) {
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(40 * scale_y), white, "Unite selectionnee :");

            const char* unit_name = (cm->selected_unit->type == COLON) ? "Colon" : "Guerrier";
            snprintf(buf, sizeof(buf), "Type : %s", unit_name);
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(70 * scale_y), white, buf);
            
            snprintf(buf, sizeof(buf), "HP : %d", cm->selected_unit->hp);
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(95 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Attaque : %d", cm->selected_unit->attack);
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(120 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Defense : %d", cm->selected_unit->defense);
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(145 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "PM : %d / %d", cm->selected_unit->pm, cm->selected_unit->pm_max);
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(170 * scale_y), muted, buf);
        
        } else {
            render_text(renderer, lowerFont, right_x - 60, text_y + (int)(70 * scale_y), white, "Aucune unite selectionnee");
        }
    } else {
        render_text(renderer, cm->font, cm->panel.x + (int)(scale_x), cm->panel.y + (int)(20 * scale_y), white, "Informations");

        if (cm->selected_city != NULL) {

            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(50 * scale_y), white, "Ville :");

            snprintf(buf, sizeof(buf), "Population : %d", cm->selected_city->population);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(70 * scale_y), white, buf);

            snprintf(buf, sizeof(buf), "Production : %d", cm->selected_city->production);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(90 * scale_y), muted, buf);

            snprintf(buf, sizeof(buf), "Nourriture : %d", cm->selected_city->food_total);
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(110 * scale_y), muted, buf);

            // Batiments
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(130 * scale_y), white, "Batiments :");
            if (cm->selected_city->batiments) {
                char bat_buf[256] = "";
                int count = 0;

                if (cm->selected_city->batiments->caserne) { if (count == 0) strcpy(bat_buf, "Caserne"); count++; }
                if (cm->selected_city->batiments->grenier) { if (count == 0) strcpy(bat_buf, "Grenier"); count++; }
                if (cm->selected_city->batiments->atelier) { if (count == 0) strcpy(bat_buf, "Atelier"); count++; }
                if (cm->selected_city->batiments->biblioteque) { if (count == 0) strcpy(bat_buf, "Biblio"); count++; }
                if (cm->selected_city->batiments->marche) { if (count == 0) strcpy(bat_buf, "Marche"); count++; }
                if (cm->selected_city->batiments->muraille) { if (count == 0) strcpy(bat_buf, "Muraille"); count++; }

                if (count == 0) {
                    strcpy(bat_buf, "Aucun");
                } else if (count > 1) {
                    strcat(bat_buf, "...");
                }
                
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(150 * scale_y), muted, bat_buf);
            } else {
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(150 * scale_y), muted, "Aucun");
            }

            // Projet en cours
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(170 * scale_y), white, "Projet en cours :");
            if (cm->selected_city->projet) {
                const char* proj_name = "Inconnu";
                switch(cm->selected_city->projet->type) {
                    case Projet_Grenier: proj_name = "Grenier"; break;
                    case Projet_Atelier: proj_name = "Atelier"; break;
                    case Projet_Biblioteque: proj_name = "Biblio"; break;
                    case Projet_Marche: proj_name = "Marche"; break;
                    case Projet_Caserne: proj_name = "Caserne"; break;
                    case Projet_Muraille: proj_name = "Muraille"; break;
                    case Projet_Colon: proj_name = "Colon"; break;
                    case Projet_Guerrier: proj_name = "Guerrier"; break;
                }
                snprintf(buf, sizeof(buf), "%s (%d/%d)", proj_name, cm->selected_city->production, cm->selected_city->projet->cout);
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(190 * scale_y), muted, buf);
            } else {
                render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(190 * scale_y), muted, "Aucun");
            }

        } else {
            render_text(renderer, lowerFont, cm->panel.x + (int)(20 * scale_x), cm->panel.y + (int)(50 * scale_y), white, "Aucune ville");
        }
    }

    for (int i = 0; i < cm->button_count; i++) { // Affiche les boutons du menu en bas
        render_button(renderer, cm->font, &cm->buttons[i], cm->selection == cm->buttons[i].action);
    }
    
    if (lowerFont) TTF_CloseFont(lowerFont);
}


int Citymenu_HandleEvent(SDL_Event* event, Citymenu* cm, Map* map, Game* game)
{
    (void)map;
    (void)game;

    if (event == NULL || cm == NULL || cm->button_count <= 0) {
        return 0;
    }

    if (event->type != SDL_MOUSEBUTTONDOWN) {
        return 0;
    }

    SDL_Point point = {event->button.x, event->button.y}; // position du clic
    for (int i = 0; i < cm->button_count; i++) {
        if (SDL_PointInRect(&point, &cm->buttons[i].rect)) {
            cm->selection = cm->buttons[i].action;
            if (cm->buttons[i].action == CITYMENU_ACTION_CLOSE) {
                cm->visible = 0;
                cm->selected_city = NULL;
                cm->selected_unit = NULL;
                Citymenu_SetState(cm, CITYMENU_STATE_MAIN); // reset for next open
            } else if (cm->buttons[i].action == CITYMENU_ACTION_UNITS) {
                Citymenu_SetState(cm, CITYMENU_STATE_UNITS);
            } else if (cm->buttons[i].action == CITYMENU_ACTION_BACK) {
                Citymenu_SetState(cm, CITYMENU_STATE_MAIN);
            } else if (cm->buttons[i].action == CITYMENU_ACTION_MOVE_UNIT) {
                Citymenu_SetState(cm, CITYMENU_STATE_MOVE);
            } else if (cm->buttons[i].action == CITYMENU_ACTION_ATTACK_UNIT) {
                Citymenu_SetState(cm, CITYMENU_STATE_ATTACK);
            }
            return 1;
        }
    }

    // Si le clic est dans le panel mais pas sur un bouton, on le consomme quand même pour ne pas cliquer à travers le menu
    if (SDL_PointInRect(&point, &cm->panel)) {
        return 1;
    }

    return 0;
}
