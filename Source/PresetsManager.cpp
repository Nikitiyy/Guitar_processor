
#include "PresetsManager.h"

//==============================================================================
// Конструктор

PresetsManager::PresetsManager(const juce::File& userDataDirectory)
    : applicationStateFile(userDataDirectory.getChildFile(applicationStateFileName)),
    applicationState(applicationStateName),
    userPresetsDirectory(userDataDirectory.getChildFile(userPresetsDirectoryName)),
    libraryFile(userDataDirectory.getChildFile(presetsLibraryFileName)),
    presetsLibrary(presetsLibraryTreeName)
{
}

// Инициализация

juce::ValueTree PresetsManager::initialize()
{
    // Создаём необходимые директории
    if (userPresetsDirectory.createDirectory().failed())
        return {};

    if (applicationStateFile.getParentDirectory().createDirectory().failed())
        return {};

    if (libraryFile.getParentDirectory().createDirectory().failed())
        return {};

    // Загружаем или создаём библиотеку
    if (!libraryFile.existsAsFile())
    {
        presetsLibrary = juce::ValueTree(presetsLibraryTreeName);

        if (!savePresetsLibrary())
            return {};
    }
    else if (!loadPresetsLibrary())
    {
        if (!backupPresetsLibrary())
            return {};

        presetsLibrary = juce::ValueTree(presetsLibraryTreeName);

        if (!savePresetsLibrary())
            return {};
    }

    // Загружаем или создаём состояние приложения
    if (!applicationStateFile.existsAsFile() || !loadApplicationState())
    {
        if (!createDefaultApplicationState())
            return {};
    }

    // Пытаемся загрузить последний пресет
    juce::ValueTree preset = loadLastPreset();

    // Если загрузить не удалось — создаём пустой
    if (!preset.isValid())
        preset = createEmptyPreset();

    return preset;
}

// Проверка структуры пресета

bool PresetsManager::isValidPreset(const juce::ValueTree& presetData) const
{
    if (!presetData.isValid() || !presetData.hasType("Preset"))
        return false;

    if (presetData.getProperty("id").toString().isEmpty())
        return false;

    if (presetData.getProperty("name").toString().isEmpty())
        return false;

    if (!presetData.getChildWithName("EffectChain").isValid())
        return false;

    if (!presetData.getChildWithName("Parameters").isValid())
        return false;

    return true;
}

// Создание пустого пресета

juce::ValueTree PresetsManager::createEmptyPreset()
{
    juce::Uuid presetId;

    juce::ValueTree preset("Preset");

    preset.setProperty("id", presetId.toString(), nullptr);
    preset.setProperty("name", "New Preset", nullptr);

    preset.addChild(juce::ValueTree("EffectChain"), -1, nullptr);
    preset.addChild(juce::ValueTree("Parameters"), -1, nullptr);

    return preset;
}

// Получение ID последнего пресета

juce::String PresetsManager::getLastPresetID() const
{
    juce::ValueTree lastPreset =
        applicationState.getChildWithName("LastPreset");

    if (!lastPreset.isValid())
        return {};

    return lastPreset.getProperty("id").toString();
}

// Создание состояния приложения по умолчанию

bool PresetsManager::createDefaultApplicationState()
{
    applicationState = juce::ValueTree(applicationStateName);

    juce::ValueTree lastPreset("LastPreset");

    lastPreset.setProperty("id", "", nullptr);

    applicationState.addChild(lastPreset, -1, nullptr);

    return saveApplicationState();
}

// Сохранение состояния приложения

bool PresetsManager::saveApplicationState()
{
    auto xml = applicationState.createXml();

    return xml != nullptr && xml->writeTo(applicationStateFile);
}

// Загрузка состояния приложения

bool PresetsManager::loadApplicationState()
{
    auto xml = juce::XmlDocument::parse(applicationStateFile);

    if (xml == nullptr || !xml->hasTagName(applicationStateName))
        return false;

    juce::ValueTree loadedState =
        juce::ValueTree::fromXml(*xml);

    if (!loadedState.isValid())
        return false;

    if (!loadedState.getChildWithName("LastPreset").isValid())
        return false;

    applicationState = loadedState;

    return true;
}

// Изменение последнего открытого пресета

bool PresetsManager::setLastPresetID(const juce::String& presetID)
{
    juce::ValueTree lastPreset =
        applicationState.getChildWithName("LastPreset");

    if (!lastPreset.isValid())
    {
        lastPreset = juce::ValueTree("LastPreset");
        applicationState.addChild(lastPreset, -1, nullptr);
    }

    lastPreset.setProperty("id", presetID, nullptr);

    return saveApplicationState();
}

// Загрузка последнего пресета

juce::ValueTree PresetsManager::loadLastPreset()
{
    juce::String presetID = getLastPresetID();

    if (presetID.isEmpty())
        return {};

    return loadPreset(presetID);
}

