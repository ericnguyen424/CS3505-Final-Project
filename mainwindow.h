/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the Unviersity of Utah.
 * Last updated -> 04/25/2025
 *
 * MainWindow.h contains the main educational app view logic header file.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "model.h"
#include <QMainWindow>
#include <Box2D/Box2D.h>
#include "Box2D/draggableBox.h"
#include <QGraphicsScene>
#include "Box2D/draggableWord.h"
#include <QTimer>
#include <QMessageBox>
#include <QButtonGroup>
#include <QDebug>
#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QGraphicsProxyWidget>
#include <QPropertyAnimation>
#include <QApplication>
#include <QLabel>
#include <QMovie>

QT_BEGIN_NAMESPACE

/**
 * @brief This event filter disables mouse interaction for a widget (e.g., prevents dragging).
 */
class NoDragFilter : public QObject {
    Q_OBJECT
public:
    explicit NoDragFilter(QObject *parent = nullptr) : QObject(parent) {}

protected:
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::MouseButtonPress ||
            event->type() == QEvent::MouseMove ||
            event->type() == QEvent::MouseButtonRelease) {
            return true;
        }
        return QObject::eventFilter(obj, event);
    }
};


namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief The MainWindow class handles the main UI and interaction logic for the educational app.
 * It manages the different screens, Box2D physics integration, and interaction with the Model.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief MainWindow constructor. Initializes UI components, Box2D, and connections.
     * @param parent The parent widget
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief MainWindow destructor. Cleans up memory resources.
     */
    ~MainWindow();

private:


    /**
     * @brief track the bodies in box2d that we are creating
     */
    std::vector<b2Body*> trackedBodies;

    /**
     * @brief Enum to track what a DraggableBox is currently displaying
     */
    enum boxState
    {
        Definition, // Box is displaying a definition
        Name        // Box is displaying a word/root
    };

    Ui::MainWindow *ui;
    Model* model;
    QTimer* timer;
    int test = 0;

    // Box2D items
    b2Vec2 gravity; // Gravity vector for the Box2D world
    b2World* world; // Box2D world that handles the physics

    // Maps to track the draggable boxes and their state
    QMap<DraggableBox*, QGraphicsProxyWidget*> boxList;
    QMap<DraggableBox*, boxState> boxStatus;

    QGraphicsScene* scene;  // The scene for displaying interactive elements

    // Tracks the last clicked sandbox item to know which item to show the definition for
    DraggableBox* lastClicked;

    /**
     * @brief setupBox2D contains all the code that needs to run in order for Box2D to work
     */
    void setupBox2D();

    /**
     * @brief setupConnects contains all of the connections needed for the program
     */
    void setupConnects();

    /**
     * @brief setupStyleSheets setups all the stylesheets in the program
     */
    void setupStyleSheets();

    /**
     * @brief textChangeAnimation changes the widget to match the size of the definition then switches the word with an animation
     * @param target - QWidget to be changed
     * @param text - new text
     */
    void textChangeAnimation(DraggableBox* target, QString text);

    /**
     * @brief Adds draggable boxes to the play screen for challenges
     * Creates a fixed root box and draggable word part boxes
     */
    void addBoxesToPlayScreen();

    /**
     * @brief clearBoxList clears all the boxes in the list
     */
    void clearBoxList();

    /**
     * @brief isColliding checks if a box is colliding with any other box
     * @param box - the box being checked
     * @param other - send in as a nullptr, if the function returns true, then other will hold a pointer to the colliding box, otherwise other won't be changed
     * @return true if colliding, false if not
     */
    bool isColliding(DraggableBox* box, DraggableBox*& other);

    /**
     * @brief isComboCorrect operates in the play window and checks if the words of box1 + box2 matches the expected word
     * @param box1 - first box
     * @param box2 - second box
     * @return true if the word created by box1 + box2 matches the expected word, false otherwise
     */
    bool isComboCorrect(DraggableBox* box1, DraggableBox* box2);

    /**
     * @brief  combines box with prefix
     * @param box1 first box
     * @param box2 second box
     */
    void combineBoxesPrefix(DraggableBox* box1, DraggableBox* box2);

    /**
     * @brief combines box with suffix
     * @param first box
     * @param second box
     */
    void combineBoxesSuffix(DraggableBox* box1, DraggableBox* box2);




    /**
    * @brief setupPhysicsBoundaries sets up the physics boundaries for the Box2D world
    */
    void setupPhysicsBoundaries();

    QLabel *gifLabel;
    QMovie *gifMovie;

