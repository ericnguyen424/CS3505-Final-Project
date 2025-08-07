/**
 * This code was written by and belongs to the Fired McDonald's Managers for the purposes of CS3505 at the University of Utah.
 * Last updated -> 04/21/2025
 *
 * MainWindow.cpp contains the main educational app view logic implementation.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "word.h"

// Global flag to track if any box is currently being dragged
bool isDragging = false;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    model(new Model(this)),
    timer(new QTimer(this))
{
    // Initialize the UI
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setWindowTitle("MainWindow");
    setupBox2D();
    setupConnects();

    // update wordCount display from settings file
    updateWordCountDisplay(model->getTotalWordsBuilt());

    // check date of first word built
    if (model->hasFirstWord()) {
        QString dateString = model->getFirstWordDate().toString("MMM d, yyyy");
        ui->LearningSinceLabel->setText("Learning Since: " + dateString);
    } else {
        ui->LearningSinceLabel->setText("No progress yet!");
    }
    
    setupStyleSheets();
    initializeRoot();

    setWindowTitle("Radices - Latin Root Learning");

    gifMovie = new QMovie(":/resources/cheerRadish.gif");
    ui->gifLabel->setMovie(gifMovie);
    ui->gifLabelProfile->setMovie(gifMovie);

    ui->gifLabel->resize(50, 50);
    ui->gifLabel->setScaledContents(true);
    ui->gifLabelProfile->resize(50, 50);
    ui->gifLabelProfile->setScaledContents(true);
    gifMovie->start();

    // Start the physics simulation timer at 60fps
    timer->start(16);
}

void MainWindow::setupConnects()
{
    bool success = connect(model, SIGNAL(rootChanged(int)), this, SLOT(updateRootInfo(int)));

    // connect(ui->playLearnButton, &QPushButton::clicked, this, [this]()
    //         {
    //     ui->stackedWidget->setCurrentIndex(1);
    // });

    // Group all back buttons and connect them to the same slot
    QButtonGroup* backButtons = new QButtonGroup();
    backButtons->addButton(ui->playHomeButton);
    backButtons->addButton(ui->learnHomeButton);
    backButtons->addButton(ui->sandboxHomeButton);

    connect(ui->getStartedButton, &QPushButton::clicked, this, &MainWindow::onStartButtonPushed);
    connect(ui->infoButton, &QToolButton::clicked, this, &MainWindow::showInfoDialog);
    connect(backButtons, &QButtonGroup::buttonClicked, this, &MainWindow::on_backButton_clicked);
    connect(ui->sandboxHomeButton, &QPushButton::clicked, this, &MainWindow::onLearnButtonClicked);
    connect(ui->profileLearnButton, &QPushButton::clicked, this, &MainWindow::onLearnButtonClicked);
    connect(ui->learnPlayButton, &QPushButton::clicked, this, &MainWindow::onProfilePlayClicked);


    connect(ui->profileSandboxButton, &QPushButton::clicked, this, &MainWindow::onSandboxButtonPushed);
    connect(ui->profilePlayButton, &QPushButton::clicked, this, &MainWindow::onProfilePlayClicked);


    // Sandbox connections
    // connect(ui->sandboxButton, &QPushButton::clicked, this, &MainWindow::onSandboxButtonPushed);
    connect(ui->spawnButton, &QPushButton::clicked, model, &Model::spawnWord);
    connect(model, &Model::wordGenerated, this, &MainWindow::addSandboxItem);

    connect(this, &MainWindow::retrieveDefinition, model, &Model::retrieveInfo);
    connect(model, &Model::definitionRetrieved, this, &MainWindow::changeItemText);
    connect(ui->clearButton, &QPushButton::clicked, this, &MainWindow::clearBoxList);

    // word count in profile
    connect(model, &Model::totalWordsBuiltChanged, this, &MainWindow::updateWordCountDisplay);
    // first word date
    connect(model, &Model::firstWordBuilt, this, &MainWindow::updateFirstWordDate);
    // reset profile button
    connect(ui->resetProgressButton, &QPushButton::clicked, this, &MainWindow::resetProgressClicked);
}

MainWindow::~MainWindow()
{
    clearBoxList();
    delete ui;
    delete world;
    delete timer;
    delete scene;
    delete gifMovie;
}

void MainWindow::initializeRoot()
{
    updateRootInfo(0);
    ui->rootLabel->setText("Current root: " + model->getCurrentRoot());
    ui->definitionLabel->setText(model->getCurrentDescription());
}

void MainWindow::updateRootInfo(int index)
{
    qDebug() << "Updating UI with index:" << index;
    qDebug() << "Current root:" << model->getCurrentRoot();/*
    qDebug() << "Definition:" << model->getCurrentDefinition();*/

    ui->definitionLabel->setText(model->getCurrentDescription());
    ui->rootLabel->setText(model->getCurrentRoot());

    // Block signals during combo box update to prevent recursion
    QSignalBlocker blocker(ui->rootComboBox);

    ui->rootComboBox->clear();
    QVector<QString> roots = model->getListOfRoots();
    for (const QString& root : roots)
    {
        ui->rootComboBox->addItem(root);
    }

    ui->rootComboBox->setCurrentIndex(index);
}