// Загрузка пресета по ID

juce::ValueTree PresetsManager::loadPreset(const juce::String& presetID)
{
    if (presetID.isEmpty())
        return {};

    // Ищем запись в библиотеке
    juce::ValueTree presetEntry =
        presetsLibrary.getChildWithProperty("id", presetID);

    if (!presetEntry.isValid())
        return {};

    juce::String fileName =
        presetEntry.getProperty("file").toString();

    if (fileName.isEmpty()
        || fileName.containsChar('/')
        || fileName.containsChar('\\'))
        return {};

    // Получаем файл пресета
    juce::File presetFile =
        userPresetsDirectory.getChildFile(fileName);

    if (!presetFile.existsAsFile())
        return {};

    // Читаем XML
    auto xml = juce::XmlDocument::parse(presetFile);

    if (xml == nullptr || !xml->hasTagName("Preset"))
        return {};

    juce::ValueTree preset =
        juce::ValueTree::fromXml(*xml);

    if (!isValidPreset(preset))
        return {};

    // Проверяем соответствие ID
    if (preset.getProperty("id").toString() != presetID)
        return {};

    return preset;
}

// Сохранение пресета

bool PresetsManager::savePreset(const juce::ValueTree& presetData)
{
    if (!isValidPreset(presetData))
        return false;

    juce::String presetID =
        presetData.getProperty("id").toString();

    juce::String presetName =
        presetData.getProperty("name").toString();

    juce::String fileName = presetID + ".xml";

    juce::File presetFile =
        userPresetsDirectory.getChildFile(fileName);

    // Сохраняем XML пресета
    auto xml = presetData.createXml();

    if (xml == nullptr || !xml->writeTo(presetFile))
        return false;

    // Ищем существующую запись
    juce::ValueTree entry =
        presetsLibrary.getChildWithProperty("id", presetID);

    bool isNewPreset = !entry.isValid();

    if (isNewPreset)
    {
        entry = juce::ValueTree("Preset");

        entry.setProperty("id", presetID, nullptr);

        presetsLibrary.addChild(entry, -1, nullptr);
    }

    entry.setProperty("name", presetName, nullptr);
    entry.setProperty("file", fileName, nullptr);

    // Сохраняем библиотеку
    if (!savePresetsLibrary())
    {
        if (isNewPreset)
        {
            presetsLibrary.removeChild(entry, nullptr);
            presetFile.deleteFile();
        }

        return false;
    }

    // Обновляем последний открытый пресет
    return setLastPresetID(presetID);
}

// Удаление пресета

bool PresetsManager::deletePreset(const juce::String& presetID)
{
    if (presetID.isEmpty())
        return false;

    juce::ValueTree entry =
        presetsLibrary.getChildWithProperty("id", presetID);

    if (!entry.isValid())
        return false;

    juce::String fileName =
        entry.getProperty("file").toString();

    if (fileName.isEmpty()
        || fileName.containsChar('/')
        || fileName.containsChar('\\'))
        return false;

    juce::File presetFile =
        userPresetsDirectory.getChildFile(fileName);

    // Удаляем запись из библиотеки
    int entryIndex = presetsLibrary.indexOf(entry);

    presetsLibrary.removeChild(entry, nullptr);

    if (!savePresetsLibrary())
    {
        // Возвращаем запись, если сохранить библиотеку не удалось
        presetsLibrary.addChild(entry, entryIndex, nullptr);
        return false;
    }

    // Удаляем файл пресета
    if (presetFile.existsAsFile() && !presetFile.deleteFile())
        return false;

    // Если удалили последний открытый пресет — сбрасываем ID
    if (getLastPresetID() == presetID)
        return setLastPresetID({});

    return true;
}

// Получение библиотеки пресетов

juce::ValueTree PresetsManager::getPresetsLibrary() const
{
    return presetsLibrary.createCopy();
}

// Сохранение библиотеки

bool PresetsManager::savePresetsLibrary()
{
    auto xml = presetsLibrary.createXml();

    return xml != nullptr && xml->writeTo(libraryFile);
}

// Загрузка библиотеки

bool PresetsManager::loadPresetsLibrary()
{
    auto xml = juce::XmlDocument::parse(libraryFile);

    if (xml == nullptr || !xml->hasTagName(presetsLibraryTreeName))
        return false;

    juce::ValueTree loadedLibrary =
        juce::ValueTree::fromXml(*xml);

    if (!loadedLibrary.isValid())
        return false;

    presetsLibrary = loadedLibrary;

    return true;
}

// Резервное копирование библиотеки

bool PresetsManager::backupPresetsLibrary()
{
    juce::File backupFile =
        libraryFile.getSiblingFile(
            libraryFile.getFileNameWithoutExtension() + "_backup.xml");

    if (backupFile.existsAsFile() && !backupFile.deleteFile())
        return false;

    return libraryFile.copyFileTo(backupFile);
}
