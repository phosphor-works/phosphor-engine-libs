-- SPDX-FileCopyrightText: 2026 Phosphor Works Team
-- SPDX-License-Identifier: LGPL-2.1-or-later

local pluau = pluau

return pluau.algorithm {
    metadata = {
        name = "Dwindle",
        id = "dwindle",
        description = "Each new window gets a smaller split, alternating direction",
        producesOverlappingZones = false,
        supportsMasterCount = false,
        supportsSplitRatio = true,
        defaultSplitRatio = 0.5,
        defaultMaxWindows = 5,
        minimumWindows = 1,
        zoneNumberDisplay = "all",
        supportsMemory = false,
        customParams = {
            pluau.splitSchemeParam(pluau.SPLIT_ALTERNATE),
            pluau.mirrorParam(),
        },
    },

    tile = function(ctx)
        local count = ctx.windowCount
        local area = ctx.area
        local early = pluau.guardArea(area, count)
        if early then return early end
        -- splitRatio is clamped inside dwindleLayout()
        local zones = pluau.dwindleLayout(area, count, ctx.splitRatio, ctx.innerGap, ctx.minSizes,
            pluau.splitScheme(ctx, pluau.SPLIT_ALTERNATE))
        if pluau.mirrored(ctx) then
            pluau.mirrorZones(zones, area)
        end
        return zones
    end,
}
