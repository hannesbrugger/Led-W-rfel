#include "Panels.h"

Panel panel_1_unten[4] = {
    {100, false, false, false},
    {200, false, false, false},
    {300, false, false, false},
    {400, false, false, false}};

Panel panel_2_unten[4] = {
    {0, false, false, true},
    {400, true, false, false},
    {500, false, true, false},
    {200, false, false, true}};

Panel panel_3_unten[4] = {
    {0, false, true, false},
    {100, true, false, false},
    {500, false, false, true},
    {300, false, false, true}};

Panel panel_4_unten[4] = {
    {0, true, false, false},
    {200, true, false, false},
    {500, false, false, false},
    {400, false, false, true}};

Panel panel_5_unten[4] = {
    {0, false, false, false},
    {300, true, false, false},
    {500, true, false, false},
    {100, false, false, true}};

Panel panel_6_unten[4] = {
    {100, false, true, false},
    {400, false, true, false},
    {300, false, true, false},
    {200, false, true, false}};

Panel *panels[6] = {
    panel_1_unten,
    panel_2_unten,
    panel_3_unten,
    panel_4_unten,
    panel_5_unten,
    panel_6_unten};