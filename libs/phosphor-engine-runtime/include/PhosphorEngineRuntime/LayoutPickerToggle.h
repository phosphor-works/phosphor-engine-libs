// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <PhosphorEngineRuntime/IOverlayService.h>

namespace PhosphorEngineRuntime {

/// The close half of a press of the layout picker shortcut. The shortcut
/// toggles the picker, as the cheatsheet shortcut toggles the cheatsheet: a
/// press while the picker is visible hides it, on whichever screen it is.
/// Returns true when the press closed the picker. The caller then must not
/// run its open path. Returns false, and changes nothing, when the picker is
/// hidden.
///
/// The visible state is the overlay's own flag, so a picker that Escape, a
/// backdrop click or a pick closed opens again on the next press.
inline bool closeLayoutPickerOnPress(IOverlayService& overlay)
{
    if (!overlay.isLayoutPickerVisible()) {
        return false;
    }
    overlay.hideLayoutPicker();
    return true;
}

} // namespace PhosphorEngineRuntime
