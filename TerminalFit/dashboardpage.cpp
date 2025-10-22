#include "dashboardpage.h"
#include "mainwindow.h"
#include "sqlite3.h"
#include "iostream"
#include <QTabWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QPixmap>
#include <QPalette>
#include <QRadioButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QFile>
#include <QComboBox>
#include <QMessageBox>

DashboardPage::DashboardPage(QWidget *parent) : QWidget(parent), userHeight(0)
{



    QTabWidget *tabWidget = new QTabWidget(this);

    // Create tab pages for Profile Manager, Workouts, Calorie Tracker, Calorie Calculator, Statistics, and Settings
    QWidget *profileManagerTab = new QWidget;
    QWidget *workoutsTab = new QWidget;
    QWidget *dietPlannerTab = new QWidget;
    QWidget *calorieCalculatorTab = new QWidget;
    QWidget *statisticsTab = new QWidget;

    // PROFILE MANAGER ********************************************************************************************************************************************************************
    QVBoxLayout *profileManagerLayout = new QVBoxLayout;
    QLabel *profileManagerLabel = new QLabel("Welcome", this);
    profileManagerLayout->addWidget(profileManagerLabel);
    profileManagerTab->setLayout(profileManagerLayout);

    QLabel *genderLabel = new QLabel("Your Gender:", this);
    genderComboBox = new QComboBox(this);
    genderComboBox->addItems(QStringList() << "Choose Gender" << "Female" << "Male");
    profileManagerLayout->addWidget(genderLabel);
    profileManagerLayout->addWidget(genderComboBox);


    QLabel *ageLabel = new QLabel("Your Age:", this);
    ageInput = new QLineEdit(this);
    profileManagerLayout->addWidget(ageLabel);
    profileManagerLayout->addWidget(ageInput);

    QLabel *heightLabel = new QLabel("Your Height (inches):", this);
    heightInput = new QLineEdit(this);
    profileManagerLayout->addWidget(heightLabel);
    profileManagerLayout->addWidget(heightInput);

    QLabel *weightLabel = new QLabel("Your Weight (lbs):", this);
    weightInput = new QLineEdit(this);
    profileManagerLayout->addWidget(weightLabel);
    profileManagerLayout->addWidget(weightInput);

    QLabel *goalsLabel = new QLabel("What are your goals?", this);
    goalsComboBox = new QComboBox(this);
    goalsComboBox->addItems(QStringList() <<"Choose goal"<< "Lose weight" << "Gain weight" << "Maintain weight");
    profileManagerLayout->addWidget(goalsLabel);
    profileManagerLayout->addWidget(goalsComboBox);

    QLabel *workoutDaysLabel = new QLabel("How many days would you like to workout a week?", this);
    workoutDaysComboBox = new QComboBox(this);
    workoutDaysComboBox->addItems(QStringList() <<"Choose # of days"<< "2 days" << "3 days" << "4 days" << "5 days" << "6 days");
    profileManagerLayout->addWidget(workoutDaysLabel);
    profileManagerLayout->addWidget(workoutDaysComboBox);

    QLabel *workoutLocationLabel = new QLabel("Will you be working out at?", this);
    workoutLocationComboBox = new QComboBox(this);
    workoutLocationComboBox->addItems(QStringList() <<"Choose enviroment"<< "Gym" << "Home");
    profileManagerLayout->addWidget(workoutLocationLabel);
    profileManagerLayout->addWidget(workoutLocationComboBox);

    QLabel *dietPreferenceLabel = new QLabel("What diet do you prefer?", this);
    dietPreferenceComboBox = new QComboBox(this);
    dietPreferenceComboBox->addItems(QStringList() <<"Choose diet"<< "Keto" << "Vegan" << "Gluten-free" << "Intermittent fasting" << "High Protein" << "None");
    profileManagerLayout->addWidget(dietPreferenceLabel);
    profileManagerLayout->addWidget(dietPreferenceComboBox);

    submitBtn = new QPushButton("Submit", this);
    editBtn = new QPushButton("Edit", this);
    editBtn->setEnabled(false);  // Initially disabled, only enable after submission

    connect(submitBtn, &QPushButton::clicked, this, &DashboardPage::submitProfile);
    connect(editBtn, &QPushButton::clicked, this, &DashboardPage::editProfile);

    profileManagerLayout->addWidget(submitBtn);
    profileManagerLayout->addWidget(editBtn);
    profileManagerTab->setLayout(profileManagerLayout);

    ///////////////END OF PROFILE MANAGER *****************************************************************************************************************************************
    ///
    ///
    ///
    //////////////WORKOUTS TAB****************************************************************************************************************************************************
    QVBoxLayout *workoutsLayout = new QVBoxLayout;
    workoutsTab->setLayout(workoutsLayout);

    QLabel *workoutsLabel = new QLabel("Generate Workouts Based on Desired Schedule", workoutsTab);
    workoutsLayout->addWidget(workoutsLabel);

    QPushButton *generateButton = new QPushButton("Generate Workout Plan", workoutsTab);
    workoutsLayout->addWidget(generateButton);
    connect(generateButton, &QPushButton::clicked, this, &DashboardPage::workouts);


    // Create horizontal layouts for day pairs
    QHBoxLayout *days1And2Layout = new QHBoxLayout;
    QHBoxLayout *days3And4Layout = new QHBoxLayout;
    QHBoxLayout *days5And6Layout = new QHBoxLayout;

    // Create labels for each day
    dayOne = new QLabel("<u><b>Day 1</b></u>", this);
    dayTwo = new QLabel("<u><b>Day 2</b></u>", this);
    dayThree = new QLabel("<u><b>Day 3</b></u>", this);
    dayFour = new QLabel("<u><b>Day 4</b></u>", this);
    dayFive = new QLabel("<u><b>Day 5</b></u>", this);
    daySix = new QLabel("<u><b>Day 6</b></u>", this);

    // Add day labels to their respective layouts
    days1And2Layout->addWidget(dayOne);
    days1And2Layout->addWidget(dayTwo);

    days3And4Layout->addWidget(dayThree);
    days3And4Layout->addWidget(dayFour);

    days5And6Layout->addWidget(dayFive);
    days5And6Layout->addWidget(daySix);

    // Add horizontal layouts to the main vertical layout
    workoutsLayout->addLayout(days1And2Layout);
    workoutsLayout->addLayout(days3And4Layout);
    workoutsLayout->addLayout(days5And6Layout);

    // Add daySeven on its own line
    daySeven = new QLabel("<u><b>Day 7</b></u>", this);
    workoutsLayout->addWidget(daySeven);
    ///////////////END OF WORKOUTS**********************************************************************************************************************************************************
    ///
    ///
    ///
    //////////////DIET PLANNER TAB *********************************************************************************************************************************************************
    QVBoxLayout *dietPlannerLayout = new QVBoxLayout;
    dietPlannerTab->setLayout(dietPlannerLayout);

    QPushButton *generateMealsButton = new QPushButton("Generate Weekly Meals", dietPlannerTab);
    dietPlannerLayout->addWidget(generateMealsButton);
    connect(generateMealsButton, &QPushButton::clicked, this, &DashboardPage::dietPlanner);

    // Create horizontal layouts for day pairs
    QHBoxLayout *mealDays1And2Layout = new QHBoxLayout;
    QHBoxLayout *mealDays3And4Layout = new QHBoxLayout;
    QHBoxLayout *mealDays5And6Layout = new QHBoxLayout;
    QHBoxLayout *mealDay7AndDescriptionLayout = new QHBoxLayout;

    // Create labels for each day
    mealDayOne = new QLabel("<u><b>Day 1</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDayTwo = new QLabel("<u><b>Day 2</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDayThree = new QLabel("<u><b>Day 3</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDayFour = new QLabel("<u><b>Day 4</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDayFive = new QLabel("<u><b>Day 5</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDaySix = new QLabel("<u><b>Day 6</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    mealDaySeven = new QLabel("<u><b>Day 7</b></u><br>Breakfast: <br><br>Lunch: <br><br>Dinner: ", dietPlannerTab);
    dietPlanDescription = new QLabel("<u><b>Diet Description: </b></u>", dietPlannerTab);
    dietPlanDescription->setWordWrap(true);

    // Add mealDay labels to their respective layouts
    mealDays1And2Layout->addWidget(mealDayOne);
    mealDays1And2Layout->addWidget(mealDayTwo);

    mealDays3And4Layout->addWidget(mealDayThree);
    mealDays3And4Layout->addWidget(mealDayFour);

    mealDays5And6Layout->addWidget(mealDayFive);
    mealDays5And6Layout->addWidget(mealDaySix);

    mealDay7AndDescriptionLayout->addWidget(mealDaySeven);
    mealDay7AndDescriptionLayout->addWidget(dietPlanDescription);

    // Add horizontal layouts to the main vertical layout
    dietPlannerLayout->addLayout(mealDays1And2Layout);
    dietPlannerLayout->addLayout(mealDays3And4Layout);
    dietPlannerLayout->addLayout(mealDays5And6Layout);
    dietPlannerLayout->addLayout(mealDay7AndDescriptionLayout);

    // Add daySeven on its own line
    //////////////END OF DIET PLANNER******************************************************************************************************************************************************
    ///
    ///
    ///
    /////////////CALORIE CALCULATOR********************************************************************************************************************************************************

    QVBoxLayout *calorieCalculatorLayout = new QVBoxLayout;

    QLabel *bmrExplanationLabel = new QLabel("BMR Formulas used for calculation:", this);
    QLabel *bmrFormulaEnglishLabel = new QLabel("Women: BMR = 655 + (4.35 x weight in pounds) + (4.7 x height in inches) - (4.7 x age in years)\n"
                                                "Men:   BMR = 665  +  (6.23 x weight in pounds) + (12.7 x height in inches) - (6.8 x age in years)", this);
    QLabel *bmrFormulaMetricLabel = new QLabel("PRESS THIS BUTTON TO CALCULATE YOUR BMR AND DAILY CALORIE INTAKE)", this);

    calorieCalculatorLayout->addWidget(bmrExplanationLabel);
    calorieCalculatorLayout->addWidget(bmrFormulaEnglishLabel);
    calorieCalculatorLayout->addWidget(bmrFormulaMetricLabel);

    QPushButton *calculateBtn = new QPushButton("Calculate", this);
    connect(calculateBtn, &QPushButton::clicked, this, &DashboardPage::calculateCalories);
    calorieCalculatorLayout->addWidget(calculateBtn);

    QLabel *bmrResultLabel = new QLabel("Your Basal Metabolic Rate (BMR) is: ", this);
    bmrValueLabel = new QLabel("0", this); // This label will be updated with the calculation
    QLabel *dailyIntakeResultLabel = new QLabel("Your Daily Calorie Intake is: ", this);
    dailyIntakeValueLabel = new QLabel("0", this); // This label will be updated with the calculation

    calorieCalculatorLayout->addWidget(bmrResultLabel);
    calorieCalculatorLayout->addWidget(bmrValueLabel);
    calorieCalculatorLayout->addWidget(dailyIntakeResultLabel);
    calorieCalculatorLayout->addWidget(dailyIntakeValueLabel);

    calorieCalculatorTab->setLayout(calorieCalculatorLayout);
    ////////////////END OF CALORIE CALCULATOR*****************************************************************************************************************************************
    ////////////////
    ///////////////
    ///
    ///////////////STATS PAGE *******************************************************************************************************************************************************

    QVBoxLayout *statisticsLayout = new QVBoxLayout;
    statisticsTab->setLayout(statisticsLayout);

    // Create widgets for the statistics
    QLabel *statisticsCal = new QLabel("Stats", statisticsTab);
    statisticsCal->setFont(QFont("Arial", 20, QFont::Bold));
    statisticsCal->setAlignment(Qt::AlignCenter);
    statisticsLayout->addWidget(statisticsCal);
    currentUserData.currentWorkoutDay = 1;
    QLabel *statsCalLabel = new QLabel("How many calories have you had today?(Input at the end of each day)", this);
    QLineEdit *statsCalInput = new QLineEdit(statisticsTab);
    statisticsLayout->addWidget(statsCalLabel);
    statisticsLayout->addWidget(statsCalInput);

    // Button to update statistics
    QPushButton *updateButton = new QPushButton("Update Calories", this);
    statisticsLayout->addWidget(updateButton);

    QLabel *resultLabel = new QLabel(this);
    statisticsLayout->addWidget(resultLabel);

    connect(updateButton, &QPushButton::clicked, this, [=]() {
        // Get the entered calories value
        QString caloriesText = statsCalInput->text();
        bool conversionOk;
        int caloriesValue = caloriesText.toInt(&conversionOk);

        if (conversionOk) {
            // Update the calories value
            currentUserData.totalCals += caloriesValue;

            // Display the updated total calories
            resultLabel->setText("Total Calories: " + QString::number(currentUserData.totalCals));

            // Save the total calories to a file
            saveTotalCalories();
            currentUserData.totalCals = 0.0;

            // Clear the input field
            statsCalInput->clear();
        } else {
            resultLabel->setText("Invalid Input");
        }
    });
    // Create a QLabel for workout days
    // Add some spacing to push the combo box to the right

    // Add the QComboBox to the layout with alignment


    QComboBox *workoutComboBox = new QComboBox(this);
    workoutComboBox->addItem("Yes");
    workoutComboBox->addItem("No");
    statisticsLayout->addWidget(new QLabel("Did you work out today?", this));
    statisticsLayout->addWidget(workoutComboBox);

    // Button to update statistics
    QPushButton *updateButton2 = new QPushButton("Update Workout Days", this);
    statisticsLayout->addWidget(updateButton2);

    // Assuming you have a QLabel for displaying the total workout days
    QLabel *totalWorkoutDaysLabel = new QLabel(this);
    statisticsLayout->addWidget(totalWorkoutDaysLabel);
    QLabel *totalWorkoutDaysLabel2 = new QLabel(this);
    statisticsLayout->addWidget(totalWorkoutDaysLabel2);


    // Connect the update button to handle workout tracking
    connect(updateButton2, &QPushButton::clicked, this, [=]() {
        QString workoutStatus = workoutComboBox->currentText();
        if (workoutStatus == "Yes") {
            currentUserData.totalWorkoutDays++;
            // Update the current workout day
            currentUserData.currentWorkoutDay %= 7;
            currentUserData.currentWorkoutDay++;
            // Display the current workout day
            totalWorkoutDaysLabel2->setText("Current Workout Day: " + QString::number(currentUserData.currentWorkoutDay));
            totalWorkoutDaysLabel->setText("Total Workout Days: " + QString::number(currentUserData.totalWorkoutDays) + " Keep up the good work!");
        }
        else if (workoutStatus == "No"){
            currentUserData.currentWorkoutDay %= 7;
            currentUserData.currentWorkoutDay++;
            // Display the current workout day
            totalWorkoutDaysLabel2->setText("Current Workout Day: " + QString::number(currentUserData.currentWorkoutDay));
            totalWorkoutDaysLabel->setText("Total Workout Days: " + QString::number(currentUserData.totalWorkoutDays) + " Keep up the good work!");
        }
    });
    loadTotalCalories();

    comparisonLabel = new QLabel(this);

    QLineEdit *currentWeightInput = new QLineEdit(this);
    statisticsLayout->addWidget(new QLabel("How much do you weigh now?", this));
    statisticsLayout->addWidget(currentWeightInput);

    QPushButton *updateButton3 = new QPushButton("Update Weight", this);
    statisticsLayout->addWidget(updateButton3);

    // Assuming you have a QLabel for displaying the weight change result
    QLabel *weightChangeLabel = new QLabel(this);
    statisticsLayout->addWidget(weightChangeLabel);


    // Connect the update button to handle weight tracking
    connect(updateButton3, &QPushButton::clicked, this, [=]() {
        QString currentWeightText = currentWeightInput->text();
        bool conversionOk;
        double currentWeight = currentWeightText.toDouble(&conversionOk);

        if (conversionOk) {
            // Assuming you have the initial weight stored in a variable named initialWeight
            double weightChange = currentWeight - currentUserData.weight;

            if (weightChange > 0) {
                weightChangeLabel->setText("You've gained " + QString::number(weightChange) + " lbs from where you started!");
            } else if (weightChange < 0) {
                weightChangeLabel->setText("You've lost " + QString::number(-weightChange) + " lbs from where you started!");
            } else {
                weightChangeLabel->setText("Your weight remains unchanged from where you started.");
            }
        } else {
            weightChangeLabel->setText("Invalid Input");
        }
    });


    // Set properties of the QLabel if needed
    comparisonLabel->setText("");  // Set initial text if needed
    comparisonLabel->setAlignment(Qt::AlignCenter);
    statisticsLayout->addWidget(comparisonLabel);
    connect(updateButton, &QPushButton::clicked, this, &DashboardPage::onUpdateButtonClicked);

    /////////////END OF STATS PAGE*******************************************************************************************************************************************************
    ///
    ///
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    // Add tabs to the tab widget
    tabWidget->addTab(profileManagerTab, "Profile Manager");
    tabWidget->addTab(workoutsTab, "Workouts");
    tabWidget->addTab(dietPlannerTab, "Diet Planner");
    tabWidget->addTab(calorieCalculatorTab, "Calorie Calculator");
    tabWidget->addTab(statisticsTab, "Statistics");

    tabWidget->setTabPosition(QTabWidget::South);
    tabWidget->setStyleSheet("QTabWidget::pane { border: 2px solid #555; background-color: #f9f9f9; }");

    // Create a logout button
    QPushButton *logoutButton = new QPushButton("Logout", this);
    connect(logoutButton, &QPushButton::clicked, this, &DashboardPage::goBackToMainPage);
    logoutButton->setStyleSheet("background-color: #f44336; color: white;");

    // Create a layout for the entire dashboard page
    QVBoxLayout *dashboardLayout = new QVBoxLayout;
    dashboardLayout->addWidget(tabWidget);
    dashboardLayout->addWidget(logoutButton);

    QFont commonFont("Arial", 12);
    profileManagerLabel->setFont(commonFont);
    logoutButton->setFont(commonFont);

    // Set the background color
    setStyleSheet("background-color: #f9f9f9;");

    QPixmap appIcon("C:/Users/Dalton/Downloads/TerminalFit/image.png");
    setWindowIcon(appIcon);

    // Set the layout for the dashboard page
    setLayout(dashboardLayout);

    setFixedSize(800, 600);
}

void DashboardPage::submitProfile()
{
    QString username = currentUserData.username;
    double bmr = calculateBMR();
    double calorieCount = adjustCaloriesForGoal();

    sqlite3* db;
    const char* dbPath = "C:/Users/Dalton/Downloads/TerminalFit/Users.db"; // replace with your database path

    if (sqlite3_open(dbPath, &db) == SQLITE_OK) {
        const char* sql;

        sql = "UPDATE Users SET Gender = ?, Age = ?, Height = ?, Weight = ?, Goals = ?, Days = ?, Location = ?, Diet = ?, BMR =?, Calories =? WHERE Username = ?";

        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, genderComboBox->currentText().toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 2, ageInput->text().toInt());
            sqlite3_bind_double(stmt, 3, heightInput->text().toDouble());
            sqlite3_bind_double(stmt, 4, weightInput->text().toDouble());
            sqlite3_bind_text(stmt, 5, goalsComboBox->currentText().toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 6, workoutDaysComboBox->currentText().toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 7, workoutLocationComboBox->currentText().toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 8, dietPreferenceComboBox->currentText().toUtf8().constData(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_double(stmt, 9, bmr);
            sqlite3_bind_double(stmt, 10, calorieCount);
            sqlite3_bind_text(stmt, 11, username.toUtf8().constData(), -1, SQLITE_TRANSIENT);


            if (sqlite3_step(stmt) != SQLITE_DONE) {
                std::cerr << "error saving" << std::endl;
            }

            sqlite3_finalize(stmt);
        } else {
            std::cerr << "query1 failed" << sqlite3_errmsg(db) << std::endl;
        }

        sqlite3_close(db);
    } else {
        std::cerr << "database not found" << std::endl;
    }

    setCurrentUser(username);
    setCurrentUser(username);
    genderComboBox->setEnabled(false);
    ageInput->setEnabled(false);
    heightInput->setEnabled(false);
    weightInput->setEnabled(false);
    goalsComboBox->setEnabled(false);
    workoutDaysComboBox->setEnabled(false);
    workoutLocationComboBox->setEnabled(false);
    dietPreferenceComboBox->setEnabled(false);
    submitBtn->setEnabled(false);
    editBtn->setEnabled(true);
}

///HELPER FUNCTION FOR PROFILE MANAGER
void DashboardPage::editProfile()
{
    // Enable all inputs and the submit button
    goalsComboBox->setEnabled(true);
    ageInput->setEnabled(true);
    heightInput->setEnabled(true);
    weightInput->setEnabled(true);
    workoutDaysComboBox->setEnabled(true);
    workoutLocationComboBox->setEnabled(true);
    dietPreferenceComboBox->setEnabled(true);
    genderComboBox-> setEnabled(true);
    submitBtn->setEnabled(true);
    editBtn->setEnabled(false);
}

///HELPER FUNCTION FOR PROFILE MANAGER
void DashboardPage::setCurrentUser(QString username)
{
    currentUserData.username = username;
    sqlite3* dbu;
    sqlite3_open("C:/Users/Dalton/Downloads/TerminalFit/Users.db", &dbu);
    const char* sql = "SELECT Gender, Age, Height, Weight, Goals, Days, Location, Diet, BMR, Calories FROM Users WHERE Username = ?";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(dbu, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        // Bind the username to the query
        sqlite3_bind_text(stmt, 1, currentUserData.username.toUtf8().constData(), -1, SQLITE_STATIC);

        // Execute the query and fetch the results
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            currentUserData.gender = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
            currentUserData.age = sqlite3_column_int(stmt, 1);
            currentUserData.height = sqlite3_column_double(stmt, 2);
            currentUserData.weight = sqlite3_column_double(stmt, 3);
            currentUserData.goals = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));
            currentUserData.workoutDays = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5)));
            currentUserData.workoutLocation = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 6)));
            currentUserData.dietPreferences = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 7)));
            currentUserData.BMR = sqlite3_column_double(stmt, 8);
            currentUserData.dailyCals = sqlite3_column_int(stmt, 9);
        }

        // Finalize the statement
        sqlite3_finalize(stmt);
    } else {
        std::cerr << "failed query" << std::endl;
    }

    // Close the database
    sqlite3_close(dbu);
}

