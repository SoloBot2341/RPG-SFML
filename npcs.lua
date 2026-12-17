NPC_NAMES = {
    GALE = 1,
    SHARLE = 2
}

function NewNPCData()
    return {
        positions = {},
        dialogues = {}
    }
end

NPCS = {}

-- GALE
NPCS[NPC_NAMES.GALE] = NewNPCData()
NPCS[NPC_NAMES.GALE].positions[1] = {300, 300}
NPCS[NPC_NAMES.GALE].dialogues[1] = {
    "What do we have here..., You're an escapade right? Haven't seen one around in a while.",
    "Wait a second, no arms? You're an amputee? Hahaha!", 
    "Daring to get killed, eh? Heheheh.",
    "Good graces, escapade, you'll need it, aheheh.",
    "Tell you what, I'll give you a request: Slay every roll-tik you see.",
    "Do that and you might gain a little guts, no arms."
}

-- SHARLE
NPCS[NPC_NAMES.SHARLE] = NewNPCData()
NPCS[NPC_NAMES.SHARLE].positions[2] = {450, 500}
NPCS[NPC_NAMES.SHARLE].dialogues[2] = {
    "Wandering alone, handsome escapade?",
    "Perhaps I should show you what these backshots feel like... uwu."
}