void MainWindow::beginButtonClicked()
{
    // Placeholder for future implementation
}

void MainWindow::on_backButton_clicked()
{
    clearBoxList();
    ui->stackedWidget->setCurrentWidget(ui->profile);



    // clear then populate word bank list
    ui->listWidget->clear();
    ui->listWidget->setStyleSheet("color: white;");
    QStringList words = model->getBuiltWords();
        qDebug() << "Built words:" << words;
    for (const QString& word : words)
    {
        ui->listWidget->addItem(word);
    }
}

void MainWindow::on_rootComboBox_currentIndexChanged(int index)
{
    if (index < 0 || index >= model->getListOfRoots().length())
    {
        qDebug() << "Invalid index in combo box:" << index;
        return;
    }
    qDebug() << "index selected is" << index;
    model->updateCurrentIndex(index);
}

void MainWindow::onLearnButtonClicked()
{
    if (!ui->learn) {
        qDebug() << "ui->learn is null!";
        return;
    }
    ui->stackedWidget->setCurrentWidget(ui->learn);
    qDebug() << "Learn button clicked!";

}

void MainWindow::onPracticeButtonClicked()
{
    ui->stackedWidget->setCurrentIndex(1); //TODO change back if it's taking to wrong window MARY

}

void MainWindow::onStartButtonPushed()
{
    ui->stackedWidget->setCurrentWidget(ui->profile);
    setupPhysicsBoundaries();

}

void MainWindow::showInfoDialog()
{
    QMessageBox infoBox;
    infoBox.setWindowTitle("How To Play");
    infoBox.setText("Radices");

    infoBox.setInformativeText(
        "There are 3 main activities to teach you about latin roots:\n\n"
        "• A lesson where you learn about a root and it's origin \n"
        "• An exploration activity where you combine roots and learn their meanings\n"
        "• A challenge where you must combine the root you learned with a new root using a given "
        "definition\n\n"
        "Happy learning! or should we say... Felix Doctrina!");
    infoBox.setIcon(QMessageBox::Information);

    infoBox.setStyleSheet("* { color: #331832; }"
                          "QMessageBox {"
                          "   background-color: #C6D8D3;"
                          "}"
                          "QLabel {"
                          "   color: #333333;"
                          "   font-size: 12px;"
                          "}"
                          "QPushButton {"
                          "   background-color: #D81E5B;"
                          "   color: white;"
                          "   border-radius: 3px;"
                          "   padding: 5px 10px;"
                          "}"
                          "QPushButton:hover {"
                          "   background-color: #E95D8C;"
                          "}");

    infoBox.exec();
}

void MainWindow::setupBox2D()
{
    // Initialize Box2D with downward gravity
    b2Vec2 gravity(0.0f, 20.0f);
    world = new b2World(gravity);

    // Create the whiteboard scene
    scene = new QGraphicsScene();

    // Create a ground body to prevent boxes from falling through the bottom
    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(500.0f, 525.0f);
    b2Body* groundBody = world->CreateBody(&groundBodyDef);
    trackedBodies.push_back(groundBody);

    b2PolygonShape groundBox;
    groundBox.SetAsBox(500.0f, 1.0f);     // The extents are the half-widths of the box.
    groundBody->CreateFixture(&groundBox, 0.0f);

    // Set up timer for physics simulation and box position updates
    connect(timer, &QTimer::timeout, this, [=]()
    {
        world->Step(1.0f / 30.0f, 6, 20);
        for(auto [key, value] : boxList.asKeyValueRange())
        {
            key->updatePosition();
            key->trackDrag();
        }
    });
}