///HELPER FUNCTION FOR CALORIE CALCULATOR
double DashboardPage::calculateBMR() {
    double bmr = 0.0;
    if (currentUserData.gender == "Female") {
        bmr = 655 + (4.35 * currentUserData.weight) + (4.7 * currentUserData.height) - (4.7 * currentUserData.age);
    } else if (currentUserData.gender == "Male") {
        bmr = 665 + (6.23 * currentUserData.weight) + (12.7 * currentUserData.height) - (6.8 * currentUserData.age);
    }

    return bmr;
}

///HELPER FUNCTION FOR CALORIE CALCULATOR
double DashboardPage::adjustCaloriesForGoal() {
    double calorieCount = currentUserData.BMR;
    if (currentUserData.goals == "Gain weight") {
        calorieCount = currentUserData.BMR + 300;
    } else if (currentUserData.goals == "Lose weight") {
        calorieCount = currentUserData.BMR - 300;
    }

    return calorieCount; // Maintain weight
}

///HELPER FUNCTION FOR CALORIE CALCULATOR
void DashboardPage::calculateCalories() {
    // Retrieve data from input widgets here...
    // For example, assuming you have the input widgets accessible and they are already filled with user input:

    // Calculate BMR and adjust for goals
    currentUserData.BMR = calculateBMR();
    currentUserData.dailyCals = adjustCaloriesForGoal();

    // Update the UI to reflect the new calculations
    updateCalorieCalculatorUI();
}

