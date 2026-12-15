#ifndef PORT_REMAKE_LAYOUT_H
#define PORT_REMAKE_LAYOUT_H
/* The remake's 2D layouts, read at run time from the player's own remake folder (port/include/port/remake_music.h's
 * link; port/settings/hd/remake_layout.cpp). A remake UI file (ui/<dir>/<name>.bfres.zst) is a model whose skeleton is
 * the layout: each bone a place (its world x, y in the remake's 1920 x 1080 units from the screen's middle, y up), each
 * shape a picture's box on its bone, each skeletal animation a layout's motion. Paper Cut keeps none of these numbers:
 * the draw code asks for bones by their names. Nothing is written or kept outside memory. */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortRemakeLayout PortRemakeLayout;

/* The layout in rel (a path in the remake's RomFS: "ui/menu/Tab.bfres.zst"), read once and kept; NULL when the
 * remake's folder has no such file (or it is not a layout this reader knows) */
const PortRemakeLayout* portRemakeLayout(const char* rel);
/* bone's place in the layout's rest pose (its parents' places and scales applied): 1 with x, y; 0 no such bone */
int portRemakeLayoutBone(const PortRemakeLayout* l, const char* bone, float* x, float* y);
/* bone's scale in the rest pose (its parents' scales applied): 1 with sx, sy; 0 no such bone */
int portRemakeLayoutScale(const PortRemakeLayout* l, const char* bone, float* sx, float* sy);
/* the box of the first shape on bone, in the bone's own units (x0, y0 its lower left, x1, y1 its upper right) */
int portRemakeLayoutBox(const PortRemakeLayout* l, const char* bone, float* x0, float* y0, float* x1, float* y1);
/* one value of bone in animation anim at frame (0-2 scale x y z, 3-6 rotation, 7-9 translation x y z, its own;
 * the animation's base where it has no curve for it, the rest pose's where it has none for the bone); 1 found */
int portRemakeLayoutAnim(const PortRemakeLayout* l, const char* anim, const char* bone, int value, float frame,
                         float* out);
/* a material's float parameter (diffuse, ambient, opacity, ...): up to n of its values into out; how many it has
 * (0: no such material or parameter) */
int portRemakeLayoutParam(const PortRemakeLayout* l, const char* material, const char* param, float* out, int n);
/* a material animation's shader parameter (material's param, component 0-3) at frame: its curve's value or its
 * constant; 1 found (0: the animation doesn't animate it). portRemakeLayoutMatAnimFrames: its length, -1 none */
int portRemakeLayoutMatAnim(const PortRemakeLayout* l, const char* anim, const char* material, const char* param,
                            int component, float frame, float* out);
int portRemakeLayoutMatAnimFrames(const PortRemakeLayout* l, const char* anim);
/* the animation's length in frames (0 a still pose); -1 no such animation */
int portRemakeLayoutAnimFrames(const PortRemakeLayout* l, const char* anim);

#ifdef __cplusplus
}
#endif
#endif
