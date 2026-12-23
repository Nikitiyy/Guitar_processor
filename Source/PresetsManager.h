
#pragma once

#include <JuceHeader.h>

class PresetsManager
{
public:
    PresetsManager(const juce::File& userDataDirectory);
    ~PresetsManager() = default;

    // Инициализация менеджера
    juce::ValueTree initialize();

    // Работа с пресетами
    bool savePreset(const juce::ValueTree& presetData);
    juce::ValueTree loadPreset(const juce::String& presetID);
    juce::ValueTree loadLastPreset();
    bool deletePreset(const juce::String& presetID);

    // Получение библиотеки пресетов
    juce::ValueTree getPresetsLibrary() const;

    // Обновление последнего открытого пресета
    bool setLastPresetID(const juce::String& presetID);

    // Сохранение библиотеки
    bool savePresetsLibrary();

private:
    // Работа с библиотекой
    bool loadPresetsLibrary();
    bool backupPresetsLibrary();

    // Работа с состоянием приложения
    bool loadApplicationState();
    bool saveApplicationState();
    bool createDefaultApplicationState();
    juce::String getLastPresetID() const;

    // Создание пустого пресета
    juce::ValueTree createEmptyPreset();

    // Проверка данных пресета
    bool isValidPreset(const juce::ValueTree& presetData) const;

    // Пути и имена
    juce::String userPresetsDirectoryName = "Presets/User";
    juce::String presetsLibraryFileName = "Presets/Library.xml";
    juce::String presetsLibraryTreeName = "PresetsLibrary";
    juce::String applicationStateFileName = "Settings/ApplicationState.xml";
    juce::String applicationStateName = "ApplicationState";

    // ApplicationState
    juce::File applicationStateFile;
    juce::ValueTree applicationState;

    // PresetsLibrary
    juce::File userPresetsDirectory;
    juce::File libraryFile;
    juce::ValueTree presetsLibrary;
};
