# =============================================================================
# CMSDK GPIO Peripheral Model
# Cortex-M4F | Renode
#
# Implements the basic CMSDK GPIO registers required by this project.
# This is a functional software test model, not a cycle-accurate hardware model.
# =============================================================================

GPIO_PIN_MASK = 0xFFFF

# Register offsets
REG_DATA          = 0x000
REG_DATAOUT       = 0x004
REG_OUTENABLESET  = 0x010
REG_OUTENABLECLR  = 0x014
REG_ALTFUNCSET    = 0x018
REG_ALTFUNCCLR    = 0x01C
REG_INTENSET      = 0x020
REG_INTENCLR      = 0x024
REG_INTTYPESET    = 0x028
REG_INTTYPECLR    = 0x02C
REG_INTPOLSET     = 0x030
REG_INTPOLCLR     = 0x034
REG_INTSTATUS     = 0x038

if request.IsInit:
    dataout = 0
    output_enable = 0
    altfunc = 0
    interrupt_enable = 0
    interrupt_type = 0
    interrupt_polarity = 0
    interrupt_status = 0

    # Simulated external input levels.
    external_input = 0

elif request.IsRead:
    offset = request.Offset

    if offset == REG_DATA:
        # Output pins read back their output latch.
        # Input pins read the simulated external input level.
        request.Value = (
            (dataout & output_enable) |
            (external_input & ~output_enable)
        ) & GPIO_PIN_MASK

    elif offset == REG_DATAOUT:
        request.Value = dataout

    elif offset in (REG_OUTENABLESET, REG_OUTENABLECLR):
        request.Value = output_enable

    elif offset in (REG_ALTFUNCSET, REG_ALTFUNCCLR):
        request.Value = altfunc

    elif offset in (REG_INTENSET, REG_INTENCLR):
        request.Value = interrupt_enable

    elif offset in (REG_INTTYPESET, REG_INTTYPECLR):
        request.Value = interrupt_type

    elif offset in (REG_INTPOLSET, REG_INTPOLCLR):
        request.Value = interrupt_polarity

    elif offset == REG_INTSTATUS:
        request.Value = interrupt_status

    else:
        request.Value = 0

elif request.IsWrite:
    offset = request.Offset
    value = request.Value & GPIO_PIN_MASK

    if offset in (REG_DATA, REG_DATAOUT):
        dataout = value

    elif offset == REG_OUTENABLESET:
        output_enable |= value

    elif offset == REG_OUTENABLECLR:
        output_enable &= ~value

    elif offset == REG_ALTFUNCSET:
        altfunc |= value

    elif offset == REG_ALTFUNCCLR:
        altfunc &= ~value

    elif offset == REG_INTENSET:
        interrupt_enable |= value

    elif offset == REG_INTENCLR:
        interrupt_enable &= ~value

    elif offset == REG_INTTYPESET:
        interrupt_type |= value

    elif offset == REG_INTTYPECLR:
        interrupt_type &= ~value

    elif offset == REG_INTPOLSET:
        interrupt_polarity |= value

    elif offset == REG_INTPOLCLR:
        interrupt_polarity &= ~value

    elif offset == REG_INTSTATUS:
        # Write-one-to-clear interrupt status.
        interrupt_status &= ~value

    self.NoisyLog(
        "CMSDK GPIO WRITE: offset=0x%x value=0x%x "
        "DATAOUT=0x%x OUTENABLE=0x%x"
        % (offset, value, dataout, output_enable)
    )
