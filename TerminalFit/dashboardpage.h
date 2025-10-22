#ifndef DASHBOARDPAGE_H
#define DASHBOARDPAGE_H
#include "qlabel.h"
#include "qlineedit.h"
#include "qradiobutton.h"
#include <QWidget>
#include <QComboBox>
#include <QPushButton>

class User {
public:
    QString username;
    int age;
    double height;
    double weight;
    QString goals;
    QString workoutDays;
    QString workoutLocation;
    QString dietPreferences;
    QString gender;
    double BMR;
    long dailyCals;
    double totalCals;
    int totalWorkoutDays=0;
    int currentWorkoutDay;
    // Add constructors, methods, etc.
};

class DashboardPage : public QWidget
{
    Q_OBJECT


public:
    explicit DashboardPage(QWidget *parent = nullptr);
    void setCurrentUser(QString username);
    void setHeight(const QString &height);

private slots:
    void goBackToMainPage();

signals:

public slots:
    void calculateCalories();
    void submitProfile();
    void editProfile();
    double calculateBMR();
    double adjustCaloriesForGoal();
    void workouts();
    void updateCalorieCalculatorUI();
    void dietPlanner();
    void saveTotalCalories();
    void loadTotalCalories();
    void compareDailyToTotalCalories();
    void onUpdateButtonClicked();

private:
    QLineEdit *weightInput;
    QLineEdit *heightInput;
    QLineEdit *ageInput;
    QRadioButton *maleRadioButton;
    QRadioButton *femaleRadioButton;
    QLabel *calorieResult;
    QLabel *planWindow;
    QLabel *dayOne;
    QLabel *dayTwo;
    QLabel *dayThree;
    QLabel *dayFour;
    QLabel *dayFive;
    QLabel *daySix;
    QLabel *daySeven;
    QComboBox *goalsComboBox;
    QComboBox *workoutDaysComboBox;
    QComboBox *workoutLocationComboBox;
    QComboBox *dietPreferenceComboBox;
    QComboBox *genderComboBox;
    QPushButton *submitBtn;
    QPushButton *editBtn;
    QPushButton *calculateBtn;
    QString currentUser;
    QLabel *bmrResultLabel;
    QLabel *dailyIntakeResultLabel;
    QLabel *bmrFormulaMetricLabel;
    QLabel *bmrFormulaEnglishLabel;
    QLabel *bmrExplanationLabel;
    QLabel *dailyIntakeValueLabel;
    QLabel *bmrValueLabel;
    double userHeight;
    User currentUserData;
    QWidget *dietPlannerTab;
    QLabel *dietPlannerLabel;
    QLabel *mealDayOne;
    QLabel *mealDayTwo;
    QLabel *mealDayThree;
    QLabel *mealDayFour;
    QLabel *mealDayFive;
    QLabel *mealDaySix;
    QLabel *mealDaySeven;
    QLabel *dietPlanDescription;
    QLabel *statisticsCal;
    QLabel *statsCalLabel;
    QLineEdit *statsCalInput;
    QPushButton *updateButton;
    QLabel *resultLabel;
    QString caloriesText;
    QLabel *comparisonLabel;
    QString comparisonResult;
    QString total;
    QLabel *workoutDaysLabel;
};

#endif // DASHBOARDPAGE_H
