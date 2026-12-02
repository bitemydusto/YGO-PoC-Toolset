#include "PatchLoader.h"

namespace PatchLoader
{
	const uint32_t EFFECT_SCRIPTS_OFFSET = 0x005ed0a8; // Change this if it's different in your version of the game
	const uint32_t FUSION_RECIPES_OFFSET = 0x005ecf10; // Change this if it's different in your version of the game
	const std::string patchFolder = ".\\patches";

	std::vector<EffectScript> EffectScripts;
	std::vector<Fusion2> FusionRecipes2;
	std::vector<Fusion3> FusionRecipes3;

	std::vector<SpellSpeed> SpellSpeeds;
	std::vector<uint16_t> ActivatableCards;
	std::vector<uint16_t> FlipMonsters;
	std::vector<uint16_t> InherentSpecialSummons;

	void LoadPatches()
	{
		Log("Loading patches...", true);
		LoadInMemoryLists();

		WriteInMemoryLists();
	}
	void LoadInMemoryLists()
	{
		// Load EffectScripts from memory
		uint32_t effectScriptAddress = EFFECT_SCRIPTS_OFFSET;
		for (size_t i = 0; i < 443; i++)
		{
			EffectScript script;
			script.CardID = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;
			script.Effect = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;
			script.AppliesTo = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;
			script.Condition = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;
			script.Cost = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;
			script.Target = Utils::ReadUint32((void*)effectScriptAddress);
			effectScriptAddress += 4;

			EffectScripts.push_back(script);
		}
		// Load FusionRecipes2 from memory
		uint32_t fusionRecipe2Address = FUSION_RECIPES_OFFSET;
		for (size_t i = 0; i < 52; i++)
		{
			Fusion2 recipe;
			recipe.Result = Utils::ReadUint16((void*)fusionRecipe2Address);
			fusionRecipe2Address += 2;
			for (int j = 0; j < 2; j++)
			{
				recipe.Materials[j] = Utils::ReadUint16((void*)fusionRecipe2Address);
				fusionRecipe2Address += 2;
			}

			FusionRecipes2.push_back(recipe);
		}
		// Load FusionRecipes3 from memory
		uint32_t fusionRecipe3Address = fusionRecipe2Address; // Assuming FusionRecipes3 follows FusionRecipes2 in memory
		for (size_t i = 0; i < 3; i++)
		{
			Fusion3 recipe;
			recipe.Result = Utils::ReadUint16((void*)fusionRecipe3Address);
			fusionRecipe3Address += 2;
			for (int j = 0; j < 3; j++)
			{
				recipe.Materials[j] = Utils::ReadUint16((void*)fusionRecipe3Address);
				fusionRecipe3Address += 2;
			}

			FusionRecipes3.push_back(recipe);
		}
	}
	void Log(const std::string& message, bool clearLog)
	{
		fs::create_directories(patchFolder);

		std::ios::openmode mode = clearLog ? std::ios::trunc : std::ios::app;
		std::ofstream logFile(fs::path(patchFolder) / "log.txt", mode);
		if (logFile.is_open())
		{
			logFile << message << '\n';
		}
	}
	void WriteInMemoryLists()
	{
		// Sort effects by their ID in ascending order
		std::sort(std::begin(EffectScripts), std::end(EffectScripts),
			[](const EffectScript& a, const EffectScript& b)
			{
				return a.CardID < b.CardID;
			});

		// Write EffectScripts to memory
		uint32_t effectScriptAddress = EFFECT_SCRIPTS_OFFSET;
		for (const auto& script : EffectScripts)
		{
			Utils::WriteUint32((void*)effectScriptAddress, script.CardID);
			effectScriptAddress += 4;
			Utils::WriteUint32((void*)effectScriptAddress, script.Effect);
			effectScriptAddress += 4;
			Utils::WriteUint32((void*)effectScriptAddress, script.AppliesTo);
			effectScriptAddress += 4;
			Utils::WriteUint32((void*)effectScriptAddress, script.Condition);
			effectScriptAddress += 4;
			Utils::WriteUint32((void*)effectScriptAddress, script.Cost);
			effectScriptAddress += 4;
			Utils::WriteUint32((void*)effectScriptAddress, script.Target);
			effectScriptAddress += 4;
		}
		// Write FusionRecipes2 to memory
		uint32_t fusionRecipe2Address = FUSION_RECIPES_OFFSET;
		for (const auto& recipe : FusionRecipes2)
		{
			Utils::WriteUint16((void*)fusionRecipe2Address, recipe.Result);
			fusionRecipe2Address += 2;
			for (int i = 0; i < 2; i++)
			{
				Utils::WriteUint16((void*)fusionRecipe2Address, recipe.Materials[i]);
				fusionRecipe2Address += 2;
			}
		}
		// Write FusionRecipes3 to memory
		uint32_t fusionRecipe3Address = fusionRecipe2Address; // Assuming FusionRecipes3 follows FusionRecipes2 in memory
		for (const auto& recipe : FusionRecipes3)
		{
			Utils::WriteUint16((void*)fusionRecipe3Address, recipe.Result);
			fusionRecipe3Address += 2;
			for (int i = 0; i < 3; i++)
			{
				Utils::WriteUint16((void*)fusionRecipe3Address, recipe.Materials[i]);
				fusionRecipe3Address += 2;
			}
		}
	}

}