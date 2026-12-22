#include "lagspr.h"

static Screen *lag_screen;
static void (*chained)(void *ctx, Cpu *cpu, uint16_t vector);

int lagspr_in_build(uint8_t bank, uint16_t pc)
{
    /* bank 6: loc_80d9 .. update_stage5_entity_metasprite_attributes ($80D9-$8243), sub_8c15 ($8C15-$8E9E) */
    return bank == 6 && ((pc >= 0x80D9 && pc <= 0x8243) || (pc >= 0x8C15 && pc <= 0x8E9E));
}

static void on_vector(void *ctx, Cpu *cpu, uint16_t vector)
{
    Nes *n = ctx;
    if (chained)
        chained(ctx, cpu, vector);
    if (vector == 0xFFFA && lag_screen) /* the PC of the interrupted instruction has just been pushed */
        screen_note_nmi(lag_screen, lagspr_in_build(n->prg_bank, cpu->pc), n->ram + 0x200, n->ppu.chr);
}

void lagspr_attach(Nes *nes, Screen *scr)
{
    if (nes->cpu.vector_hook != on_vector)
        chained = nes->cpu.vector_hook;
    nes->cpu.vector_hook = on_vector;
    lag_screen = scr;
}
