#include "game.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#define PI 3.14159265358979323846f

static unsigned hash_u32(unsigned x){
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}
static float wrapf(float value,float max){
    while(value<0)value+=max;
    while(value>=max)value-=max;
    return value;
}
static void draw_star(SDL_Renderer*r,int x,int y,int radius,SDL_Color glow,SDL_Color core){
    if(radius>1)fill_circle(r,x,y,radius,glow);
    draw_line(r,x-radius-1,y,x+radius+1,y,glow);
    draw_line(r,x,y-radius-1,x,y+radius+1,glow);
    fill_rect(r,x,y,1,1,core);
}
static void background(SDL_Renderer*r,const Game*g){
    fill_rect(r,0,0,SCREEN_W,SCREEN_H,rgb(7,12,28));
    for(int i=0;i<110;i++){
        unsigned seed=hash_u32(g->sky_seed+(unsigned)i*0x9e3779b9u);
        float base_x=(float)(seed%SCREEN_W);
        float base_y=(float)((seed>>10)%643u);
        float speed=5.0f+(float)((seed>>20)&31u)*0.55f;
        float drift_amp=3.0f+(float)((seed>>6)&15u);
        float drift_amp2=1.0f+(float)((seed>>26)&7u)*0.8f;
        float phase=(float)(seed&1023u)*0.0123f;
        float freq=0.35f+(float)((seed>>14)&31u)*0.028f;
        float freq2=0.18f+(float)((seed>>23)&15u)*0.034f;
        int twinkle=(int)((seed>>11)&31u);
        float x=base_x
            + sinf(g->time*freq+phase)*drift_amp
            + cosf(g->time*freq2+phase*1.7f)*drift_amp2;
        float y=wrapf(base_y+g->time*speed+12.0f*sinf(g->time*(0.12f+((seed>>4)&7u)*0.013f)+phase*0.6f),643.0f);
        int lum=125+(int)((seed>>3)&63u)+(int)(18.0f*sinf(g->time*(1.0f+(twinkle%5)*0.25f)+phase*1.3f));
        if(lum<90)lum=90; if(lum>255)lum=255;
        SDL_Color core=rgb(lum,lum, lum+24>255?255:lum+24);
        SDL_Color glow=(SDL_Color){(Uint8)(lum>40?lum-40:lum),(Uint8)(lum>15?lum-15:lum),255,110};
        int kind=(int)((seed>>1)%9u);
        int radius=(kind==0?3:(kind<3?2:1));
        int sx=(int)wrapf(x,(float)SCREEN_W), sy=(int)y;
        if(kind==0 || kind==4)draw_star(r,sx,sy,radius,glow,core);
        else if(kind<3){
            fill_circle(r,sx,sy,radius,(SDL_Color){glow.r,glow.g,glow.b,70});
            fill_rect(r,sx,sy,1,1,core);
        }else{
            fill_rect(r,sx,sy,1,1,core);
            if(kind==6)fill_rect(r,sx+1,sy,1,1,glow);
        }
    }
    fill_rect(r,0,0,SCREEN_W,110,rgb(20,30,58));
    fill_rect(r,0,110,SCREEN_W,3,rgb(44,74,135));
    draw_center(r,480,14,"LETRAS INVASORAS",4,rgb(115,240,205));
    draw_center(r,480,54,g->level==3?"DIGITE A PALAVRA E ATIRE COM F":"DIGITE A LETRA E ATIRE COM F",2,rgb(244,237,199));
    char buf[120];
    snprintf(buf,sizeof buf,"NIVEL %d/3   ACERTOS %d/%d   ERROS %d",g->level,g->hits,level_goal(g->level),g->errors);
    draw_center(r,480,84,buf,2,rgb(180,206,241));
    fill_rect(r,12,106,936,4,rgb(40,53,82));
    fill_rect(r,12,106,936*g->hits/level_goal(g->level),4,rgb(106,229,191));
}
static void draw_word_progress(SDL_Renderer*r,const Game*g){
    int len=(int)strlen(g->target),gap=22,scale=(len>7?2:3);
    int total=len*(5*scale)+(len-1)*gap;
    int x=480-total/2;
    for(int i=0;i<len;i++){
        char s[2]={g->target[i],0};
        SDL_Color c=i<g->typed?rgb(112,239,178):(i==g->typed?rgb(255,224,146):rgb(184,197,224));
        draw_text(r,x,122,s,scale,c);
        fill_rect(r,x-3,149,5*scale+6,4,i<g->typed?rgb(112,239,178):rgb(71,87,125));
        x+=5*scale+gap;
    }
}
static void draw_meteor(SDL_Renderer*r,int x,int y,char ch,bool focus,bool highlight){
    const int n=14;
    SDL_FPoint pts[14];
    const float radii[]={31,28,33,30,32,27,32,29,33,30,28,33,29,32};
    float rotation=(ch-'A')*.19f;
    if(highlight){
        stroke_circle(r,x,y,37,rgb(79,214,255));
        stroke_circle(r,x,y,39,rgb(79,214,255));
    }
    for(int i=0;i<n;i++){
        float a=2*PI*i/n+rotation;
        pts[i]=(SDL_FPoint){x+cosf(a)*radii[i],y+sinf(a)*radii[i]};
    }
    for(int i=0;i<n;i++){
        float a=2*PI*(i+.5f)/n+rotation;
        int shade=(int)(24*(-cosf(a)-sinf(a)))+(i%3)*5;
        SDL_Color outer=rgb(117+shade,91+shade,72+shade);
        SDL_Vertex v[3]={{{x-4,y-5},rgb(151,122,96),{0,0}},
                         {pts[i],outer,{0,0}},{pts[(i+1)%n],outer,{0,0}}};
        SDL_RenderGeometry(r,NULL,v,3,NULL,0);
    }
    for(int i=0;i<n;i++){
        SDL_FPoint a=pts[i],b=pts[(i+1)%n];
        draw_line(r,(int)a.x,(int)a.y,(int)b.x,(int)b.y,
                  i>=7&&i<=11?rgb(178,146,115):rgb(67,51,44));
    }
    const int craters[][3]={{-15,-12,8},{15,9,7},{8,-19,5},{-12,15,5},{19,-8,3},{-22,2,3}};
    for(int i=0;i<6;i++){
        int cx=x+craters[i][0],cy=y+craters[i][1],rad=craters[i][2];
        fill_circle(r,cx,cy,rad,rgb(170,136,105));
        fill_circle(r,cx-1,cy-1,rad-1,rgb(73,55,45));
        if(rad>3)fill_circle(r,cx-1,cy-2,rad-3,rgb(95,72,55));
    }
    for(int i=0;i<35;i++){
        int dx=(i*37+ch*13)%49-24,dy=(i*23+ch*7)%49-24;
        if(dx*dx+dy*dy>610)continue;
        fill_rect(r,x+dx,y+dy,1+(i%4==0),1,rgb(i%2?175:84,i%2?143:65,i%2?111:51));
    }
    draw_line(r,x-22,y-5,x-18,y+1,rgb(73,55,45));
    draw_line(r,x-18,y+1,x-21,y+8,rgb(73,55,45));
    draw_line(r,x+10,y+20,x+3,y+16,rgb(73,55,45));
    char shadow[2]={ch,0};
    draw_center(r,x+1,y-11,shadow,4,rgb(42,31,27));
    char s[2]={ch,0};
    draw_center(r,x,y-12,s,4,focus?rgb(255,246,214):rgb(242,234,214));
}
static void meteor_swarm(SDL_Renderer*r,const Game*g){
    for(int i=0;i<g->meteor_count;i++){
        bool focus=(i==g->selected);
        bool highlight=(focus && (g->locked || (g->easy && !g->firing)));
        draw_meteor(r,(int)meteor_x(g,i),(int)meteor_y(g,i),g->meteor_letters[i],focus,highlight);
    }
}
static SDL_FPoint ship_point(float angle,float x,float y){
    float c=cosf(angle),s=sinf(angle);
    return (SDL_FPoint){480.0f+x*c-y*s,SHIP_Y+x*s+y*c};
}
static void ship_triangle(SDL_Renderer*r,float angle,
                          float ax,float ay,float bx,float by,float cx,float cy,SDL_Color color){
    SDL_Vertex v[3];
    v[0]=(SDL_Vertex){ship_point(angle,ax,ay),color,{0,0}};
    v[1]=(SDL_Vertex){ship_point(angle,bx,by),color,{0,0}};
    v[2]=(SDL_Vertex){ship_point(angle,cx,cy),color,{0,0}};
    SDL_RenderGeometry(r,NULL,v,3,NULL,0);
}
static void ship_line(SDL_Renderer*r,float a,int x1,int y1,int x2,int y2,SDL_Color col){
    SDL_FPoint p=ship_point(a,x1,y1),q=ship_point(a,x2,y2);
    draw_line(r,(int)p.x,(int)p.y,(int)q.x,(int)q.y,col);
}

