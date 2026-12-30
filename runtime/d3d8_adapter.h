/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef DOA2U_RECOMP_D3D8_ADAPTER_H
#define DOA2U_RECOMP_D3D8_ADAPTER_H

#include "runtime.h"
#include "d3d_presenter.h"

/* Verified 5849 library-static block holding the active fixed-function
   vertex declaration image. */
#define RECOMP_D3D_DEFAULT_DECLARATION 0x001608a0u

#ifdef __cplusplus
extern "C" {
#endif

RecompFunction recomp_d3d8_lookup_manual(uint32_t address);
uint32_t recomp_d3d8_require_device(void);
void recomp_d3d8_target(RecompD3dPresenterTarget *target);
/* The guest address of the device's own depth buffer. */
uint32_t recomp_d3d8_main_depth_data(void);
void recomp_d3d8_submit(const RecompD3dPresenterCommand *command);
bool recomp_d3d8_draw_has_coverage(const RecompD3dPresenterDrawCommand *draw);
void recomp_d3d8_release_memory(uint32_t base, uint32_t size);
void recomp_d3d8_invalidate_textures(uint32_t base, uint32_t size);
void recomp_d3d8_shutdown(void);
/* Clears the main target, draws a BGRA card at level (0 black..255 full)
   and presents it. Call from recomp_d3d_present_hook, between guest frames. */
void recomp_d3d8_present_card(const uint32_t *pixels, uint32_t width, uint32_t height,
    float display_aspect, uint8_t level);
/* The presenter, once CreateDevice made it (NULL before). */
RecompD3dPresenter *recomp_d3d8_presenter(void);
/* Swaps presented so far (the guest's frame counter). */
uint32_t recomp_d3d8_swap_counter(void);
/* Optional host hook run once per Swap, after the frame counter updates. */
extern void (*recomp_d3d_present_hook)(uint32_t swap_counter);

/* The picture's shape, in the game's 16:9 mode: its fights 16:9 and the rest 4:3, each in its right shape; all of it
   over the whole width, the menus and the 2D a third too wide (as the Xbox's own on a 16:9 television); or all 4:3. */
enum { SC2_PICTURE_WIDE_FIGHTS = 0, SC2_PICTURE_STRETCHED = 1, SC2_PICTURE_4_3 = 2 };
extern int sc2_picture_shape;
/* The frame being drawn is to be shown 4:3 / is a 16:9 one whose 2D is to be narrowed to its shape. */
bool sc2_frame_narrow(void);
bool sc2_frame_narrow_2d(void);
/* In a present's effective_flags (the Switch's presenter): show the frame 4:3, black at the sides. */
#define RECOMP_PRESENT_NARROW 0x100u

#ifdef __cplusplus
}
#endif
#endif
