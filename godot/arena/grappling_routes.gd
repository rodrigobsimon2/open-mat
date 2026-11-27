extends RefCounted
## Curated prototype routes; destination labels still require human visual validation.

const STATE_IDLE_CLIPS: Dictionary = {
	"NEUTRAL": "AA000_00",
	"CLINCH_MUE": "CA010_02",
	"CLINCH_L_SCT": "CB010_00",
	"CLINCH_D_UNDER": "CD010_00",
	"CLINCH_OVERUNDER": "CE010_02",
	"GROUND_OPENGUARD": "HA000_00",
	"GROUND_OPENGUARDCLINCH": "HB000_02",
	"GROUND_HALFGUARD": "HD000_00",
	"GROUND_SIDECTRL": "HG000_00",
	"GROUND_MOUNT": "HJ000_00",
	"GROUND_BACKMOUNTNORMAL": "HM000_00",
	"GROUND_BACKSIDECTRL": "HT000_00",
	"GROUND_NORTHSOUTHNORMAL": "HQ000_00",
	"GROUND_SPRAWLNORMAL": "HR000_00",
	"SUBMIT_KIMURA_HALF": "LB000_00",
	"SUBMIT_KATAGATAME_MOUNT": "LC000_00",
	"SUBMIT_ARMBAR_MOUNT": "LD000_00",
	"SUBMIT_RNC": "LE000_00",
	"SUBMIT_KIMURA_SIDE": "LL000_00",
	"SUBMIT_CHOKENORTHSOUTH": "LN000_00",
	"SUBMIT_GUILLOTINE_SPRAWL": "LT000_00",
	"SUBMIT_KNEEBAR": "LA000_00",
	"SUBMIT_HEELHOOK": "LP000_00",
	"SUBMIT_ACHILLES": "LQ000_00",
	"SUBMIT_TOEHOLD": "LR000_00",
	"SUBMIT_INSIDE_HEELHOOK": "KJ000_00",
	"SUBMIT_TRIANGLE_GUARD": "LF000_00",
	"SUBMIT_KIMURA_GUARD": "LK000_00",
	"SUBMIT_OMOPLATA": "LS000_00",
	"SUBMIT_ARMBAR_GUARD": "LH000_00",
	"CLINCH_SINGLELEG": "EL010_00",
	"CLINCH_BODYLOCK": "CG010_00",
}

const STATE_ROLE_TITLES: Dictionary = {
	"NEUTRAL": "Em Pé (Troca de Pegadas / Footwork)",
	"CLINCH_L_SCT": "Clinch: Single Collar Tie (Pegada de Nuca)",
	"CLINCH_OVERUNDER": "Clinch: Over-Under (Esgrima 50/50)",
	"CLINCH_D_UNDER": "Clinch: Dupla Esgrima (Double Underhooks)",
	"CLINCH_MUE": "Clinch: Domínio Duplo de Nuca",
	"GROUND_SPRAWLNORMAL": "Por Cima: Front Headlock / Sprawl (Domínio de Cabeça)",
	"GROUND_OPENGUARD": "Por Cima: Passando a Guarda Aberta",
	"GROUND_OPENGUARDCLINCH": "Por Cima: Dentro da Guarda Fechada",
	"GROUND_HALFGUARD": "Por Cima: Passando a Meia-Guarda",
	"GROUND_SIDECTRL": "Por Cima: Cem-Quilos (Side Control)",
	"GROUND_NORTHSOUTHNORMAL": "Por Cima: Norte-Sul (North-South)",
	"GROUND_MOUNT": "Por Cima: Montada Completa (Full Mount)",
	"GROUND_BACKMOUNTNORMAL": "Costas: Domínio das Costas com Ganchos (Back Mount)",
	"GROUND_BACKSIDECTRL": "Turtle: Controle por Cima sem Ganchos",
	"SUBMIT_KIMURA_HALF": "Finalização Encaixada: Kimura da Meia-Guarda",
	"SUBMIT_KATAGATAME_MOUNT": "Finalização Encaixada: Katagatame da Montada",
	"SUBMIT_ARMBAR_MOUNT": "Finalização Encaixada: Armlock da Montada",
	"SUBMIT_RNC": "Finalização Encaixada: Mata-Leão (Rear Naked Choke)",
	"SUBMIT_KIMURA_SIDE": "Finalização Encaixada: Kimura do Cem-Quilos",
	"SUBMIT_CHOKENORTHSOUTH": "Finalização Encaixada: Estrangulamento Norte-Sul",
	"SUBMIT_GUILLOTINE_SPRAWL": "Finalização Encaixada: Guilhotina / Anaconda do Front Headlock",
	"SUBMIT_KNEEBAR": "Chave de Perna Encaixada: Kneebar (Chave de Joelho)",
	"SUBMIT_HEELHOOK": "Chave de Pé Encaixada: Heel Hook (Chave de Calcanhar)",
	"SUBMIT_ACHILLES": "Chave de Pé Encaixada: Achilles Lock (Chave de Pé Reta)",
	"SUBMIT_TOEHOLD": "Chave de Pé Encaixada: Toe Hold",
	"SUBMIT_INSIDE_HEELHOOK": "Chave de Pé Encaixada: Inside Heel Hook",
	"SUBMIT_TRIANGLE_GUARD": "Finalização Encaixada: Triângulo da Guarda",
	"SUBMIT_KIMURA_GUARD": "Finalização Encaixada: Kimura da Guarda",
	"SUBMIT_OMOPLATA": "Finalização Encaixada: Omoplata",
	"SUBMIT_ARMBAR_GUARD": "Finalização Encaixada: Armlock da Guarda",
	"CLINCH_SINGLELEG": "Single Leg (Segurando uma Perna)",
	"CLINCH_BODYLOCK": "Clinch: Cinturada (Body Lock)",
}

