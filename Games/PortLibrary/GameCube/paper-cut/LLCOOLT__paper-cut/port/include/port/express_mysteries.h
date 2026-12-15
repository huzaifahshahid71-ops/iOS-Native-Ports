#ifndef PORT_EXPRESS_MYSTERIES_H
#define PORT_EXPRESS_MYSTERIES_H

/* Excess Express mysteries (ballot 2 #5; "express_mysteries", Modes > After the story, off by default):
 * adds short, self-contained mysteries on repeat rides of the Excess Express after Chapter 6. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_EXPRESS_MYSTERIES_KEY "express_mysteries"

int portExpressMysteriesOn(void);
void portExpressMysteriesInit(void);

#ifdef __cplusplus
}
#endif

#endif
