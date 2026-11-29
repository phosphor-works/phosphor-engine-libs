// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// The four per-authoring-model pack validators for phosphor-pack-validate.
// Each reproduces the matching runtime's GLSL assembly (entry scaffold +
// generated p_<id> preamble + include expansion) and bakes every stage through
// headless glslang. main.cpp owns argument parsing and dispatch; these do the
// per-pack work. Each returns the number of errors found for one pack dir.

#pragma once

class QString;
class QTextStream;

namespace PhosphorPackValidate {

// zone/overlay packs (packs/overlay/*): ShaderRegistry metadata + the zone entry
// scaffold (pZone/pImage); validates frag, multipass buffers, and vertex stage.
int validatePack(const QString& packDir, QTextStream& out);

// animation/transition packs (packs/animation/*): AnimationShaderEffect + the
// animation entry scaffold (pTransition / pIn+pOut) + paramPreamble. Every pack's
// fragment and declared vertex compile for Qt-RHI previews and classic GL.
// Requires glslangValidator or glslang on PATH for the compositor branch.
int validateAnimationPack(const QString& packDir, QTextStream& out);

// surface/decoration packs (packs/surface/*): SurfaceShaderEffect + paramPreamble;
// validates effect.frag, buffer passes, and the shared vertex stage.
int validateSurfacePack(const QString& packDir, QTextStream& out);

// pointer packs (packs/pointer/*): PointerShaderEffect + the pPointer entry
// scaffold + paramPreamble; validates effect.frag and the buffer passes on
// both the preview and the compositor dialect, and the shared vertex stage
// on the preview dialect.
int validatePointerPack(const QString& packDir, QTextStream& out);

} // namespace PhosphorPackValidate