static void ship_thruster(SDL_Renderer*r,float a,float x,float y,float spread,float length,float flicker,
                          SDL_Color outer,SDL_Color inner){
    ship_triangle(r,a,x-spread,y,x+spread,y,x,y+length+flicker,outer);
    ship_triangle(r,a,x-spread*0.55f,y+1,x+spread*0.55f,y+1,x,y+length*0.7f+flicker*0.7f,inner);
}
static void ship_style_0(SDL_Renderer*r,const Game*g,float a){
    ship_triangle(r,a,-8,-10,-42,23,-18,32,rgb(48,93,169));
    ship_triangle(r,a,8,-10,42,23,18,32,rgb(48,93,169));
    ship_triangle(r,a,-9,-16,-26,23,-8,18,rgb(107,168,230));
    ship_triangle(r,a,9,-16,26,23,8,18,rgb(107,168,230));
    ship_triangle(r,a,0,-46,-15,18,15,18,rgb(179,217,237));
    ship_triangle(r,a,0,-46,0,18,15,18,rgb(222,240,247));
    ship_triangle(r,a,-15,18,15,18,0,33,rgb(94,153,198));
    ship_triangle(r,a,0,-25,-8,-3,8,-3,rgb(23,49,103));
    ship_triangle(r,a,0,-21,-4,-5,4,-5,rgb(64,205,250));
    ship_line(r,a,-41,23,-22,10,rgb(129,213,245));
    ship_line(r,a,41,23,22,10,rgb(129,213,245));
    ship_line(r,a,-14,18,-14,30,rgb(255,233,145));
    ship_line(r,a,14,18,14,30,rgb(255,233,145));
    float flame=sinf(g->time*17.0f)*4.0f;
    ship_thruster(r,a,-14,30,5,15,flame,rgb(255,142,58),rgb(255,238,146));
    ship_thruster(r,a,14,30,5,15,flame,rgb(255,142,58),rgb(255,238,146));
}
static void ship_style_1(SDL_Renderer*r,const Game*g,float a){
    ship_triangle(r,a,0,-48,-17,12,17,12,rgb(230,82,92));
    ship_triangle(r,a,-17,12,-38,25,-8,29,rgb(130,26,54));
    ship_triangle(r,a,17,12,38,25,8,29,rgb(130,26,54));
    ship_triangle(r,a,-5,-16,-26,10,-4,20,rgb(255,162,174));
    ship_triangle(r,a,5,-16,26,10,4,20,rgb(255,162,174));
    ship_triangle(r,a,0,-22,-7,-4,7,-4,rgb(55,22,42));
    ship_triangle(r,a,0,-18,-4,-6,4,-6,rgb(255,240,161));
    ship_line(r,a,-37,24,-18,10,rgb(244,168,177));
    ship_line(r,a,37,24,18,10,rgb(244,168,177));
    float flame=sinf(g->time*20.0f)*5.0f;
    ship_thruster(r,a,-9,28,4,18,flame,rgb(255,135,63),rgb(255,249,171));
    ship_thruster(r,a,9,28,4,18,flame,rgb(255,135,63),rgb(255,249,171));
}
static void ship(SDL_Renderer*r,const Game*g){
    float a=g->ship_angle;
    switch(g->ship_style){
        case 1: ship_style_1(r,g,a); break;
        default: ship_style_0(r,g,a); break;
    }
}
static void hud(SDL_Renderer*r,const Game*g){
    char s[120];
    if(g->level==3){
        draw_center(r,480,118,"PALAVRA:",2,rgb(252,229,168));
        draw_word_progress(r,g);
        snprintf(s,sizeof s,"PROXIMA TECLA: %c",required_key(g));
        draw_center(r,480,165,s,2,rgb(192,215,245));
    }else{
        snprintf(s,sizeof s,"LETRA: %c   DEDO: %s",required_key(g),finger_name(required_key(g)));
        draw_center(r,480,126,s,2,rgb(250,226,171));
    }
    if(g->locked||g->easy){
        float tx=target_x(g),ty=target_y(g);
        SDL_Color beam=g->locked?rgb(101,248,202):rgb(67,101,144);
        draw_line(r,480,(int)SHIP_Y-37,(int)tx,(int)ty,beam);
    }
    snprintf(s,sizeof s,"ERROS NA LETRA: %d/5",g->letter_errors);
    draw_text(r,18,613,s,2,rgb(250,205,175));
    if(g->error_flash>0)draw_center(r,480,503,"ERROU - SIGA A TECLA ACESA",2,rgb(255,143,172));
    else if(g->locked)draw_center(r,480,503,"MIRA TRAVADA! APERTE F",2,rgb(114,252,198));
    else if(g->level==3)draw_center(r,480,503,"UMA LETRA + F PARA CADA METEORO",2,rgb(195,209,244));
    if(g->level_flash>0)draw_center(r,480,320,"NOVA FASE!",4,rgb(255,222,141));
    if(g->easy)draw_text(r,21,590,"MODO FACIL",2,rgb(151,228,194));
    draw_text(r,690,613,"F = BASE / TIRO",2,rgb(158,189,231));
}
static void overlays(SDL_Renderer*r,const Game*g){
    if(g->defeat_timer>0){
        fill_rect(r,160,205,640,250,(SDL_Color){8,22,45,245});
        stroke_rect(r,160,205,640,250,rgb(255,120,140));
        draw_center(r,480,245,"VOCE PERDEU!",4,rgb(255,143,172));
        draw_center(r,480,315,g->defeat_reason==1?"5 ERROS NA MESMA LETRA":"ASTEROIDE PASSOU DA NAVE",2,rgb(244,237,199));
        char restart[48];
        snprintf(restart,sizeof restart,"REINICIANDO NA FASE %d",g->level);
        draw_center(r,480,365,restart,2,rgb(210,224,242));
        return;
    }
    if(!g->paused&&!g->finished)return;
    fill_rect(r,160,205,640,250,(SDL_Color){8,22,45,245});
    stroke_rect(r,160,205,640,250,rgb(126,223,216));
    if(g->finished){
        draw_center(r,480,235,"PARABENS!",6,rgb(255,225,137));
        draw_center(r,480,324,"VOCE CONCLUIU AS 3 FASES",2,rgb(177,243,216));
        draw_center(r,480,377,"APERTE F1 PARA RECOMECAR",2,rgb(210,224,242));
    }else{
        draw_center(r,480,236,"PAUSA",6,rgb(255,225,137));
        draw_center(r,480,337,"APERTE ESPACO PARA VOLTAR",2,rgb(210,224,242));
    }
}
void render_game(SDL_Renderer*r,const Game*g){
    background(r,g);
    meteor_swarm(r,g);
    hud(r,g);
    ship(r,g);
    if(g->firing){
        fill_circle(r,(int)g->shot_x,(int)g->shot_y,5,rgb(255,244,163));
        fill_circle(r,(int)g->shot_x,(int)g->shot_y,2,rgb(255,255,255));
    }
    for(int i=0;i<PARTICLE_MAX;i++)if(g->particles[i].life>0){
        const Particle*p=&g->particles[i];
        fill_rect(r,(int)p->x,(int)p->y,5,5,p->color);
    }
    draw_keyboard(r,g);
    overlays(r,g);
    SDL_RenderPresent(r);
}