///HELPER FUNCTION FOR CALORIE CALCULATOR
void DashboardPage::updateCalorieCalculatorUI() {
    // Assuming you have labels to display BMR and daily calorie intake
    bmrValueLabel->setText(QString::number(currentUserData.BMR, 'f', 2)); // Format to 2 decimal places
    dailyIntakeValueLabel->setText(QString::number(currentUserData.dailyCals, 'f', 2));
}

///HELPER FUNCTION FOR WORKOUTS
QString getRandomExerciseForMuscleGroup(sqlite3* db, int muscle_group_id, QString requireEquipment) {
    QString exercise;
    sqlite3_stmt* stmt;

    // Modify the SQL query to include a condition for equipment requirement
    const char* sql;
    if (requireEquipment == "no") {
        // Query to select exercises that do not require equipment

        sql = "SELECT exercise_name FROM exercises "
              "WHERE muscle_id = ? AND equipment_required = 'no' " // Assuming 'equipment_required' is the column name
              "ORDER BY RANDOM() LIMIT 1";
    }
    else {
        // Query to select exercises that require equipment
        sql = "SELECT exercise_name FROM exercises "
              "WHERE muscle_id = ? "
              "ORDER BY RANDOM() LIMIT 1";
    }

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, 0) == SQLITE_OK) {
        sqlite3_bind_int(stmt, 1, muscle_group_id);  // Bind the muscle_group_id to the placeholder

        if (sqlite3_step(stmt) == SQLITE_ROW) {
            exercise = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
        sqlite3_finalize(stmt);
    } else {
        std::cerr << "query2 failed" << std::endl;

    }
    return exercise;
}

