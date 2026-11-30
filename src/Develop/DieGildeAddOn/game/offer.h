#ifndef OFFER_H
#define OFFER_H

/* The native cdecl callbacks use zero, one, or both dispatch arguments. */
typedef int (__cdecl *OfferEffect)();

typedef struct {
    int id;
    int reuseDelay;
    int crimeKind;
    float aiWeight;
    unsigned int flags;
    OfferEffect run;
    unsigned short textId;
    unsigned short level;
} Offer;

extern Offer gm_SpecialObjectOffers[66];
extern int gm_SpecialObjectOfferCount;

#endif
