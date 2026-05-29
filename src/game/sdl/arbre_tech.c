#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "../technologies.h"
#include "../game.h"
#include "../client/render.h"
#include "interface_map.h"

int TECH_BOX_W =160;
int TECH_BOX_H =70;
int TECH_SPACING_X =200;
int TECH_SPACING_Y =100;

void SDL_DrawTechBox(SDL_Renderer* renderer, TTF_Font* font, TechNode* node, int x, int y, int selected, Game *game) {
    Tech *tech = node->tech;
    SDL_Color couleur;
    if (selected) {
        couleur = (SDL_Color) {255,255,100,255};
    }
    else if (tech ==game->current_tech) {
        couleur = (SDL_Color) {100,200,255,255};
    }

    else if (is_unlocked(tech)) {
        couleur = (SDL_Color) {100,200,100,255};
    }
    else if (is_unlockable(tech)) {
        couleur = (SDL_Color) {200,200,200,255};
    }
    else {
        couleur = (SDL_Color){80,80,80,255};
    }

    SDL_Rect box = {x,y, TECH_BOX_W,TECH_BOX_H};
    SDL_SetRenderDrawColor(renderer, couleur.r/4, couleur.g/4, couleur.b/4,200);
    SDL_RenderFillRect(renderer,&box);

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b,255);
    SDL_RenderDrawRect(renderer,&box);

    SDL_Surface *surface = TTF_RenderText_Solid(font, tech->name,couleur);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer,surface);

    int w,h;
    SDL_QueryTexture(texture, NULL,NULL,&w,&h);
    SDL_Rect text_rect = {x+ (TECH_BOX_W-w)/2, y+(TECH_BOX_W-h)/2,w,h};
    SDL_RenderCopy(renderer,texture,NULL,&text_rect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void SDL_DrawTechLink(SDL_Renderer* renderer, TechNode* parent, int camx, int camy, int w, int h) {
    TECH_BOX_W =w/10;
    TECH_BOX_H = h/12;
    TECH_SPACING_X= TECH_BOX_W+w/15;
    TECH_SPACING_Y= TECH_BOX_H+h/20;
    int TECH_TREE_MARGIN_X_SDL = w/20;
    int TECH_TREE_MARGIN_Y_SDL =h/10;

    int parentx = parent->depth*TECH_SPACING_X-camx+TECH_TREE_MARGIN_X_SDL;
    int parenty = parent->posY*TECH_SPACING_Y-camy+TECH_TREE_MARGIN_Y_SDL;

    int x1=parentx+TECH_BOX_W;
    int y1= parenty + TECH_BOX_H/2;

    SDL_SetRenderDrawColor(renderer,180,180,180,255);

    for (List* s = parent->tech->sons; s; s=s->next) {
        Tech *childtech = *(Tech**)s->data;
        TechNode *child = FindNode(childtech);
        if (!child) {
            continue;
        }
        int x2 = child->depth*TECH_SPACING_X-camx+TECH_TREE_MARGIN_X_SDL;
        int y2= child->posY*TECH_SPACING_Y-camy+TECH_TREE_MARGIN_Y_SDL;
        int midx = x1+(x2-x1)/2;
        SDL_RenderDrawLine(renderer, x1, y1, midx, y1);
        SDL_RenderDrawLine(renderer,midx,y1,midx,y2);
        SDL_RenderDrawLine(renderer,midx,y2,x2,y2);
    }
}

int TechIsRootNode(TechNode* node) {
    return node != NULL && node->depth == 0;
}

void SDL_DrawTechTree(SDL_Renderer* renderer, TTF_Font* font, int camx, int camy, Game *game, TechNode *selected,int w,int h) {
    SDL_SetRenderDrawColor(renderer,20,20,30,240);

    TECH_BOX_W =w/10;
    TECH_BOX_H = h/12;
    TECH_SPACING_X= TECH_BOX_W+w/15;
    TECH_SPACING_Y= TECH_BOX_H+h/20;
    int TECH_TREE_MARGIN_X_SDL = w/20;
    int TECH_TREE_MARGIN_Y_SDL =h/10;

    for (int i=0; i< NodeCount;i++) {
        SDL_DrawTechLink(renderer,&nodes[i],camx,camy,w,h);
    }
    for (int i=0;i<NodeCount;i++) {
        TechNode *n = &nodes[i];
        if (TechIsRootNode(n)) {
            continue;
        }
        int x = n->depth*TECH_SPACING_X-camx+TECH_TREE_MARGIN_X_SDL;
        int y = n->posY*TECH_SPACING_Y-camy+TECH_TREE_MARGIN_Y_SDL;
        SDL_DrawTechBox(renderer,font,n,x,y,(n==selected),game);
    }
}

void render_text_panel(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color color, const char *text) {
    SDL_Surface *surface = TTF_RenderUTF8_Solid(font,text,color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer,surface);
    int w,h;
    SDL_QueryTexture(texture,NULL,NULL,&w,&h);
    SDL_Rect dest = {x,y,w,h};
    SDL_RenderCopy(renderer,texture,NULL,&dest);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void SDL_DrawTechInfoPanel(SDL_Renderer* renderer, TTF_Font* font, SDL_Texture *panel, Game *game, TechNode *selected,int w,int h, SDL_Rect *bouton_debloquer) {
    if (!selected || TechIsRootNode(selected)) {
        return;
    }
    int panelw = w*0.7;
    int panelh=h*0.9;
    int panelx = w-panelw-30;
    int panely = h/15;

    SDL_Rect panel_rect = {panelx,panely,panelw,panelh};
    SDL_RenderCopy(renderer,panel,NULL,&panel_rect);
    Tech *tech = selected->tech;
    SDL_Color dore = {212,170,34,255};
    SDL_Color blanc = {255,255,255,255};
    SDL_Color rouge = {255,80,80,255};
    SDL_Color vert = {80,255,80,255};

    int marge = panelx+800;
    int ligne =panely+90;
    int spacing =30;

    char cout[128];
    snprintf(cout,sizeof(cout), "Nom : %s", tech->name);
    render_text_panel(renderer, font, marge, ligne, dore, cout);
    ligne+=spacing*2;

    snprintf(cout, sizeof(cout), "Coût en science : %d", tech->cost);
    render_text_panel(renderer, font, marge,ligne,blanc,cout);
    ligne+=spacing*2;

    render_text_panel(renderer, font, marge, ligne, blanc, "Description : ");
    ligne+=spacing;
    render_text_panel(renderer, font, marge, ligne, blanc, tech->description);
    ligne+=spacing*2;

    if (tech->status==0) {
        render_text_panel(renderer, font, marge, ligne, vert, "Statut : Débloquée");
    }
    else if (tech->status ==1) {
        render_text_panel(renderer, font, marge, ligne, blanc, "Statut : Disponible");
    }
    else {
        render_text_panel(renderer, font, marge, ligne, rouge, "Statut : Indisponible");
        ligne+=spacing;
        render_text_panel(renderer, font, marge, ligne, rouge, "Débloquez les pré-requis");
    }
    ligne += spacing*2;

    if (game!=NULL && game->current_tech==tech) {
        render_text_panel(renderer, font, marge, ligne, dore, "Recherche en cours : ");
        ligne +=spacing;

        int barw = panelw;
        int barh = 10;
        int cost = tech->cost >0 ? tech->cost : 1;
        int progress = game->science_totale>cost ? cost : game->science_totale;
        int filled = (progress*barw)/cost;

        SDL_SetRenderDrawColor(renderer, 60,60,60,255);
        SDL_Rect barbg = {marge, ligne, barw, barh};
        SDL_RenderFillRect(renderer, &barbg);

        SDL_SetRenderDrawColor(renderer, 160,20,230,255);
        SDL_Rect bar_fill = {marge, ligne, filled, barh};
        SDL_RenderFillRect(renderer, &bar_fill);
        ligne+=barh+5;

        snprintf(cout, sizeof(cout), "%d/%d science", progress, cost);
        render_text_panel(renderer, font, marge, ligne, blanc, cout);
        ligne+=spacing*2;
    }
    int can_research = is_unlockable(tech) && tech->status==1;
    int can_unlock = game->science_totale>=tech->cost && tech->status==1;
    SDL_Color b_color;
    if (can_unlock==1) {
        b_color = (SDL_Color){50,150,50,255};
    }
    else {
        b_color = (SDL_Color){100,50,50,255};
    }

    SDL_Rect bouton = {marge, panely+panelh*3/4, 150,80};
    *bouton_debloquer=bouton;
    SDL_SetRenderDrawColor(renderer,b_color.r,b_color.g,b_color.b,255);
    SDL_RenderFillRect(renderer, &bouton);
    if (can_unlock==1) {
        render_text_panel(renderer, font, bouton.x+10,bouton.y+10,blanc, "Débloquer maintenant");
    }
    else if (can_research) {
        render_text_panel(renderer, font,bouton.x+10,bouton.y+10,blanc, "Lancer la recherche");
    }
    else {
        SDL_Rect bouton2 = {marge, panely+panelh*3/4, 300,80};
        SDL_RenderFillRect(renderer, &bouton2);
        render_text_panel(renderer, font, bouton2.x+10,bouton2.y+10,blanc, "Indisponible");
    }
}