private slots:
    /**
     * @brief Handles the begin button click event
     */
    void beginButtonClicked();

    /**
     * @brief Updates the UI with information about the current root
     * @param index The index of the root to display
     */
    void updateRootInfo(int index);

    /**
     * @brief Returns to the intro screen when the back button is clicked
     */
    void on_backButton_clicked();

    /**
     * @brief Updates the model when a new root is selected in the combo box
     * @param index The index of the selected root
     */
    void on_rootComboBox_currentIndexChanged(int index);

    /**
     * @brief Navigates to the learn screen
     */
    void onLearnButtonClicked();

    /**
     * @brief Navigates to the practice screen
     */
    void onPracticeButtonClicked();

    /**
     * @brief Handles the event when the GetStartedButton is pushed
     * Navigates to the learn screen
     */
    void onStartButtonPushed();

    /**
     * @brief Shows the tutorial info dialog with game instructions
     */
    void showInfoDialog();

    // ===== Sandbox Functions =====
    /**
     * @brief onSandboxButtonPushed switches the screen to the sandbox
     */
    void onSandboxButtonPushed();

    /**
     * @brief addSandboxItem adds a widget to the sandbox with the text sent
     */
    void addSandboxItem(QString text);

    /**
     * @brief initializeRoot will setup the first root and its visuals
     */
    void initializeRoot();

    /**
     * @brief changeItemText will flip the last selected box and show the text given
     * @param text
     */
    void changeItemText(QString text);
    
    //void on_challengeButton_clicked(); //TODO: causes crash, fix if needed, else remove!

    /**
     * @brief Handles the play button click
     * Switches to the challenge screen
     */
    void onProfilePlayClicked();

    /**
     * @brief Processes box drop events and checks for valid combinations
     * @param droppedBox The box that was dropped
     */
    void handleBoxDrop(DraggableBox* droppedBox);

    /**
     * @brief createSandboxWord will merge the two roots into one new word box
     * @param root1
     * @param root2
     * @param newWord - New word from the model
     */
    void createSandboxWord(DraggableBox* root1, DraggableBox* root2, Word newWord);

    /**
     * @brief setupBox will add the connects and prepare the bo
     * @param newBox - new draggable box
     */
    void setupBox(DraggableBox* newBox);

    /**
     * @brief splitWord will delete the word box and create 2 new separate boxes
     * @param root1 - name of root1
     * @param root2 - name of root2
     * @param word - word box to be deleted
     */
    void splitWord(QString root1, QString root2, DraggableWord* word);

    /**
     * @brief deleteBox safely deletes the box from the world
     * @param box - box widget
     * @param proxy - wrapper
     */
    void deleteBox(DraggableBox* box, QGraphicsProxyWidget* proxy);

    /**
     * @brief Creates a visual explosion effect at the specified position
     * @param position The center position of the explosion
     */
    void createExplosionEffect(const QPointF& position);

    /*
     * @brief Handles the event when the clear button is clicked
     * Clears all items in the sandbox
     */
    void updateWordCountDisplay(int count);

    /*
     * updates date of first word
    */
    void updateFirstWordDate(QDateTime date);

    /*
     * @brief resets all profile data
    */
    void resetProgressClicked();  
signals:
    /**
     * @brief Emitted when the player chooses to start the game.
     */
    void playGame();

    /**
     * @brief Signals position updates to other components
     * @param x The x-coordinate
     * @param y The y-coordinate
     */
    void sendPosition(int x, int y);

    /**
     * @brief retrieveDefinition emitted when a sandbox item is clicked
     * @param itemText string of the box
     */
    void retrieveDefinition(QString itemText);


};
#endif // MAINWINDOW_H
