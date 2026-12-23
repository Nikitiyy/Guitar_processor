/*
  ==============================================================================

    NAMAmpCab.cpp
    Created: 24 Nov 2026 9:36:39am
    Author:  VICTUS

  ==============================================================================
*/

#include "NAMAmpCab.h"
/*
  ==============================================================================

	NAMEffect.cpp
	Created: 9 Nov 2026 3:29:07pm
	Author:  VICTUS

  ==============================================================================
*/
#include "get_dsp.h"
#include "NAMEffect.h"
#include <filesystem>

NAMEffect::NAMEffect(int id, EffectType type, const std::string name, std::string path)
	: AudioEffect(id, type, name)
{
	try
	{
		model = nam::get_dsp(std::filesystem::path(path));
		isLoaded = (model != nullptr);
	}
	catch (const std::exception& e)
	{
		isLoaded = false;

		juce::Logger::writeToLog(
			"NAM loading error: " + juce::String(e.what())
		);
	}

	//if (model == NULL)
	//{
	//	isLoaded = false;
	//} 
	//else
	//{
	//	isLoaded = true;
	//}
}

NAMEffect::~NAMEffect()
{

}

void NAMEffect::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	if (!isLoaded) return;
	model->Reset(sampleRate, samplesPerBlock);
	inputBuffers.resize(model->NumInputChannels());
	for (auto& channel : inputBuffers)
	{
		channel.resize(samplesPerBlock);
	}
	outputBuffers.resize(model->NumOutputChannels());
	for (auto& channel : outputBuffers)
	{
		channel.resize(samplesPerBlock);
	}

	inputPointers.resize(inputBuffers.size());
	for (size_t i = 0; i < inputBuffers.size(); ++i)
	{
		inputPointers[i] = inputBuffers[i].data();
	}

	outputPointers.resize(outputBuffers.size());
	for (size_t i = 0; i < outputBuffers.size(); ++i)
	{
		outputPointers[i] = outputBuffers[i].data();
	}
}

void NAMEffect::reset()
{

}

void NAMEffect::process(juce::AudioBuffer<float>& buffer)
{
	if (inputBuffers.empty() || outputBuffers.empty())
		return;

	if (buffer.getNumSamples() > static_cast<int>(inputBuffers[0].size()) ||
		buffer.getNumSamples() > static_cast<int>(outputBuffers[0].size()))
		return;

	if (!isLoaded) return;

	prepareInputChannels(buffer);
	model->process(inputPointers.data(), outputPointers.data(), buffer.getNumSamples());
	writeOutputChannels(buffer);

}

void NAMEffect::prepareInputChannels(juce::AudioBuffer<float>& buffer)
{
	//Clear the input buffers before processing
	for (auto& channel : inputBuffers)
		std::fill(channel.begin(), channel.end(), 0.0);

	int inputNAMsize = inputBuffers.size(),//count NAM input channels
		bufferSize = buffer.getNumChannels();//count JUCE input channels
	for (int i = 0; i < inputNAMsize; ++i)
	{
		int channelsCount = (bufferSize - 1 - i) / inputNAMsize + 1;
		for (int j = 0; j < bufferSize; ++j)
		{
			if (j % inputNAMsize == i)
			{
				for (int k = 0; k < buffer.getNumSamples(); ++k)
				{
					inputBuffers[i][k] += buffer.getReadPointer(j)[k] / channelsCount;
				}

			}
		}
	}
	//for (int k = 0; k < buffer.getNumSamples(); ++k)
	//{
	//	inputBuffers[0][k] = buffer.getReadPointer(0)[k];
	//}
}

void NAMEffect::writeOutputChannels(juce::AudioBuffer<float>& buffer)
{
	int outputNAMsize = outputBuffers.size();
	int bufferChannels = buffer.getNumChannels();

	buffer.clear();

	for (int i = 0; i < bufferChannels; ++i)
	{
		float* outputChannel = buffer.getWritePointer(i);

		int channelsCount = (outputNAMsize + bufferChannels - 1 - i) / bufferChannels;

		if (channelsCount == 0)
		{
			int namChannel = i % outputNAMsize;

			for (int k = 0; k < buffer.getNumSamples(); ++k)
				outputChannel[k] = static_cast<float>(outputBuffers[namChannel][k]);;
		}
		else
		{
			for (int j = i; j < outputNAMsize; j += bufferChannels)
			{
				for (int k = 0; k < buffer.getNumSamples(); ++k)
					outputChannel[k] += static_cast<float>(outputBuffers[j][k] / channelsCount);
			}
		}
	}
}

