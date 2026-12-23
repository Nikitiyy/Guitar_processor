/*
  ==============================================================================

    NAMModelManager.cpp
    Created: 21 Dec 2026 6:06:44pm
    Author:  VICTUS

  ==============================================================================
*/

#include "NAMModelManager.h"

NAMModelManager::NAMModelManager(const juce::File& directory)
	: modelsDirectory(directory)
{
	
}

void NAMModelManager::scanModels()
{
	models.clear();
	if (modelsDirectory.exists() && modelsDirectory.isDirectory())
	{
		juce::Array<juce::File> modelFiles = modelsDirectory.findChildFiles(juce::File::findFiles, false, "*.nam");
		for (const auto& file : modelFiles)
		{
			NAMModelInfo modelInfo;
			juce::SHA256 hash(file);
			modelInfo.id = hash.toHexString();
			modelInfo.name = file.getFileNameWithoutExtension();
			modelInfo.filePath = file;
			models.push_back(modelInfo);
		}
	}
}

const std::vector<NAMModelInfo>& NAMModelManager::getModels() const
{
	return models;
}

const NAMModelInfo* NAMModelManager::getModelById(const juce::String& id) const
{
	for (const auto& model : models)
	{
		if (model.id == id)
			return &model;
	}
	return nullptr;
}