## Titles while Blue plays track B of the state's idle (underneath).
const BOTTOM_ROLE_TITLES: Dictionary = {
	"GROUND_OPENGUARDCLINCH": "Por Baixo: Guarda Fechada (Você Puxou a Guarda)",
	"GROUND_OPENGUARD": "Por Baixo: Guarda Aberta",
}

const STATE_TRANSITIONS: Dictionary = {
	"NEUTRAL": {
		"minor": {"clip": "FB055_00", "next": "CLINCH_L_SCT", "label": "Buscar Single Collar Tie (Pegada de Nuca)"},
		"major": {"clip": "FB052_00", "next": "CLINCH_OVERUNDER", "label": "Buscar Over-Under (Esgrima)"},
		"takedown": {"clip": "MD100_00", "next": "GROUND_SIDECTRL", "label": "Entrada de Queda (Double Leg -> Cem-Quilos)"},
		# Original 59000: both start standing, end in inside heel hook (S27).
		# Needs space: the roll is a dive from outside clinch range (operator, 24/11/2026).
		# Single leg exists only at the cage in the original (CLINCH_SINGLELEG_CAGE);
		# open-mat entry is an adaptation and EL000 starts already level-changed.
		"pull": {"clip": "EL000_00", "next": "CLINCH_SINGLELEG", "max_range_m": 1.8, "label": "Entrada de Single Leg (Pegar uma Perna)"},
		"sub_alt": {"clip": "59000_00", "next": "SUBMIT_INSIDE_HEELHOOK", "min_range_m": 1.0, "max_range_m": 1.8, "label": "Rolar para Inside Heel Hook (Imanari Roll, 1,0–1,8 m)"},
	},
	"CLINCH_L_SCT": {
		"pull": {"clip": "10600_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Puxar para a Guarda Fechada (Você Fica por Baixo)"},
		"minor": {"clip": "CB501_00", "next": "CLINCH_D_UNDER", "label": "Pummel por Dentro -> Dupla Esgrima (Double Underhooks)"},
		# Original CB800 (S: ARMBAR_FROM_B): end pose equals LH000's start, attacker on A.
		"sub": {"clip": "CB800_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Flying Armbar (Pular e Esticar o Braço)"},
		"major": {"clip": "MC101_00", "next": "GROUND_SPRAWLNORMAL", "label": "Snapdown -> Puxar para Front Headlock (Sprawl)"},
		"takedown": {"clip": "11601_00", "next": "GROUND_SIDECTRL", "label": "Queda do Collar Tie -> Cair por Cima no Cem-Quilos"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Desengajar do Clinch (Empurrar e Afastar)"},
	},
	"CLINCH_MUE": {
		"pull": {"clip": "10302_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Puxar para a Guarda Fechada (Você Fica por Baixo)"},
		"minor": {"clip": "CB501_00", "next": "CLINCH_D_UNDER", "label": "Pummel por Dentro -> Dupla Esgrima"},
		"major": {"clip": "MC101_00", "next": "GROUND_SPRAWLNORMAL", "label": "Snapdown -> Front Headlock"},
		"takedown": {"clip": "11601_00", "next": "GROUND_SIDECTRL", "label": "Queda -> Cair por Cima no Cem-Quilos"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Desengajar do Clinch"},
	},
	"CLINCH_OVERUNDER": {
		"pull": {"clip": "12105_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Puxar para a Guarda Fechada (Você Fica por Baixo)"},
		"minor": {"clip": "CE501_00", "next": "CLINCH_L_SCT", "label": "Mudar Pegada -> Single Collar Tie"},
		"major": {"clip": "CE502_00", "next": "CLINCH_D_UNDER", "label": "Ganhar Dupla Esgrima (Double Underhooks)"},
		"takedown": {"clip": "12101_00", "next": "GROUND_SIDECTRL", "label": "Queda de Esgrima -> Cair por Cima no Cem-Quilos"},
		# Original CE800: jumping inside heel hook from over-under (S27).
		"sub": {"clip": "CE800_00", "next": "SUBMIT_INSIDE_HEELHOOK", "label": "Pular para Inside Heel Hook"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Desengajar do Clinch (Empurrar)"},
	},
	"CLINCH_D_UNDER": {
		"pull": {"clip": "11604_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Puxar para a Guarda Fechada (Você Fica por Baixo)"},
		"minor": {"clip": "CE501_00", "next": "CLINCH_OVERUNDER", "label": "Voltar para Over-Under"},
		"r1": {"clip": "CD501_00", "next": "CLINCH_BODYLOCK", "label": "Trancar as Mãos -> Cinturada (Body Lock)"},
		"major": {"clip": "12101_00", "next": "GROUND_SIDECTRL", "label": "Queda de Bodylock -> Cair por Cima no Cem-Quilos"},
		"takedown": {"clip": "12101_00", "next": "GROUND_SIDECTRL", "label": "Queda de Cinturada -> Cem-Quilos"},
		"escape": {"clip": "CB900_00", "next": "NEUTRAL", "label": "Desengajar do Clinch"},
	},
	"CLINCH_SINGLELEG": {
		# 63102 ends on mirrored side control (0.01 m from the mirrored HG000).
		"minor": {"clip": "63102_00", "side": -1, "next": "GROUND_SIDECTRL", "label": "Queda do Single Leg -> Cem-Quilos"},
		"major": {"clip": "63100_00", "next": "GROUND_OPENGUARDCLINCH", "label": "Queda do Single Leg -> Dentro da Guarda Fechada"},
		# Original EL402 goes to double underhooks at the cage; ends 0.16 m from CG010.
		"r1": {"clip": "EL402_00", "next": "CLINCH_BODYLOCK", "label": "Subir pela Perna -> Cinturada (Body Lock)"},
		"escape": {"clip": "EL700_00", "next": "NEUTRAL", "label": "Soltar a Perna -> Voltar em Pé"},
	},
	"CLINCH_BODYLOCK": {
		"minor": {"clip": "14101_00", "next": "GROUND_SIDECTRL", "label": "Queda de Cinturada -> Cem-Quilos"},
		"major": {"clip": "14230_00", "next": "GROUND_BACKSIDECTRL", "label": "Queda de Cinturada -> Por Cima do Turtle"},
		"takedown": {"clip": "CG501_00", "next": "GROUND_OPENGUARD", "label": "Rasteira da Cinturada -> Guarda Aberta por Cima"},
	},
	"GROUND_SPRAWLNORMAL": {
		"escape": {"clip": "HT200_00", "reverse": true, "next": "GROUND_BACKSIDECTRL", "label": "Girar de Volta -> Retornar ao Turtle"},
		"minor": {"clip": "HR201_00", "next": "GROUND_BACKSIDECTRL", "label": "Girar para o Lado -> Retornar ao Turtle"},
		"major": {"clip": "HR203_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Girar pelas Costas -> Pegar as Costas com Ganchos"},
		"sub": {"clip": "HR251_00", "next": "SUBMIT_GUILLOTINE_SPRAWL", "label": "Encaixar Guilhotina / Anaconda do Front Headlock"},
	},
	"GROUND_OPENGUARDCLINCH": {
		"minor": {"clip": "HB202_00", "next": "GROUND_OPENGUARD", "label": "Posturar e Abrir a Guarda Fechada"},
		"major": {"clip": "HA200_00", "next": "GROUND_HALFGUARD", "label": "Abrir Guarda -> Entrar na Meia-Guarda"},
	},
	"GROUND_OPENGUARD": {
		"minor": {"clip": "HA200_00", "next": "GROUND_HALFGUARD", "label": "Knee Slice -> Entrar na Meia-Guarda"},
		"major": {"clip": "HA202_00", "next": "GROUND_SIDECTRL", "label": "Passagem Toreando -> Cem-Quilos"},
		"escape": {"clip": "HA224_00", "next": "NEUTRAL", "label": "Afastar das Pernas -> Voltar a Luta em Pé"},
		# Original HA250/253/254/255: passer attacks the legs from open guard.
		"sub": {"clip": "HA250_00", "next": "SUBMIT_KNEEBAR", "label": "Atacar Kneebar da Guarda Aberta"},
		"sub_alt": {"clip": "HA253_00", "next": "SUBMIT_HEELHOOK", "label": "Atacar Heel Hook da Guarda Aberta"},
		"sub_third": {"clip": "HA254_00", "next": "SUBMIT_ACHILLES", "label": "Atacar Achilles Lock da Guarda Aberta"},
		"sub_fourth": {"clip": "HA255_00", "next": "SUBMIT_TOEHOLD", "label": "Atacar Toe Hold da Guarda Aberta"},
	},
	"GROUND_HALFGUARD": {
		"minor": {"clip": "HD201_00", "next": "GROUND_SIDECTRL", "label": "Liberar o Joelho -> Passar p/ Cem-Quilos"},
		"major": {"clip": "HD203_00", "next": "GROUND_MOUNT", "label": "Passar Direto para a Montada Completa"},
		"sub": {"clip": "HD250_00", "next": "SUBMIT_KIMURA_HALF", "label": "Atacar Kimura por Cima da Meia-Guarda"},
	},
	"GROUND_SIDECTRL": {
		"minor": {"clip": "HG200_00", "next": "GROUND_NORTHSOUTHNORMAL", "label": "Transicionar para Norte-Sul (North-South)"},
		"major": {"clip": "HG203_00", "next": "GROUND_MOUNT", "label": "Passar o Joelho -> Montada Completa"},
		"sub": {"clip": "HG250_00", "next": "SUBMIT_KIMURA_SIDE", "label": "Isolar Braço -> Atacar Kimura do Cem-Quilos"},
	},
	"GROUND_NORTHSOUTHNORMAL": {
		"minor": {"clip": "HQ201_00", "next": "GROUND_SIDECTRL", "label": "Retornar do Norte-Sul -> Cem-Quilos (Side Control)"},
		"major": {"clip": "HQ202_00", "next": "GROUND_MOUNT", "label": "Avançar do Norte-Sul -> Montada Completa"},
		"sub": {"clip": "HQ250_00", "next": "SUBMIT_CHOKENORTHSOUTH", "label": "Encaixar Estrangulamento Norte-Sul"},
	},
	"GROUND_MOUNT": {
		"minor": {"clip": "HJ201_00", "next": "GROUND_SIDECTRL", "label": "Aliviar Pressão -> Descer para o Cem-Quilos"},
		"major": {"clip": "HJ221_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Pegar as Costas da Montada (Back Take)"},
		"sub": {"clip": "HJ250_00", "next": "SUBMIT_KATAGATAME_MOUNT", "label": "Isolar Braço e Cabeça -> Encaixar Katagatame da Montada"},
		"sub_alt": {"clip": "HJ251_00", "next": "SUBMIT_ARMBAR_MOUNT", "label": "Atacar Armlock da Montada"},
	},
	"GROUND_BACKMOUNTNORMAL": {
		"minor": {"clip": "HM200_00", "next": "GROUND_BACKSIDECTRL", "label": "Remover Ganchos -> Controlar Turtle"},
		"major": {"clip": "HM201_00", "next": "GROUND_BACKSIDECTRL", "label": "Sair pelos Flancos -> Controlar Turtle"},
		"sub": {"clip": "HM250_00", "next": "SUBMIT_RNC", "label": "Encaixar Mata-Leão (Rear Naked Choke)"},
	},
	"GROUND_BACKSIDECTRL": {
		"minor": {"clip": "HT201_00", "next": "GROUND_SIDECTRL", "label": "Contornar Turtle -> Cem-Quilos"},
		"major": {"clip": "HT203_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Inserir Ganchos -> Dominar as Costas"},
		"escape": {"clip": "HT200_00", "next": "GROUND_SPRAWLNORMAL", "label": "Girar para Frente -> Front Headlock"},
	},
	"SUBMIT_KIMURA_HALF": {
		"escape": {"clip": "LB070_00", "next": "GROUND_SIDECTRL", "label": "Soltar Kimura -> Passar e Estabilizar no Cem-Quilos"},
	},
	"SUBMIT_KIMURA_SIDE": {
		"escape": {"clip": "LL040_00", "next": "GROUND_SIDECTRL", "label": "Soltar Kimura -> Retornar ao Cem-Quilos"},
	},
	"SUBMIT_KATAGATAME_MOUNT": {
		"escape": {"clip": "LC070_00", "next": "GROUND_MOUNT", "label": "Soltar Katagatame -> Retornar à Montada Completa"},
	},
	"SUBMIT_ARMBAR_MOUNT": {
		"escape": {"clip": "HJ251_00", "reverse": true, "next": "GROUND_MOUNT", "label": "Desfazer Armlock -> Voltar à Montada"},
	},
	"SUBMIT_RNC": {
		"escape": {"clip": "LE040_00", "next": "GROUND_BACKMOUNTNORMAL", "label": "Soltar Mata-Leão -> Manter Domínio das Costas"},
	},
	"SUBMIT_CHOKENORTHSOUTH": {
		"escape": {"clip": "LN040_00", "next": "GROUND_NORTHSOUTHNORMAL", "label": "Soltar Estrangulamento -> Manter Norte-Sul"},
	},
	"SUBMIT_GUILLOTINE_SPRAWL": {
		"escape": {"clip": "LT040_00", "next": "GROUND_SPRAWLNORMAL", "label": "Soltar Guilhotina -> Manter Front Headlock"},
	},
	# Leg locks: L?040 releases (original end Z99; prototype returns to open guard),
	# L?060 chains to the sibling lock. Each face button always names one lock.
	"SUBMIT_KNEEBAR": {
		"sub_fourth": {"clip": "LA060_00", "next": "SUBMIT_TOEHOLD", "label": "Trocar para Toe Hold"},
		"escape": {"clip": "LA040_00", "next": "GROUND_OPENGUARD", "label": "Soltar Kneebar -> Guarda Aberta"},
	},
	"SUBMIT_HEELHOOK": {
		"sub_third": {"clip": "LP060_00", "next": "SUBMIT_ACHILLES", "label": "Trocar para Achilles Lock"},
		"escape": {"clip": "LP040_00", "next": "GROUND_OPENGUARD", "label": "Soltar Heel Hook -> Guarda Aberta"},
	},
	"SUBMIT_ACHILLES": {
		"sub_alt": {"clip": "LQ060_00", "next": "SUBMIT_HEELHOOK", "label": "Trocar para Heel Hook"},
		"escape": {"clip": "LQ040_00", "next": "GROUND_OPENGUARD", "label": "Soltar Achilles -> Guarda Aberta"},
	},
	"SUBMIT_TOEHOLD": {
		"sub": {"clip": "LR060_00", "next": "SUBMIT_KNEEBAR", "label": "Trocar para Kneebar"},
		"escape": {"clip": "LR040_00", "next": "GROUND_OPENGUARD", "label": "Soltar Toe Hold -> Guarda Aberta"},
	},
	"SUBMIT_INSIDE_HEELHOOK": {
		"sub": {"clip": "KJ060_00", "next": "SUBMIT_KNEEBAR", "label": "Trocar para Kneebar"},
		# KJ030 ends with the defender standing and A seated; no such prototype
		# state exists, so NEUTRAL's idle blend stands A up (adaptation).
		"escape": {"clip": "KJ030_00", "next": "NEUTRAL", "label": "Soltar Inside Heel Hook -> Voltar em Pé"},
	},
	# Guard submissions: HB26x end poses equal L?000 starts with the bottom
	# attacker on track A. LF040/LK040/LH040 are the original releases to open
	# guard (inverts role); the omoplata has none, so it replays HB262 backwards.
	"SUBMIT_TRIANGLE_GUARD": {
		"sub_fourth": {"clip": "LF060_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Trocar para Armlock"},
		"escape": {"clip": "LF040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Soltar Triângulo -> Guarda Aberta por Baixo"},
	},
	"SUBMIT_KIMURA_GUARD": {
		"escape": {"clip": "LK040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Soltar Kimura -> Guarda Aberta por Baixo"},
	},
	"SUBMIT_OMOPLATA": {
		"sub_fourth": {"clip": "LS060_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Trocar para Armlock"},
		"escape": {"clip": "HB262_00", "reverse": true, "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Soltar Omoplata -> Voltar à Guarda Fechada"},
	},
	# LH040 inverts roles in the original: the attacker ends underneath in open guard.
	"SUBMIT_ARMBAR_GUARD": {
		"sub": {"clip": "LH060_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Trocar para Triângulo"},
		"escape": {"clip": "LH040_00", "then": "B", "next": "GROUND_OPENGUARD", "label": "Soltar Armlock -> Guarda Aberta por Baixo"},
	},
}

## Routes while Blue is underneath (track B of the idle). "blue" names the track
## Blue plays during the clip and "then" the track in the destination idle (both
## default to "A"). Pelvis heights measured 24/11/2026: in HB226/227 the bottom
## fighter is track B and ends on top; in HB260/261/262 the bottom attacker is A.
const BOTTOM_TRANSITIONS: Dictionary = {
	"GROUND_OPENGUARDCLINCH": {
		"minor": {"clip": "HB226_00", "blue": "B", "side": 1, "next": "GROUND_SIDECTRL", "label": "Raspagem -> Cair por Cima no Cem-Quilos"},
		# HB227 is HB226 mirrored: Blue lands on the left; side control stays mirrored.
		"major": {"clip": "HB227_00", "blue": "B", "side": -1, "next": "GROUND_SIDECTRL", "label": "Raspagem pelo Outro Lado -> Cem-Quilos"},
		"sub": {"clip": "HB261_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Encaixar Triângulo da Guarda"},
		"sub_alt": {"clip": "HB260_00", "next": "SUBMIT_KIMURA_GUARD", "label": "Atacar Kimura da Guarda"},
		"sub_third": {"clip": "HB262_00", "next": "SUBMIT_OMOPLATA", "label": "Atacar Omoplata"},
	},
	# HA26x: the bottom fighter initiates on track A (pelvis 0.11 m at start) and
	# each end pose equals the matching L?000 start. HA264 closes the guard.
	"GROUND_OPENGUARD": {
		"minor": {"clip": "HA264_00", "then": "B", "next": "GROUND_OPENGUARDCLINCH", "label": "Fechar a Guarda"},
		"sub": {"clip": "HA263_00", "next": "SUBMIT_TRIANGLE_GUARD", "label": "Encaixar Triângulo"},
		"sub_alt": {"clip": "HA260_00", "next": "SUBMIT_KIMURA_GUARD", "label": "Atacar Kimura"},
		"sub_third": {"clip": "HA261_00", "next": "SUBMIT_OMOPLATA", "label": "Atacar Omoplata"},
		"sub_fourth": {"clip": "HA262_00", "next": "SUBMIT_ARMBAR_GUARD", "label": "Atacar Armlock"},
	},
}