void MainWindow::setupStyleSheets()
{
    // Base app styling
    this->setStyleSheet(
        "* { color: #331832; }"
        "QWidget#MainWindow, QWidget#centralwidget {"
        "   background-color: #FDF0D5;"
        "}"

        // Welcome screen styling
        "QLabel#welcomeTitle, QLabel#welcomeMessage, "
        "QLabel#welcomeTitle_2, QLabel#welcomeTitle_3, QLabel#welcomeTitle_4 {"
        "   color: #331832;"
        "   font-size: 24px;"
        "   font-weight: bold;"
        "   padding: 10px;"
        "}"

        "QLabel#welcomeMessage {"
        "   font-size: 18px;"
        "   font-weight: normal;"
        "}"

        "QComboBox QAbstractItemView {"
        "   background-color: #C6D8D3;"
        "   color: #331832;"
        "   border: 1px solid #999;"
        "   selection-background-color: #F0544F;"
        "   selection-color: white;"
        "}"

        // Message box base styling
        "QMessageBox {"
        "   background-color: #FDF0D5;"
        "   color: #331832;"
        "}"
        "QMessageBox QLabel {"
        "   color: #331832;"
        "   font-size: 12px;"
        "}"
        "QMessageBox QPushButton {"
        "   background-color: #F0544F;"
        "   color: white;"
        "   border-radius: 5px;"
        "   padding: 8px 16px;"
        "   font-weight: bold;"
        "   min-width: 80px;"
        "}"
        "QMessageBox QPushButton:hover {"
        "   background-color: #f37773;"
        "}"

        // Buttons styling
        "QPushButton {"
        "   background-color: #F0544F;"
        "   color: white;"
        "   border-radius: 5px;"
        "   padding: 8px 16px;"
        "   font-weight: bold;"
        "   min-width: 100px;"
        "}"

        "QPushButton:hover {"
        "   background-color: #f37773;"
        "}"

        "QPushButton:pressed {"
        "   background-color: #D81E5B;"
        "}"

        // Info button
        "QToolButton#infoButton {"
        "   background-color: #D81E5B;"
        "   color: white;"
        "   border-radius: 15px;"
        "   margin-top: 10px;"
        "   font-weight: bold;"
        "}"

        "QToolButton#infoButton:hover {"
        "   background-color: #ed7fa3;"
        "}"

        // Content labels styling
        "QLabel#rootLabel, QLabel#definitionLabel, QLabel#wordPrompt {"
        "   color: #331832;"
        "   background-color: #C6D8D3;"
        "   font-size: 14px;"
        "   padding: 12px;"
        "   border: 1px solid #999;"
        "   border-radius: 6px;"
        "}"

        // Stats labels styling
        "QLabel#LearningSinceLabel, QLabel#totalWordsBuiltLabel {"
        "   color: #331832;"
        "   font-size: 14px;"
        "   padding: 5px;"
        "}"

        // Word bank list
        "QListWidget {"
        "   background-color: #C6D8D3;"
        "   border-radius: 6px;"
        "   border: 1px solid #999;"
        "   padding: 5px;"
        "}"

        // Combo box
        "QComboBox {"
        "   background-color: #C6D8D3;"
        "   color: #331832;"
        "   border-radius: 4px;"
        "   padding: 4px;"
        "   border: 1px solid #999;"
        "}"

        "QComboBox QAbstractItemView {"
        "   background-color: #C6D8D3;"
        "   color: #331832;"
        "   border: 1px solid #999;"
        "   selection-background-color: #F0544F;"
        "   selection-color: white;"
        "}"

        "QComboBox::drop-down {"
        "   border: none;"
        "   width: 24px;"
        "}"

        "QComboBox::down-arrow {"
        "   image: url(:/resources/dropdown-arrow.png);"
        "   width: 16px;"
        "   height: 16px;"
        "}"

        // LCD Number
        "QLCDNumber {"
        "   background-color: #C6D8D3;"
        "   color: #331832;"
        "   border: 1px solid #999;"
        "   border-radius: 6px;"
        "}"

        // Graphics Views
        "QGraphicsView {"
        "   background-color: white;"
        "   border: 2px solid #999;"
        "   border-radius: 8px;"
        "}"
        );

    // Additional specific widget styling
    ui->wordPrompt->setStyleSheet(
        "QLabel {"
        "   color: #331832;"
        "   background-color: #C6D8D3;"
        "   font-size: 16px;"
        "   padding: 15px;"
        "   border: 1px solid #999;"
        "   border-radius: 8px;"
        "}"
        );

    ui->challengePrompt->setStyleSheet(
        "QLabel {"
        "   color: #331832;"
        "   font-size: 14px;"
        "   font-weight: bold;"
        "   margin-top: 5px;"
        "}"
        );

    // Reset progress button - different style to indicate caution
    ui->resetProgressButton->setStyleSheet(
        "QPushButton {"
        "   background-color: #D81E5B;"
        "   color: white;"
        "   border-radius: 5px;"
        "   padding: 6px 12px;"
        "   font-weight: bold;"
        "   font-size: 12px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #ed7fa3;"
        "}"
        );
}

// ===== Sandbox Functions =====

void MainWindow::onSandboxButtonPushed()
{
    clearBoxList();
    ui->stackedWidget->setCurrentWidget(ui->sandbox);
    ui->sandboxView->setScene(scene);
    scene->setSceneRect(QRect(QPoint(0,0), ui->sandboxView->viewport()->rect().size()));

    // Update physics boundaries to match scene
    setupPhysicsBoundaries();
}

