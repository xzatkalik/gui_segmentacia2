/********************************************************************************
** Form generated from reading UI file 'mypainter.ui'
**
** Created by: Qt User Interface Compiler version 5.8.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MYPAINTER_H
#define UI_MYPAINTER_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MyPainterClass
{
public:
    QAction *actionOpen;
    QAction *actionSave;
    QAction *actionClear;
    QAction *actionNew;
    QAction *actionsegmentuj;
    QAction *actionGrayscale;
    QAction *actioncisti_pixely;
    QAction *actionpush_relabel;
    QAction *actionAbout;
    QWidget *centralWidget;
    QHBoxLayout *horizontalLayout_2;
    QHBoxLayout *horizontalLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents_3;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *label_3;
    QCheckBox *prepinac;
    QLabel *objekt_pocet;
    QLabel *pozadie_pocet;
    QLabel *label_2;
    QDoubleSpinBox *doubleSpinBox;
    QPushButton *pushButton_3;
    QPushButton *pushButton_2;
    QPushButton *pushButton;
    QLabel *label_4;
    QSpinBox *spinBox;
    QMenuBar *menuBar;
    QMenu *menuFile;
    QMenu *menuEffects;
    QMenu *menusegmentacia;
    QMenu *menuHelp;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MyPainterClass)
    {
        if (MyPainterClass->objectName().isEmpty())
            MyPainterClass->setObjectName(QStringLiteral("MyPainterClass"));
        MyPainterClass->resize(613, 519);
        actionOpen = new QAction(MyPainterClass);
        actionOpen->setObjectName(QStringLiteral("actionOpen"));
        actionSave = new QAction(MyPainterClass);
        actionSave->setObjectName(QStringLiteral("actionSave"));
        actionClear = new QAction(MyPainterClass);
        actionClear->setObjectName(QStringLiteral("actionClear"));
        actionNew = new QAction(MyPainterClass);
        actionNew->setObjectName(QStringLiteral("actionNew"));
        actionsegmentuj = new QAction(MyPainterClass);
        actionsegmentuj->setObjectName(QStringLiteral("actionsegmentuj"));
        actionGrayscale = new QAction(MyPainterClass);
        actionGrayscale->setObjectName(QStringLiteral("actionGrayscale"));
        actioncisti_pixely = new QAction(MyPainterClass);
        actioncisti_pixely->setObjectName(QStringLiteral("actioncisti_pixely"));
        actionpush_relabel = new QAction(MyPainterClass);
        actionpush_relabel->setObjectName(QStringLiteral("actionpush_relabel"));
        actionAbout = new QAction(MyPainterClass);
        actionAbout->setObjectName(QStringLiteral("actionAbout"));
        centralWidget = new QWidget(MyPainterClass);
        centralWidget->setObjectName(QStringLiteral("centralWidget"));
        horizontalLayout_2 = new QHBoxLayout(centralWidget);
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_2->setObjectName(QStringLiteral("horizontalLayout_2"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        scrollArea = new QScrollArea(centralWidget);
        scrollArea->setObjectName(QStringLiteral("scrollArea"));
        scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents_3 = new QWidget();
        scrollAreaWidgetContents_3->setObjectName(QStringLiteral("scrollAreaWidgetContents_3"));
        scrollAreaWidgetContents_3->setGeometry(QRect(0, 0, 367, 456));
        scrollArea->setWidget(scrollAreaWidgetContents_3);

        horizontalLayout->addWidget(scrollArea);


        horizontalLayout_2->addLayout(horizontalLayout);

        groupBox = new QGroupBox(centralWidget);
        groupBox->setObjectName(QStringLiteral("groupBox"));
        groupBox->setMinimumSize(QSize(100, 0));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        label = new QLabel(groupBox);
        label->setObjectName(QStringLiteral("label"));
        label->setMaximumSize(QSize(50, 20));

        gridLayout->addWidget(label, 6, 0, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QStringLiteral("label_3"));

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        prepinac = new QCheckBox(groupBox);
        prepinac->setObjectName(QStringLiteral("prepinac"));
        prepinac->setChecked(true);

        gridLayout->addWidget(prepinac, 7, 0, 1, 1);

        objekt_pocet = new QLabel(groupBox);
        objekt_pocet->setObjectName(QStringLiteral("objekt_pocet"));

        gridLayout->addWidget(objekt_pocet, 0, 1, 1, 1);

        pozadie_pocet = new QLabel(groupBox);
        pozadie_pocet->setObjectName(QStringLiteral("pozadie_pocet"));

        gridLayout->addWidget(pozadie_pocet, 2, 1, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QStringLiteral("label_2"));

        gridLayout->addWidget(label_2, 2, 0, 1, 1);

        doubleSpinBox = new QDoubleSpinBox(groupBox);
        doubleSpinBox->setObjectName(QStringLiteral("doubleSpinBox"));
        doubleSpinBox->setMaximumSize(QSize(500, 16777215));
        doubleSpinBox->setMaximum(999.99);
        doubleSpinBox->setValue(10);

        gridLayout->addWidget(doubleSpinBox, 6, 1, 1, 2);

        pushButton_3 = new QPushButton(groupBox);
        pushButton_3->setObjectName(QStringLiteral("pushButton_3"));

        gridLayout->addWidget(pushButton_3, 4, 0, 1, 3);

        pushButton_2 = new QPushButton(groupBox);
        pushButton_2->setObjectName(QStringLiteral("pushButton_2"));

        gridLayout->addWidget(pushButton_2, 3, 0, 1, 3);

        pushButton = new QPushButton(groupBox);
        pushButton->setObjectName(QStringLiteral("pushButton"));
        pushButton->setCheckable(false);
        pushButton->setChecked(false);

        gridLayout->addWidget(pushButton, 1, 0, 1, 3);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QStringLiteral("label_4"));

        gridLayout->addWidget(label_4, 5, 0, 1, 1);

        spinBox = new QSpinBox(groupBox);
        spinBox->setObjectName(QStringLiteral("spinBox"));
        spinBox->setMaximum(9999999);
        spinBox->setValue(4);

        gridLayout->addWidget(spinBox, 5, 1, 1, 2);


        horizontalLayout_2->addWidget(groupBox);

        MyPainterClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MyPainterClass);
        menuBar->setObjectName(QStringLiteral("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 613, 21));
        menuFile = new QMenu(menuBar);
        menuFile->setObjectName(QStringLiteral("menuFile"));
        menuEffects = new QMenu(menuBar);
        menuEffects->setObjectName(QStringLiteral("menuEffects"));
        menusegmentacia = new QMenu(menuBar);
        menusegmentacia->setObjectName(QStringLiteral("menusegmentacia"));
        menuHelp = new QMenu(menuBar);
        menuHelp->setObjectName(QStringLiteral("menuHelp"));
        MyPainterClass->setMenuBar(menuBar);
        statusBar = new QStatusBar(MyPainterClass);
        statusBar->setObjectName(QStringLiteral("statusBar"));
        MyPainterClass->setStatusBar(statusBar);

        menuBar->addAction(menuFile->menuAction());
        menuBar->addAction(menuEffects->menuAction());
        menuBar->addAction(menusegmentacia->menuAction());
        menuBar->addAction(menuHelp->menuAction());
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionSave);
        menuEffects->addAction(actionClear);
        menuEffects->addAction(actionGrayscale);
        menusegmentacia->addAction(actionsegmentuj);
        menusegmentacia->addAction(actionpush_relabel);
        menusegmentacia->addSeparator();
        menusegmentacia->addAction(actioncisti_pixely);
        menuHelp->addAction(actionAbout);

        retranslateUi(MyPainterClass);
        QObject::connect(actionOpen, SIGNAL(triggered()), MyPainterClass, SLOT(ActionOpen()));
        QObject::connect(actionSave, SIGNAL(triggered()), MyPainterClass, SLOT(ActionSave()));
        QObject::connect(actionClear, SIGNAL(triggered()), MyPainterClass, SLOT(EffectClear()));
        QObject::connect(actionNew, SIGNAL(triggered()), MyPainterClass, SLOT(ActionNew()));
        QObject::connect(actionsegmentuj, SIGNAL(triggered()), MyPainterClass, SLOT(segmentuj()));
        QObject::connect(actionGrayscale, SIGNAL(triggered()), MyPainterClass, SLOT(grayscale()));
        QObject::connect(actioncisti_pixely, SIGNAL(triggered()), MyPainterClass, SLOT(cisti()));
        QObject::connect(actionpush_relabel, SIGNAL(triggered()), MyPainterClass, SLOT(segmentuj_push()));
        QObject::connect(actionAbout, SIGNAL(triggered()), MyPainterClass, SLOT(help()));
        QObject::connect(pushButton, SIGNAL(clicked()), MyPainterClass, SLOT(show_object()));
        QObject::connect(pushButton_2, SIGNAL(clicked()), MyPainterClass, SLOT(show_back()));
        QObject::connect(pushButton_3, SIGNAL(clicked()), MyPainterClass, SLOT(cisti()));
        QObject::connect(prepinac, SIGNAL(clicked()), MyPainterClass, SLOT(refresh_edges()));

        QMetaObject::connectSlotsByName(MyPainterClass);
    } // setupUi

    void retranslateUi(QMainWindow *MyPainterClass)
    {
        MyPainterClass->setWindowTitle(QApplication::translate("MyPainterClass", "Segmentacia obrazu", Q_NULLPTR));
        actionOpen->setText(QApplication::translate("MyPainterClass", "Otvori\305\245...", Q_NULLPTR));
        actionSave->setText(QApplication::translate("MyPainterClass", "Ulo\305\276i\305\245 ako...", Q_NULLPTR));
        actionClear->setText(QApplication::translate("MyPainterClass", "\304\214isti plochu", Q_NULLPTR));
        actionNew->setText(QApplication::translate("MyPainterClass", "New", Q_NULLPTR));
        actionsegmentuj->setText(QApplication::translate("MyPainterClass", "Ford-Fulkerson", Q_NULLPTR));
        actionGrayscale->setText(QApplication::translate("MyPainterClass", "Grayscale - Odtiene \305\241edej", Q_NULLPTR));
        actioncisti_pixely->setText(QApplication::translate("MyPainterClass", "Vyma\305\276 zvolen\303\251 pixely objektu a pozadia", Q_NULLPTR));
        actionpush_relabel->setText(QApplication::translate("MyPainterClass", "Push-relabel", Q_NULLPTR));
        actionAbout->setText(QApplication::translate("MyPainterClass", "O programe", Q_NULLPTR));
        groupBox->setTitle(QApplication::translate("MyPainterClass", "menu", Q_NULLPTR));
        label->setText(QApplication::translate("MyPainterClass", "Lambda:", Q_NULLPTR));
        label_3->setText(QApplication::translate("MyPainterClass", "Pocet objekt pixelov:", Q_NULLPTR));
        prepinac->setText(QApplication::translate("MyPainterClass", "Hranovy detektor", Q_NULLPTR));
        objekt_pocet->setText(QApplication::translate("MyPainterClass", "0", Q_NULLPTR));
        pozadie_pocet->setText(QApplication::translate("MyPainterClass", "0", Q_NULLPTR));
        label_2->setText(QApplication::translate("MyPainterClass", "Pocet pixelov pozadia:", Q_NULLPTR));
        pushButton_3->setText(QApplication::translate("MyPainterClass", "Vyma\305\276 zvolen\303\251 pixely objektu a pozadia", Q_NULLPTR));
        pushButton_2->setText(QApplication::translate("MyPainterClass", "Vypis pixely pozadia", Q_NULLPTR));
        pushButton->setText(QApplication::translate("MyPainterClass", "Vypis pixely objektu", Q_NULLPTR));
        label_4->setText(QApplication::translate("MyPainterClass", "Vyska s vrchola:", Q_NULLPTR));
        menuFile->setTitle(QApplication::translate("MyPainterClass", "S\303\272bor", Q_NULLPTR));
        menuEffects->setTitle(QApplication::translate("MyPainterClass", "Efekty", Q_NULLPTR));
        menusegmentacia->setTitle(QApplication::translate("MyPainterClass", "Segment\303\241cia", Q_NULLPTR));
        menuHelp->setTitle(QApplication::translate("MyPainterClass", "Pomoc", Q_NULLPTR));
    } // retranslateUi

};

namespace Ui {
    class MyPainterClass: public Ui_MyPainterClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MYPAINTER_H
