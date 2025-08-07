/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/23/2025
 *
 * word.h contains the Word class that represents words in the sandbox
 */

#ifndef WORD_H
#define WORD_H

#include <QString>
#include <QStringList>
/**
 * @class Word
 * @brief Represents a Word and associated information.
 *
 * Will hold the name of the roots that make this word, the word itself, and the definition
 */
class Word
{
public:
    /**
     * @brief Word defualt constructor, sets everything to empty.
     */
    Word();

    /**
     * @brief Word constructor
     * @param word - name of word
     * @param definition - def of word
     * @param roots that make up word
     */
    Word(QString word, QString definition, QStringList roots);

    QString getName() const;
    QString getDefinition() const;
    QStringList getRoots() const;
private:
    QString word;
    QString definition;
    QStringList roots;
};

#endif // WORD_H
