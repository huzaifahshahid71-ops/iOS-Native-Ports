#ifndef OPENBLOOD_PORT_HITMAN3_CAMERA__SDL_OVERLAYWIDESCREENSDL_H
#define OPENBLOOD_PORT_HITMAN3_CAMERA__SDL_OVERLAYWIDESCREENSDL_H

class ZCAMERA;

// True for the overlay camera (ZHM3OverlayCameraClass) while it shows a mask
// that covers the whole 4:3 picture: the binoculars, a keyhole, a closet's slats
// or a scope without the centre camera. In widescreen the view clears the
// picture's sides black before such a mask is drawn (overlaywidescreensdl.cpp).
bool PortOverlayCoversPicture(ZCAMERA *pCamera);
// True for the overlay camera (ZHM3OverlayCameraClass): its masks and the
// picture-in-picture border are drawn slightly larger than the picture
// (zoldviewsdl.cpp, UpdateMatrices).
bool PortIsOverlayCamera(const ZCAMERA *pCamera);

#endif
