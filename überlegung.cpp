struct Panel
{
    int originX; // Startposition im physikalischen Strip
    bool rotate90;
    bool rotate180;
    bool rotate270;
};

// Hilfsfunktion: rechne (x,y) → LED Index
int xyToIndex(int x, int y, Panel panels[4])
{
    // logischer Block (0–3)
    int matrixIndex = x / 10;

    // hole passendes Panel aus deiner Mapping-Tabelle
    Panel p = panels[matrixIndex];

    // lokale Koordinaten im 10x10 Panel
    int localX = x - (matrixIndex * 10);
    int localY = y;

    // Rotation anwenden
    int tx = localX;
    int ty = localY;

    if (p.rotate90)
    {
        int tmp = tx;
        tx = ty;
        ty = 9 - tmp;
    }
    if (p.rotate180)
    {
        tx = 9 - tx;
        ty = 9 - ty;
    }
    if (p.rotate270)
    {
        int tmp = tx;
        tx = 9 - ty;
        ty = tmp;
    }

    // lokaler Index im Panel
    int localIndex = ty * 10 + tx;

    // globaler Index im LED-Strip
    int ledpos = p.originX + localIndex;

    return ledpos;
}

Panel panel_1_unten[4] = {
    {10, false, false, false},
    {20, false, false, false},
    {30, false, false, false},
    {40, false, false, false}};

Panel panel_2_unten[4] = {
    {0, false, false, true},
    {40, true, false, false},
    {50, false, true, false},
    {20, false, false, true}};

Panel panel_3_unten[4] = {
    {0, false, true, false},
    {10, true, false, false},
    {50, false, false, true},
    {30, false, false, true}};

Panel panel_4_unten[4] = {
    {0, true, false, false},
    {20, true, false, false},
    {50, false, false, false},
    {40, false, false, true}};

Panel panel_5_unten[4] = {
    {0, false, false, false},
    {30, true, false, false},
    {50, true, false, false},
    {10, false, false, true}};

Panel panel_6_unten[4] = {
    {10, false, true, false},
    {40, false, true, false},
    {30, false, true, false},
    {20, false, true, false}};
