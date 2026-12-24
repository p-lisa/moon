#pragma once

// rows: nb of lines to display (<=4)
// scaleX, scaleY: scaling factor of the letters
// next: following text effect

namespace catalog {
struct Message { const char* lines[6]; int rows, scaleX, scaleY; const Message *next = nullptr; };

static constexpr Message moreKitties = {{"KITTY", "KITTY", "KITTY", "KITTY"}, 4, 4, 4};
static constexpr Message aside = {{"J'AI PEUR"}, 1, 2, 2};
static constexpr Message thought = {{"JE PENSE", "À TOI"}, 2, 2, 2};
static constexpr Message question = {{"EST-CE QUE", "TU PENSES", "À MOI ?"}, 3, 2, 2};
static constexpr Message ciao = {{"C'EST CIAO"}, 1, 2, 2};

// note: & gets the memory addr of the obj

static constexpr Message messages[] = {
    {{"RETRO", "GRADE"}, 2, 4, 7},
    {{"QUEER", "MOON", "GRAVITY"}, 3, 2, 3},
    {{"IDK", "JPP", "IDK", "JPP"}, 4, 5, 4},
    {{"DÉSO"}, 1, 5, 8, &ciao}, 
    {{"RIEN DE", "GRAVE"}, 2, 3, 6},
    {{"SLEEP", "MODE"}, 2, 4, 6},
    {{"HIT", "MACHINE"}, 2, 3, 6},
    {{"SOLEILLES"}, 1, 2, 6},
    {{"DÉPHASÉE"}, 1, 2, 6},
    {{"PLZ", "DISTURB"}, 2, 3, 6},
    {{"HEAVEN", "CONCIERGE", "CLUB"}, 3, 3, 4},
    {{"BEAUCOUP", "D'AMI.E.S"}, 2, 2, 6},
    {{"MAUVAIS", "SIGNE"}, 2, 3, 6},
    {{"END OF", "PHASE", "{number}"}, 3, 3, 5},
    {{"OUT OF", "OFFICE"}, 2, 3, 6},
    {{"SENT", "FROM", "MY"}, 3, 3, 3},
    {{"VU À", "03:42"}, 2, 4, 6},
    {{"C'EST", "DUR À", "DIRE", "MAIS"}, 4, 4, 4, &aside},
    {{"HERE", "KITTY", "KITTY"}, 3, 4, 5, &moreKitties},
    {{"22H22"}, 1, 4, 7, &thought},
};
}
