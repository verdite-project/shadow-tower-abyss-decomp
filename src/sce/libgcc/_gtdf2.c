/* STA: the soft-double "greater than" the game's CodeWarrior code calls for
 * a double compare (a > b), linked right after crt0 (not in kfiv-decomp).
 * _dpfgt is the name mwccps2 gives the call it generates; dpcmp is libgcc's
 * three-way compare. */
int dpcmp(double a, double b);

int _dpfgt(double a, double b) {
    return dpcmp(a, b) > 0;
}
