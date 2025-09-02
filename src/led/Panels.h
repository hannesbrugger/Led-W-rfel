

#ifndef PANELS_H
#define PANELS_H

struct Panel
{
    int originX; // Startposition im physikalischen Strip
    bool rotate90;
    bool rotate180;
    bool rotate270;
};

// Panelgruppen
extern Panel panel_1_unten[4];
extern Panel panel_2_unten[4];
extern Panel panel_3_unten[4];
extern Panel panel_4_unten[4];
extern Panel panel_5_unten[4];
extern Panel panel_6_unten[4];

// Array für Zugriff über Index
extern Panel *panels[6];

#endif