void MainWindow::addSandboxItem(QString text)
{
    // Create a new box and wrapper to add it to the scene
    auto newBox = new DraggableBox(text, world, QPointF(100, 75));
    setupBox(newBox);
}

void MainWindow::changeItemText(QString text)
{
    if (lastClicked)
    {
        qDebug() << "Changing text to: " << text;
        textChangeAnimation(lastClicked, text);
    }
}


void MainWindow::textChangeAnimation(DraggableBox* target, QString text)
{
    // Calculate the size of the box if the text were to change
    QSize currentSize = target->size();

    // Calculate the size of the box if the text were to change
    QFontMetrics metrics(target->font());
    QSize originalSize = target->getOriginalSize();
    QSize newSize = metrics.boundingRect(originalSize.width(), originalSize.height(), INT_MAX, 300, Qt::TextWordWrap, text).size();

    // Animation to grow/shrink the box
    QPropertyAnimation* anim = new QPropertyAnimation(target, "size");
    anim->setDuration(400);
    anim->setStartValue(currentSize);
    anim->setEndValue(newSize);
    anim->setEasingCurve(QEasingCurve::InOutQuad);

    // Update the text after the animation is complete
    QObject::connect(anim, &QPropertyAnimation::finished, [=]() {
        target->setText(text);
    });

    target->setText("");
    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void MainWindow::onProfilePlayClicked()
{
    ui->stackedWidget->setCurrentWidget(ui->play);
    ui->wordPrompt->setText("Please create a word that means " + model->getChallengeDef() + " using "
        "the root, " + model->getCurrentRoot() + ", based on what you just learned.");

    ui->wordPrompt->setStyleSheet(
        "QLabel {"
        "   color: #222;"                    // dark gray text
        "   background-color: #f0f0f0;"      // light gray background
        "   font-size: 14px;"                // consistent font size
        "   padding: 10px;"                  // some internal spacing
        "   border: 1px solid #999;"         // subtle border
        "   border-radius: 6px;"             // rounded corners like other labels
        "}"
        );


    // do we even need to clear the boxes?
    // for (auto it = boxList.begin(); it != boxList.end(); ++it) {
    //     scene->removeItem(it.value());
    //     delete it.key();
    //     delete it.value();
    // }
    // boxList.clear();

    // Display the root as a fixed box and add challenge word parts
    setupPhysicsBoundaries();
    addBoxesToPlayScreen();

}


void MainWindow::addBoxesToPlayScreen()
{
    clearBoxList();

    // Ensure we're on the correct widget in the stack
    if (ui->stackedWidget->currentWidget() != ui->play)
    {
        qDebug() << "Not on play page, switching now";
        ui->stackedWidget->setCurrentWidget(ui->play);
    }

    // Access the QGraphicsView inside the play widget
    QGraphicsView* playView = ui->play->findChild<QGraphicsView*>("graphicsView");
    if (!playView)
    {
        qDebug() << "Error: Cannot find graphicsView in ui->play";
        return;
    }
    // Lock the view size and prevent it from expanding when dragging
    playView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    playView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    playView->setSceneRect(0, 650, 800, 400);  // shift upward by 450px
    playView->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    // Ensure the scene exists

    if (!playView->scene())
    {
        qDebug() << "Creating new scene for graphics view";
        QGraphicsScene* scene = new QGraphicsScene(playView);


        playView->setScene(scene);
    }

    // Creating new ground body for boxes
    QGraphicsScene* newScene = new QGraphicsScene(playView);
    playView->setScene(newScene);

    b2BodyDef groundBodyDef;
    groundBodyDef.position.Set(500.0f, 985.0f);
    b2Body* groundBody = world->CreateBody(&groundBodyDef);
    trackedBodies.push_back(groundBody);  // ✅ Add this

    b2PolygonShape groundBox;
    groundBox.SetAsBox(600.0f, 1.0f);
    groundBody->CreateFixture(&groundBox, 0.0f);

    b2BodyDef rightBodyDef;
    rightBodyDef.position.Set(925.0f, 500.0f);
    b2Body* rightBody = world->CreateBody(&rightBodyDef);
    trackedBodies.push_back(rightBody);  // ✅ Add this

    b2PolygonShape rightBox;
    rightBox.SetAsBox(1.0f, 500.0f);
    rightBody->CreateFixture(&rightBox, 0.0f);

    b2BodyDef leftBodyDef;
    leftBodyDef.position.Set(-25.0f, 500.0f);
    b2Body* leftBody = world->CreateBody(&leftBodyDef);
    trackedBodies.push_back(leftBody);  // ✅ Add this

    b2PolygonShape leftBox;
    leftBox.SetAsBox(1.0f, 500.0f);
    leftBody->CreateFixture(&leftBox, 0.0f);


    // Create a root box on the play screen
    QString currRoot = model->getCurrentRoot();
    QPointF centerPoint(playView->width() / 2 - 100, 750);
    auto rootBox = new DraggableBox(currRoot, world, centerPoint);
    rootBox->getBody()->SetType(b2_staticBody);

    rootBox->setStyleSheet(
        "DraggableBox {"
        "   background-color: #C6D8D3;"
        "   color: #331832;"
        "   font-weight: bold;"
        "   font-size: 14px;"
        "   border: 2px solid #D81E5B;"
        "   border-radius: 6px;"
        "   padding: 10px;"
        "}"
        );

    if (!rootBox)
    {
        qDebug() << "Failed to create rootBox";
        return;
    }

    rootBox->setStyleSheet("background-color: #C6D8D3; font-weight: bold;");
    rootBox->installEventFilter(new NoDragFilter(rootBox));
    QGraphicsProxyWidget* rootProxy = new QGraphicsProxyWidget();
    rootProxy->setWidget(rootBox);
    boxList.insert(rootBox, rootProxy);
    connect(rootBox, &DraggableBox::boxDropped, this, &MainWindow::handleBoxDrop);


    // Safe add to scene
    try
    {
        playView->scene()->addItem(rootProxy);
    } catch (const std::exception& e) {
        qDebug() << "Exception adding rootProxy to scene:" << e.what();
        return;
    } catch (...) {
        qDebug() << "Unknown exception adding rootProxy to scene";
        return;
    }

    if (!playView->scene())
    {
        QGraphicsScene* scene = new QGraphicsScene(playView);
        playView->setScene(scene);
    }


    // Create additional challenge word parts boxes
    QVector<QString> parts = model->getRootChallengeWordParts();
    int spacing = 150;
    int startX = (playView->width() - (parts.size() * spacing)) / 2;
    int y = 850; // Y position below the root box
    for (int i = 0; i < parts.size(); ++i)
    {
        QPointF position(startX + i * spacing, y);
        auto partBox = new DraggableBox(parts[i], world, position);

        // Word part styling
        partBox->setStyleSheet(
            "DraggableBox {"
            "   background-color: #F0544F;"
            "   color: white;"
            "   font-weight: bold;"
            "   font-size: 14px;"
            "   border: 2px solid #331832;"
            "   border-radius: 6px;"
            "   padding: 10px;"
            "}"
            "DraggableBox:hover {"
            "   background-color: #f37773;"
            "   border: 2px solid #D81E5B;"
            "}"
            );

        connect(partBox, &DraggableBox::boxDropped, this, &MainWindow::handleBoxDrop);

        QGraphicsProxyWidget* proxy = new QGraphicsProxyWidget();
        proxy->setWidget(partBox);
        boxList.insert(partBox, proxy);
        playView->scene()->addItem(proxy);
    }
}


void MainWindow::clearBoxList()
{
     for (auto box : boxList)
     {
        delete box;
     }
     boxList.clear();

    // refresh scene after clearing
    scene->update();
}


void MainWindow::handleBoxDrop(DraggableBox* droppedBox)
{
    if (!boxList.contains(droppedBox)) return;

    DraggableBox* other = nullptr;
    if (isColliding(droppedBox, other))
    {
        qDebug() << "dropped box: " << droppedBox->getWord();
        qDebug() << "other box: " << other->getWord();
        auto currentWidget = ui->stackedWidget->currentWidget();

        // Check what the current screen is
        if (currentWidget == ui->sandbox)
        {
            Word newWord;
            if (model->isSandboxWord(droppedBox->getWord(), other->getWord(), newWord))
            {
                qDebug() << " Made it here! 4";
                createSandboxWord(droppedBox, other, newWord);
                qDebug() << " Made it here! 5";

            }
        }
        else if (currentWidget == ui->play)
        {
            QMessageBox messageBox;

            // Snap the boxes together if the created word is correct
            if (isComboCorrect(droppedBox, other))
            {
                messageBox.setWindowTitle("Success!");
                messageBox.setText("Correct! You formed: " + model->getCurrentChallengeWord());
                messageBox.setIcon(QMessageBox::Information);

                // Apply custom styling to match your app's theme
                messageBox.setStyleSheet(
                              "QMessageBox {"
                              "   background-color: #FDF0D5;"
                              "   color: #331832;"
                              "}"
                              "QLabel {"
                              "   color: #331832;"
                              "   font-size: 12px;"
                              "}"
                              "QPushButton {"
                              "   background-color: #F0544F;"
                              "   color: white;"
                              "   border-radius: 5px;"
                              "   padding: 8px 16px;"
                              "   font-weight: bold;"
                              "   min-width: 100px;"
                              "}"
                              "QPushButton:hover {"
                              "   background-color: #f37773;"
                              "}"
                );
                messageBox.exec();
                model->advance();
                ui->stackedWidget->setCurrentWidget(ui->learn);
                updateRootInfo(model->getCurrentIndex());
            }
            else
            {
                messageBox.setWindowTitle("Incorrect!");
                messageBox.setText("That's not the right word. Try again.");
                messageBox.setIcon(QMessageBox::Information);

                messageBox.setStyleSheet(
                    "QMessageBox {"
                    "   background-color: #FDF0D5;"
                    "   color: #331832;"
                    "}"
                    "QLabel {"
                    "   color: #331832;"
                    "   font-size: 12px;"
                    "}"
                    "QPushButton {"
                    "   background-color: #F0544F;"
                    "   color: white;"
                    "   border-radius: 5px;"
                    "   padding: 8px 16px;"
                    "   font-weight: bold;"
                    "   min-width: 100px;"
                    "}"
                    "QPushButton:hover {"
                    "   background-color: #f37773;"
                    "}"
                    );
                messageBox.exec();
            }
        }
    }
}

bool MainWindow::isComboCorrect(DraggableBox* box1, DraggableBox* box2)
{

    // reget the current root in model
    QString rootWord = model->getCurrentRoot();

    QString right = box1->getWord();
    QString left = box2->getWord();
    QString createdCombo = left + right;
    QString createdCombo2 = right + left;

    QString expectedCombo = model->getCurrentChallengeWord();

    // Compare while ignoring casing
    if (createdCombo.compare(expectedCombo, Qt::CaseInsensitive) == 0)
    {
        combineBoxesSuffix(box1, box2);
        model->recordBuiltWord(expectedCombo);
        return true;
    }
    else if (createdCombo2.compare(expectedCombo, Qt::CaseInsensitive) == 0)
    {
        combineBoxesPrefix(box1, box2);
        model->recordBuiltWord(expectedCombo);

        return true;
    }

    return false;
}


void MainWindow::combineBoxesSuffix(DraggableBox* box1, DraggableBox* box2)
{
    // snap logic, whereever boxes is dropped, it will snap to the right of the root
    QRect box2Area = box2->geometry();

    QPoint snapPoint(box2Area.right(), box2Area.top());
    box1->move(snapPoint);
    box1->getBody()->SetTransform(b2Vec2(snapPoint.x(), snapPoint.y()), 0);

    box1->getBody()->SetType(b2_staticBody);
    box1->setEnabled(false);
}

void MainWindow::combineBoxesPrefix(DraggableBox* prefix, DraggableBox* root)
{
    QRect rootRect = root->geometry();
    QPoint snapPoint(rootRect.left() - prefix->width(), rootRect.top());

    prefix->move(snapPoint);
    prefix->getBody()->SetTransform(b2Vec2(snapPoint.x(), snapPoint.y()), 0);
    prefix->getBody()->SetType(b2_staticBody);
    prefix->setEnabled(false);
}



bool MainWindow::isColliding(DraggableBox* box, DraggableBox*& other) {
    QRect boxArea = box->geometry();

    // check if current box has "collided" with any of the other boxes
    for (auto it = boxList.begin(); it != boxList.end(); ++it)
    {
        DraggableBox* otherBox = it.key();
        if (otherBox == box) continue;
        QRect otherArea = otherBox->geometry();

        if (boxArea.intersects(otherArea))
        {
            other = otherBox;

            return true;
        }

    }
    return false;

}

void MainWindow::setupPhysicsBoundaries()
{
    // Draw visible boundary rectangles
    scene->clear(); // Clear previous items
    QPen boundaryPen(Qt::red, 2);
    scene->addRect(scene->sceneRect(), boundaryPen);


    std::vector<b2Body*> bodiesToDestroy;

    // Clear any existing static bodies first
    for (b2Body* body = world->GetBodyList(); body; ) {
        b2Body* next = body->GetNext(); // Store next before potential destruction
        if (body->GetType() == b2_staticBody) {
            bodiesToDestroy.push_back(body);
        }
        body = next;
    }

    for (b2Body* body : trackedBodies) {
        world->DestroyBody(body);
    }
    trackedBodies.clear();


    // Get scene dimensions
    QRectF sceneRect = scene->sceneRect();
    float width = sceneRect.width();
    float height = sceneRect.height();

    // Create boundary body
    b2BodyDef boundaryDef;
    boundaryDef.type = b2_staticBody;
    b2Body* boundaryBody = world->CreateBody(&boundaryDef);

    // Create fixtures for boundaries
    b2PolygonShape boundaryShape;
    float thickness = 25.0f; // Thickness of boundary walls

    // Bottom boundary
    boundaryShape.SetAsBox(width/2, thickness/2, b2Vec2(width/2, height-thickness/2), 0);
    boundaryBody->CreateFixture(&boundaryShape, 0.0f);

    // Left boundary
    boundaryShape.SetAsBox(thickness/2, height/2, b2Vec2(thickness/2, height/2), 0);
    boundaryBody->CreateFixture(&boundaryShape, 0.0f);

    // Right boundary
    boundaryShape.SetAsBox(thickness/2, height/2, b2Vec2(width-thickness/2, height/2), 0);
    boundaryBody->CreateFixture(&boundaryShape, 0.0f);

    // Top boundary (optional)
    boundaryShape.SetAsBox(width/2, thickness/2, b2Vec2(width/2, thickness/2), 0);
    boundaryBody->CreateFixture(&boundaryShape, 0.0f);

    qDebug() << "Physics boundaries created:";
    qDebug() << " - Width:" << width;
    qDebug() << " - Height:" << height;
}

void MainWindow::createSandboxWord(DraggableBox* root1, DraggableBox* root2, Word newWord)
{
    // Get the position for the new combined box (middle of the two boxes)
    try
    {
        QGraphicsProxyWidget* proxy1 = boxList.value(root1);
        QGraphicsProxyWidget* proxy2 = boxList.value(root2);

        // Calculate the center position between the two boxes
        QPointF midPoint((proxy1->pos().x() + proxy2->pos().x()) / 2,
                         (proxy1->pos().y() + proxy2->pos().y()) / 2);

        // Create a new combined box at this position
        auto newWordBox = new DraggableWord(root1->getWord(), root2->getWord(), newWord.getName(), world, midPoint);
        setupBox(newWordBox);

        // Make old boxes invisible immediately so they appear to be gone
        proxy1->setVisible(false);
        proxy2->setVisible(false);

        deleteBox(root1, proxy1);
        deleteBox(root2, proxy2);

        // On double click, split the word
        connect(newWordBox, &DraggableWord::doubleClicked, this,
                [newWordBox, this](QString root1, QString root2)
                {
                    splitWord(root1, root2, newWordBox);
        });
    }
    catch(...) {}

}

void MainWindow::setupBox(DraggableBox* newBox)
{
    try
    {
    boxStatus.insert(newBox, Name);

        newBox->setStyleSheet(
            "DraggableBox {"
            "   background-color: #F0544F;"
            "   color: white;"
            "   border-radius: 6px;"
            "   padding: 10px;"
            "   font-weight: bold;"
            "   border: 2px solid #D81E5B;"
            "}"
            "DraggableBox:hover {"
            "   background-color: #f37773;"
            "   border: 2px solid #331832;"
            "}"
            );


    // Connect click handling to toggle between word and definition
    connect(newBox, &DraggableBox::clicked, this, [this, newBox]()
            {
                this->lastClicked = newBox;

                // Toggle between Word and Definition states
                if (boxStatus[newBox] == Name)
                {
                    qDebug() << "showing definition";
                    emit retrieveDefinition(newBox->getWord());
                    boxStatus[newBox] = Definition;
                }
                else
                {
                    qDebug() << "showing word/root";
                    changeItemText(newBox->getWord());
                    boxStatus[newBox] = Name;
                }
            });

    // box colliision detection
    connect(newBox, &DraggableBox::boxDropped, this, &MainWindow::handleBoxDrop);

    // Create proxy widget and add to scene
    auto proxy = new QGraphicsProxyWidget();
    proxy->setWidget(newBox);
    proxy->setTransformOriginPoint(newBox->width() / 2, newBox->height() / 2);
    proxy->setRotation(0);

    boxList.insert(newBox, proxy);

    scene->addItem(proxy);
    }
    catch (...){}
}

void MainWindow::splitWord(QString root1, QString root2, DraggableWord* word)
{
    try {
        QGraphicsProxyWidget* wordWidget = boxList.value(word);

        // Get the position, then call animation
        QPointF pos = wordWidget->pos();
        createExplosionEffect(pos);

        // Create 2 new boxes and fling them

        // Calculate angles for launching the pieces
        float angleStep = 2.0f * M_PI / 2;
        float currentAngle = 15.0f;
        float launchForce = 150.0f; // Launch force (adjust as needed)

        // Create the new boxes with physics launch
        for (int i = 0; i < 2; i++)
        {
            // Calculate launch direction
            float launchX = cos(currentAngle) * launchForce;
            float launchY = sin(currentAngle) * launchForce;
            currentAngle += angleStep;

            // Create a box at the original position
            DraggableBox* newBox = nullptr;
            if (i == 0)
            {
                newBox = new DraggableBox(root1, world, pos);
            }
            else
            {
                newBox = new DraggableBox(root2, world, pos);
            }

            setupBox(newBox);


            // Apply the launch velocity
            b2Body* body = newBox->getBody();
            if (body)
            {
                body->SetLinearVelocity(b2Vec2(launchX, launchY));
                body->SetAngularVelocity((QRandomGenerator::global()->bounded(10) - 5) * 0.5f); // Random spin
                body->SetAwake(true);
            }
        }

        // delete the old word
        deleteBox(word, wordWidget);

    }

    catch(...) {}
}

void MainWindow::deleteBox(DraggableBox* box, QGraphicsProxyWidget* proxy)
{
    // Safely delete the box after a short delay
    QTimer::singleShot(100, [this, box, proxy]() {
        // Remove from scene
        scene->removeItem(proxy);

        // Update data structures
        if (lastClicked == box)
        {
            lastClicked = nullptr;
        }

        boxStatus.remove(box);
        boxList.remove(box);

        // Delete the proxies (which will delete the boxes)
        delete proxy;
    });
}

void MainWindow::createExplosionEffect(const QPointF& position)
{
    // Create a bright flash at the center
    QGraphicsEllipseItem* flash = new QGraphicsEllipseItem(
        position.x() - 15,
        position.y() - 15,
        30, 30);
    flash->setBrush(QBrush(QColor(255, 255, 200)));
    flash->setPen(Qt::NoPen);
    scene->addItem(flash);

    // Create multiple expanding circles using timers
    int frames = 10;
    for (int i = 0; i < frames; i++) {
        QTimer::singleShot(i * 40, [this, position, i, frames, flash]() {
            // Calculate increasing size
            float size = 10.0f + (i * 10.0f);

            // Calculate decreasing opacity
            int alpha = 200 - ((i * 200) / frames);

            // Create circle at the right size and opacity
            QGraphicsEllipseItem* circle = new QGraphicsEllipseItem(
                position.x() - size/2,
                position.y() - size/2,
                size, size);

            // Use orange for explosion, fading out
            QColor color;
            if (i % 3 == 0) {
                color = QColor(240, 84, 79, alpha); // #F0544F
            } else if (i % 3 == 1) {
                color = QColor(216, 30, 91, alpha); // #D81E5B
            } else {
                color = QColor(198, 216, 211, alpha); // #C6D8D3
            }
            circle->setBrush(QBrush(color));
            circle->setPen(Qt::NoPen);

            scene->addItem(circle);

            // Remove after a short delay
            QTimer::singleShot(300, [circle]()
                               {
                if (circle->scene())
                {
                    circle->scene()->removeItem(circle);
                    delete circle;
                }
            });

            // Remove the flash after the first frame
            if (i == 0 && flash->scene()) {
                flash->scene()->removeItem(flash);
                delete flash;
            }
        });
    }
}

void MainWindow::updateWordCountDisplay(int count)
{
    ui->totalWordsBuiltLabel->setText("Total Words Built: " + QString::number(count));
    ui->totalWordsLCD->display(count);
}

void MainWindow::updateFirstWordDate(QDateTime date)
{
    QString dateString = date.toString("MMM d, yyyy");
    ui->LearningSinceLabel->setText("Learning Since: " + dateString);
}

void MainWindow::resetProgressClicked()
{
    // Show confirmation dialog
    QMessageBox confirmBox;
    confirmBox.setWindowTitle("Reset Progress");
    confirmBox.setText("Are you sure you want to reset all progress? This cannot be undone.");
    confirmBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    confirmBox.setDefaultButton(QMessageBox::No);
    confirmBox.setIcon(QMessageBox::Question);

    // Apply styling
    confirmBox.setStyleSheet(
        "QMessageBox {"
        "   background-color: #FDF0D5;"
        "   color: #331832;"
        "}"
        "QLabel {"
        "   color: #331832;"
        "   font-size: 12px;"
        "}"
        "QPushButton {"
        "   background-color: #F0544F;"
        "   color: white;"
        "   border-radius: 5px;"
        "   padding: 8px 16px;"
        "   font-weight: bold;"
        "   min-width: 100px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #f37773;"
        "}"
        );

    int reply = confirmBox.exec();

    if (reply == QMessageBox::Yes)
    {
        model->resetProgress();

        // Update UI elements directly
        ui->totalWordsLCD->display(0);
        ui->LearningSinceLabel->setText("No progress yet!");

        // Clear the word list if you have one
        ui->listWidget->clear();

        QMessageBox infoBox;
        infoBox.setWindowTitle("Progress Reset");
        infoBox.setText("All progress has been reset successfully.");
        infoBox.setIcon(QMessageBox::Information);
        infoBox.setStyleSheet(
            "QMessageBox {"
            "   background-color: #FDF0D5;"
            "   color: #331832;"
            "}"
            "QLabel {"
            "   color: #331832;"
            "   font-size: 12px;"
            "}"
            "QPushButton {"
            "   background-color: #F0544F;"
            "   color: white;"
            "   border-radius: 5px;"
            "   padding: 8px 16px;"
            "   font-weight: bold;"
            "   min-width: 100px;"
            "}"
            "QPushButton:hover {"
            "   background-color: #f37773;"
            "}"
            );
        infoBox.exec();
    }
}
