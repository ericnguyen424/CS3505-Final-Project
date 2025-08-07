#include "model.h"
#include "rootManager.h"
#include "root.h"
#include "word.h"

Model::Model(QObject* parent)
    : QObject(parent), totalWordsBuilt(0), hasBuiltFirstWord(false)
{
    // Load saved word count from settings
    QSettings settings("FiredMcDManagers", "EduApp");
    totalWordsBuilt = settings.value("totalWordsBuilt", 0).toInt();
    builtWords = settings.value("builtWords", QStringList()).toStringList();
    hasBuiltFirstWord = settings.value("hasBuiltFirstWord", false).toBool();

    // Load first word date if it exists
    if (hasBuiltFirstWord) 
    {
        firstWordDate = settings.value("firstWordDate").toDateTime();
    }

    // Emit signal to update UI with loaded value
    emit totalWordsBuiltChanged(totalWordsBuilt);
}

QStringList Model::getBuiltWords() const
{
    return builtWords;
}

QString Model::getCurrentRoot() const
{
    return rootManager.getCurrentRootWord();
}

const Root& Model::getWholeCurrentRoot() const
{
    return rootManager.getCurrentRoot();
}

QString Model::getCurrentDefinition() const
{
    return rootManager.getCurrentDefinition();
}

QString Model::getCurrentDescription() const
{
    return rootManager.getCurrentDescription();
}

QVector<QString> Model::getCurrentWords() const
{
    return rootManager.getCurrentRelatedWords();
}

QString Model::getCurrentChallengeWord() const
{
    return rootManager.getCurrentChallengeWord();
}

QVector<QString> Model::getListOfRoots() const
{
    return rootManager.getRootWordsForLevel();
}

void Model::updateCurrentIndex(int index)
{
    if (index != rootManager.getCurrentIndex())
    {
        rootManager.setCurrentIndex(index);
        emit rootChanged(index);
    }
}

int Model::getCurrentIndex()
{
    return rootManager.getCurrentIndex();
}

QString Model::getChallengeDef() const
{
    return rootManager.getCurrentChallengeDefinition();
}

QVector<QString> Model::getRootChallengeWordParts() const
{
    return rootManager.getChallengeWordParts();
}

void Model::checkCollisionWithWord(const QString& word)
{
    QVector<QString> words = getCurrentWords();
    if (words.contains(word, Qt::CaseInsensitive))
    {
        if (!builtWords.contains(word, Qt::CaseInsensitive))
            builtWords.append(word);
        emit correctMatch();
        advance();
    } else {
        emit incorrectMatch();
    }
}

void Model::advance()
{
    int currentIndex = rootManager.getCurrentIndex();
    int total = rootManager.getCurrentLevelSize();

    if (currentIndex + 1 < total)
    {
        rootManager.setCurrentIndex(currentIndex + 1);
    }
    else
    {
        // Move to next level or finish
        RootManager::Difficulty level = rootManager.getCurrentLevel();
        switch (level)
        {
        case RootManager::Easy:
            rootManager.setLevel(RootManager::Medium);
            // emit levelAdvanced(RootManager::Medium);
            break;
        case RootManager::Medium:
            rootManager.setLevel(RootManager::Hard);
            // emit levelAdvanced(RootManager::Hard);
            break;
        case RootManager::Hard:
            // emit learningComplete();
            break;
        }
    }
}


// function to record when you build a word and add to the list of built words
void Model::recordBuiltWord(const QString& word)
{
    if (!builtWords.contains(word, Qt::CaseInsensitive))
    {
        // If this is the first word ever built
        if (!hasBuiltFirstWord) 
        {
            firstWordDate = QDateTime::currentDateTime();
            hasBuiltFirstWord = true;
            
            // Save the date
            QSettings settings("FiredMcDManagers", "EduApp");
            settings.setValue("firstWordDate", firstWordDate);

            emit firstWordBuilt(firstWordDate); // Emit the signal for the first word built
        }

        builtWords.append(word);

        // increment totalWordsBuilt
        totalWordsBuilt++;

        // Save to persistent storage
        QSettings settings("FiredMcDManagers", "EduApp");
        settings.setValue("totalWordsBuilt", totalWordsBuilt);
        settings.setValue("builtWords", builtWords);
        
        // tell view total Words has changed
        emit totalWordsBuiltChanged(totalWordsBuilt);
    }

    
}

QDateTime Model::getFirstWordDate()
{
    return firstWordDate;
}

bool Model::hasFirstWord()
{
    return hasBuiltFirstWord;
}


// ====== Sandbox functions ======
void Model::spawnWord()
{
    emit wordGenerated(sandbox.getRandomRoot());
}

void Model::retrieveInfo(QString itemText)
{
    QString definition;
    if (sandbox.getDefinition(itemText, definition))
    {
        emit definitionRetrieved(definition);
    }
}

bool Model::isSandboxWord(const QString& root1, const QString& root2, Word& word)
{
    Word newWord;
    if (sandbox.createsWord(root1, root2, newWord))
    {
        word = newWord;
        return true;
    }
    return false;
}

    int Model::getTotalWordsBuilt()
{
    return totalWordsBuilt;
}

void Model::resetProgress()
{
    // Clear the temp data
    builtWords.clear();
    totalWordsBuilt = 0;
    hasBuiltFirstWord = false;
    firstWordDate = QDateTime(); // Empty date

    // Clear the persistent data in QSettings
    QSettings settings("FiredMcDManagers", "EduApp");
    settings.remove("totalWordsBuilt");
    settings.remove("builtWords");
    settings.remove("firstWordDate");
    settings.remove("hasBuiltFirstWord");
    
    //settings.clear(); ???
    
    // Notify UI components
    emit totalWordsBuiltChanged(0);
    emit rootChanged(rootManager.getCurrentIndex()); // Refresh current root display
}

void Model::resetProgressClicked()
{
    // Simply call the existing resetProgress method
    resetProgress();
}