///HELPER FUNCTION FOR WORKOUTS
void DashboardPage::workouts()
{
    QString days;
    QString location;
    QString username = currentUserData.username;
    sqlite3* dbu;
    sqlite3_open("C:/Users/Dalton/Downloads/TerminalFit/Users.db", &dbu);
    const char* sql = "SELECT Days, Location FROM Users WHERE Username = ?";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(dbu, sql, -1, &stmt, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(stmt, 1, username.toUtf8().constData(), -1, SQLITE_STATIC);

        if (sqlite3_step(stmt) == SQLITE_ROW) {
            days = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)));
            location = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));
        }

        sqlite3_finalize(stmt);
    } else {
        std::cerr << "query3 failed" << std::endl;

    }

    // Close the database
    sqlite3_close(dbu);
    QString requireEquipment;
    if(currentUserData.workoutLocation == "Home")
    {
        requireEquipment = "no";
    }
    else if(currentUserData.workoutLocation == "Gym")
    {
        requireEquipment = "yes";
    }

    sqlite3* db;
    sqlite3_open("C:/Users/Dalton/Downloads/TerminalFit/Workouts.db", &db); //replace with path on your computer
    //int days;
    if(currentUserData.workoutDays == "6 days")
    {
       dayOne->setText("<u><b>Day</b></u> 1 Push:<br>"+
                            getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" +"<br>" +
                            getRandomExerciseForMuscleGroup(db, 2, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 10, requireEquipment) + " 15 Res x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayTwo->setText("<u><b>Day 2</b></u> Pull:<br>"+
                            getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 5, requireEquipment) + " 8 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 6, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 11, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 13, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayThree->setText("<u><b>Day 3</b></u> Legs:<br>"+
                            getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayFour->setText("<u><b>Day 4</b></u> Push:<br>"+
                            getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 3, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 10, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayFive->setText("<u><b>Day 5</b></u> Pull:<br>"+
                            getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 5, requireEquipment) + " 8 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 6, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 11, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 13, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySix->setText("<u><b>Day 6</b></u> Legs:<br>"+
                            getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySeven->setText("<u><b>Day 7</b></u> Rest");
    }
    else if(currentUserData.workoutDays == "5 days")
    {
       dayOne->setText("<u><b>Day 1</b></u> Push:<br>"+
                           getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 2, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 3, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 10, requireEquipment) + " 15 Res x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayTwo->setText("<u><b>Day 2</b></u> Pull:<br>"+
                           getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 5, requireEquipment) + " 8 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 6, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 11, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 13, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayThree->setText("<u><b>Day 3</b></u> Legs:<br>" +
                           getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayFour->setText("<u><b>Day 4</b></u> Rest<br><br>");
        dayFive->setText("<u><b>Day 5</b></u> Upper Body:<br>" +
                           getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySix->setText("<u><b>Day 6</b></u> Lower Body:<br>"+
                           getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySeven->setText("<u><b>Day 7</b></u> Rest");
    }
    else if(currentUserData.workoutDays == "4 days")
    {
        dayOne->setText("<u><b>Day 1</b></u> Push:<br>"+
                           getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 2, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 3, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 10, requireEquipment) + " 15 Res x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayTwo->setText("<u><b>Day 2</b></u> Pull:<br>"+
                           getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 5, requireEquipment) + " 8 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 6, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 11, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 13, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayThree->setText("<u><b>Day 3</b></u> Legs:<br>"+
                           getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                          getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br>");
        dayFour->setText("<u><b>Day 4</b></u> Rest<br><br>");
        dayFive->setText("<u><b>Day 5</b></u> Full Body:<br>"+
                           getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySix->setText("<u><b>Day 6</b></u> Rest<br><br>");
        daySeven->setText("<u><b>Day 7</b></u> Rest");
    }
    else if(currentUserData.workoutDays == "3 days")
    {
       dayOne->setText("<u><b>Day 1</b></u> Push:<br>"+
                           getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Rep x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 2, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 3, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 10, requireEquipment) + " 15 Res x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayTwo->setText("<u><b>Day 2</b></u> Rest<br><br>");
        dayThree->setText("<u><b>Day 3</b></u> Pull:<br>" +
                           getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 5, requireEquipment) + " 8 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 6, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 11, requireEquipment) + " 12 Reps x 3 Sets" + "<br>" +
                            getRandomExerciseForMuscleGroup(db, 13, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayFour->setText("<u><b>Day 4</b></u> Rest<br><br>");
        dayFive->setText("<u><b>Day 5</b></u> Legs:<br>"+
                           getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 15 Reps x 4 Sets" + "<br>" +
                           getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        daySix->setText("<u><b>Day 6</b></u> Rest<br><br>");
        daySeven->setText("<u><b>Day 7</b></u> Rest<br><br>");

    }
    else if(currentUserData.workoutDays == "2 days")
    {
        dayOne->setText("<u><b>Day 1</b></u> Upper Body:<br>"+
                        getRandomExerciseForMuscleGroup(db, 1, requireEquipment) + " 6 Reps x 3 Sets" + "<br>" +
                        getRandomExerciseForMuscleGroup(db, 4, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                        getRandomExerciseForMuscleGroup(db, 7, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                        getRandomExerciseForMuscleGroup(db, 8, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                        getRandomExerciseForMuscleGroup(db, 9, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                        getRandomExerciseForMuscleGroup(db, 12, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayTwo->setText("<u><b>Day 2</b></u> Rest<br><br>");
        dayThree->setText("<u><b>Day 3</b></u> Rest<br><br>");
        dayFour->setText("<u><b>Day 4</b></u> Lower Body:<br>"+
                         getRandomExerciseForMuscleGroup(db, 15, requireEquipment) + " 8 Reps x 3 Sets" + "<br>" +
                         getRandomExerciseForMuscleGroup(db, 16, requireEquipment) + " 12 Reps x 4 Sets" + "<br>" +
                         getRandomExerciseForMuscleGroup(db, 17, requireEquipment) + " 10 Reps x 3 Sets" + "<br>" +
                         getRandomExerciseForMuscleGroup(db, 18, requireEquipment) + " 15 Reps x 3 Sets" + "<br>" +
                         getRandomExerciseForMuscleGroup(db, 19, requireEquipment) + " 10 Reps x 4 Sets" + "<br>" +
                         getRandomExerciseForMuscleGroup(db, 14, requireEquipment) + " 20 Reps x 3 Sets" + "<br><br>");
        dayFive->setText("<u><b>Day 5</b></u> Rest<br><br>");
        daySix->setText("<u><b>Day 6</b></u> Rest<br><br>");
        daySeven->setText("<u><b>Day 7</b></u> Rest");

    }
}

void DashboardPage::goBackToMainPage()
{
    //Assuming MainWindow is your main page, navigate back to it
    MainWindow *mainWindow = new MainWindow;
    this->hide(); // Hide the sign-in page
    mainWindow->show(); // Show the main page
}

//Helper function for the Diet Planner. Returns a QString of a meal
QString createMealsForDietPlan(sqlite3* data, int diet_plan_id, int bld_id)
{
    QString possibleMeal;
    const char* sql;
    sqlite3_stmt* stmt;

    //If statements determine from which diet plan to query meals from the database for breakfast, lunch, and dinner
    if(diet_plan_id == 0)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }
    else if(diet_plan_id == 1)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 AND diet_plan_id = 1 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 AND diet_plan_id = 1 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 AND diet_plan_id = 1 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }
    else if(diet_plan_id == 2)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 AND diet_plan_id = 2 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 AND diet_plan_id = 2 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 AND diet_plan_id = 2 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }
    else if(diet_plan_id == 3)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 AND diet_plan_id = 3 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 AND diet_plan_id = 3 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 AND diet_plan_id = 3 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }
    else if(diet_plan_id == 4)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }
    else if(diet_plan_id == 6)
    {
        if(bld_id == 1)
        {
            //Query to select only breakfast foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 1 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 2)
        {
            //Query to select only lunch foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 2 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else if(bld_id == 3)
        {
            //Query to select only dinner foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 3 AND diet_plan_id = 5 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
        else
        {
            //Query to select only snack foods
            sql = "SELECT meals_name FROM meals "
                  "WHERE bld_id = 4 AND diet_plan_id = 6 "
                  "ORDER BY RANDOM() LIMIT 1";
        }
    }

    //turns the result of the sql query into a QString that can be returned
    if (sqlite3_prepare_v2(data, sql, -1, &stmt, 0) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, diet_plan_id);
        int stepResult = sqlite3_step(stmt);

        if (stepResult == SQLITE_ROW)
        {
            possibleMeal = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
        else if(stepResult == SQLITE_DONE)
        {
            std::cout << "No more rows." << std:: endl;
        }

        sqlite3_finalize(stmt);
    }
    else
    {
        std::cerr << "query4 failed" << std::endl;
    }

    std::cout << possibleMeal.toStdString() << std::endl;
    return possibleMeal;
}

//Helper function for Diet Planner. Creates a QString of the diet description for the dashboard
QString createDietPlanDescription(sqlite3* data, int diet_plan_id)
{
    QString description;
    const char* sql;
    sqlite3_stmt* stmt;

    if(diet_plan_id == 0)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 5";
    }
    else if(diet_plan_id == 1)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 1";
    }
    else if(diet_plan_id == 2)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 2";
    }
    else if(diet_plan_id == 3)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 3";
    }
    else if(diet_plan_id == 4)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 4";
    }
    else if(diet_plan_id == 6)
    {
        sql = "SELECT diet_plan_description FROM diet_plan "
              "WHERE diet_plan_id = 6";
    }

    //turns the result of the sql query into a QString that can be returned
    if (sqlite3_prepare_v2(data, sql, -1, &stmt, 0) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, diet_plan_id);
        int stepResult = sqlite3_step(stmt);

        if (stepResult == SQLITE_ROW)
        {
            description = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        }
        else if(stepResult == SQLITE_DONE)
        {
            std::cout << "No more rows." << std:: endl;
        }

        sqlite3_finalize(stmt);
    }
    else
    {
        std::cerr << "query5 failed" << std::endl;
    }

    return description;
}

//implements the Diet Planner dashboard page
void DashboardPage::dietPlanner()
{
    QString pref = currentUserData.dietPreferences;
    int diet_plan_id;
    sqlite3* data;
    sqlite3_open("C:/Users/Dalton/Downloads/TerminalFit/DietPlans (1).db", &data); //change to file path on your own computer

    if(pref == "Keto") diet_plan_id = 1;
    else if(pref == "Vegan") diet_plan_id = 2;
    else if(pref == "Gluten-free") diet_plan_id = 3;
    else if(pref == "Intermittent fasting") diet_plan_id = 4;
    else if(pref == "High Protein") diet_plan_id = 6;
    else diet_plan_id = 0;

    //Creates meals for every diet plan except fasting and high protein
    if(pref != "Intermittent fasting" && pref != "High Protein")
    {
        mealDayOne->setText("<u><b>Day 1</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDayTwo->setText("<u><b>Day 2</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDayThree->setText("<u><b>Day 3</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                          "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                          "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDayFour->setText("<u><b>Day 4</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                         "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                         "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDayFive->setText("<u><b>Day 5</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                         "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                         "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDaySix->setText("<u><b>Day 6</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        mealDaySeven->setText("<u><b>Day 7</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                          "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                          "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3));
        dietPlanDescription->setText("<u><b>Diet Description: </b></u>" + createDietPlanDescription(data, diet_plan_id));
    }
    else if(pref == "High Protein")
    {
        //Adds a 'Snacks' label with specific high protein snacks for the High Protein diet plan
        mealDayOne->setText("<u><b>Day 1</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                        "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                            ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDayTwo->setText("<u><b>Day 2</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                        "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                            ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDayThree->setText("<u><b>Day 3</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                          "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                          "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                          "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                              ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDayFour->setText("<u><b>Day 4</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                         "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                         "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                         "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                             ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDayFive->setText("<u><b>Day 5</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                         "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                         "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                         "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                             ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDaySix->setText("<u><b>Day 6</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                        "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                            ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        mealDaySeven->setText("<u><b>Day 7</b></u><br>Breakfast: " + createMealsForDietPlan(data, diet_plan_id, 1) +
                          "<br><br>Lunch: " + createMealsForDietPlan(data, diet_plan_id, 2) +
                          "<br><br>Dinner: " + createMealsForDietPlan(data, diet_plan_id, 3) +
                          "<br>Snacks: " + createMealsForDietPlan(data, diet_plan_id, 4) +
                              ", " + createMealsForDietPlan(data, diet_plan_id, 4));
        dietPlanDescription->setText("<u><b>Diet Description: </b></u>" + createDietPlanDescription(data, diet_plan_id));
    }
    else
    {
        //Gives instructions on how to fast with meals for the Intermittent Fasting diet plan
        mealDayOne->setText("<u><b>Day 1</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDayTwo->setText("<u><b>Day 2</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDayThree->setText("<u><b>Day 3</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDayFour->setText("<u><b>Day 4</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDayFive->setText("<u><b>Day 5</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDaySix->setText("<u><b>Day 6</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        mealDaySeven->setText("<u><b>Day 7</b></u><br>Eat all meals between 12pm - 8pm: <br>" + createMealsForDietPlan(data, diet_plan_id, 1) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 2) +
                        "<br> " + createMealsForDietPlan(data, diet_plan_id, 3) + "<br>Fast for rest of the day.");
        dietPlanDescription->setText("<u><b>Diet Description: </b></u>" + createDietPlanDescription(data, diet_plan_id));
    }
    sqlite3_close(data);
}

void DashboardPage::saveTotalCalories() {
    QString fileName = "totalcalories" + currentUserData.username + ".txt";
    QFile file(fileName);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << currentUserData.totalCals;
        file.close();
    }
}

void DashboardPage::loadTotalCalories() {
    QString fileName = "totalcalories" + currentUserData.username + ".txt";
    QFile file(fileName);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString caloriesText = in.readAll();
        bool conversionOk;
        currentUserData.totalCals = caloriesText.toDouble(&conversionOk);

        if (!conversionOk) {
            // Handle the case where the file does not contain a valid double
            currentUserData.totalCals = 0.0;
        }

        file.close();
    }
}
void DashboardPage::compareDailyToTotalCalories() {
    // Assume you have a variable that represents the daily calories consumed
    // Compare with total calories
    QString comparisonResult;
    if (currentUserData.totalCals > currentUserData.dailyCals) {
        comparisonResult = "You've exceeded your daily calorie goal!";
    } else if (currentUserData.totalCals < currentUserData.dailyCals) {
        comparisonResult = "You're under your daily calorie goal.";
    } else {
        comparisonResult = "You've met your daily calorie goal!";
    }

    // Show a message box with the comparison result
    QMessageBox::information(this, "", comparisonResult);
}
void DashboardPage::onUpdateButtonClicked() {
    compareDailyToTotalCalories();

    // Show a message box with the comparison result
   //QMessageBox::information(this, "", comparisonResult);
}
