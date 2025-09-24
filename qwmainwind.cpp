#include "qwmainwind.h"
#include "ui_qwmainwind.h"

#include    <QFile>
#include    <QFileDialog>
#include    <QTextStream>
#include    <QFontDialog>
#include    <QCoreApplication>
#include    <QTextCharFormat>
#include    <QVBoxLayout>
#include    <QIcon>
#include    <QFontComboBox>
#include    <QSpinBox>
#include    <QLabel>


void QWMainWind::updateCurFile(QString aFile)
{//更新当前文件名，并更新状态栏提示
    fCurFileName = aFile;
    fLabCurFile->setText("当前文件：" + fCurFileName);
}

void QWMainWind::iniUI()
{
    //状态栏
    fLabCurFile = new QLabel;  //用于显示当前文件名的标签
    fLabCurFile->setMinimumWidth(150);
    fLabCurFile->setText("当前文件：");
    ui->statusBar->addWidget(fLabCurFile);//添加到状态栏

    // 添加字体大小进度条到状态栏
    progressBar1 = new QProgressBar;
    progressBar1->setMaximumWidth(100);
    progressBar1->setMinimum(6);
    progressBar1->setMaximum(36);
    ui->statusBar->addWidget(progressBar1);

    // 工具栏添加字体控制组件
    // 字体大小选择
    ui->mainToolBar->addWidget(new QLabel(" 字体大小: "));
    spinFontSize = new QSpinBox;
    spinFontSize->setMinimum(6);
    spinFontSize->setMaximum(36);
    spinFontSize->setValue(12); // 默认字体大小
    ui->mainToolBar->addWidget(spinFontSize);

    // 字体样式选择
    ui->mainToolBar->addSeparator();
    ui->mainToolBar->addWidget(new QLabel(" 字体: "));
    comboFont = new QFontComboBox;
    ui->mainToolBar->addWidget(comboFont);

    // 工具栏添加分隔符
    ui->mainToolBar->addSeparator();

    // 工具栏添加acttool按钮（带图标）
    acttool = new QAction(this);
    // 设置图标（使用Qt内置图标示例，也可以替换为自定义图标）
    acttool->setIcon(QIcon::fromTheme("tools", QIcon(":/images/images/tools-fill.bmp")));
    acttool->setText("工具");
    acttool->setToolTip("打开工具对话框");  // 鼠标悬停提示
    acttool->setStatusTip("打开工具对话框");  // 状态栏提示
    ui->mainToolBar->addAction(acttool);      // 添加到工具栏

    // 为其他动作添加图标
    ui->actNew->setIcon(QIcon::fromTheme("document-new", QIcon(":/images/images/new2.bmp")));
    ui->actOpen->setIcon(QIcon::fromTheme("document-open", QIcon(":/images/images/open3.bmp")));
    ui->actFont->setIcon(QIcon::fromTheme("preferences-desktop-font", QIcon(":/icons/font.png")));
    ui->actCut->setIcon(QIcon::fromTheme("edit-cut", QIcon(":/icons/cut.png")));
    ui->actCopy->setIcon(QIcon::fromTheme("edit-copy", QIcon(":/icons/copy.png")));
    ui->actPaste->setIcon(QIcon::fromTheme("edit-paste", QIcon(":/images/images/paste.bmp")));

    setCentralWidget(ui->txtEdit); //将txtEdit设置为中心组件
}

void QWMainWind::iniSignalSlots()
{
    // 连接acttool按钮的点击信号到对应的槽函数
    connect(acttool, SIGNAL(triggered()), this, SLOT(on_acttool_triggered()));

    // 连接字体大小和字体样式的信号槽
    connect(spinFontSize, SIGNAL(valueChanged(int)),
            this, SLOT(onFontSizeChanged(int)));
    connect(comboFont, SIGNAL(currentFontChanged(const QFont &)),
            this, SLOT(onFontFamilyChanged(const QFont &)));
}

QWMainWind::QWMainWind(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::QWMainWind),
    fLabCurFile(nullptr),
    acttool(nullptr),
    spinFontSize(nullptr),
    comboFont(nullptr),
    progressBar1(nullptr)
{
    ui->setupUi(this);
    iniUI();           // 初始化UI
    iniSignalSlots();  // 连接信号与槽

    // 初始化字体设置
    progressBar1->setValue(spinFontSize->value());
}

QWMainWind::~QWMainWind()
{
    delete ui;
    delete fLabCurFile;
    delete acttool;
    delete spinFontSize;
    delete comboFont;
    delete progressBar1;
}

void QWMainWind::on_txtEdit_copyAvailable(bool b)
{//更新剪切、复制、粘贴按钮状态
    ui->actCut->setEnabled(b);
    ui->actCopy->setEnabled(b);
    ui->actPaste->setEnabled(ui->txtEdit->canPaste());
}

void QWMainWind::on_actOpen_triggered()
{//打开文件
    QString curPath = QCoreApplication::applicationDirPath();
    QString aFileName = QFileDialog::getOpenFileName(this, tr("打开文件"), curPath,
                                                     "C++程序文件(*.cpp);;H头文件(*.h);;文本文件(*.txt);;所有文件(*.*)");

    if (!aFileName.isEmpty())
    {
        QFile aFile(aFileName);
        if (aFile.open(QIODevice::ReadWrite | QIODevice::Text))
        {
            QTextStream aStream(&aFile);
            while (!aStream.atEnd())
                ui->txtEdit->append(aStream.readLine());
            updateCurFile(aFileName);
        }
        aFile.close();
    }
}

void QWMainWind::on_actFont_triggered()
{//字体设置对话框
    bool ok;
    QFont font = QFontDialog::getFont(&ok, ui->txtEdit->font(), this, "选择字体");
    if (ok)
    {
        ui->txtEdit->setFont(font);
        spinFontSize->setValue(font.pointSize());
        comboFont->setCurrentFont(font);
    }
}

void QWMainWind::on_actNew_triggered()
{//新建文件
    ui->txtEdit->clear();
    updateCurFile("");
}

void QWMainWind::on_actToolbarLab_triggered(bool checked)
{//工具栏显示样式切换
    if (checked)
        ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    else
        ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
}

void QWMainWind::on_actFontBold_triggered(bool checked)
{//粗体设置
    QTextCharFormat fmt = ui->txtEdit->currentCharFormat();
    fmt.setFontWeight(checked ? QFont::Bold : QFont::Normal);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

void QWMainWind::on_actFontItalic_triggered(bool checked)
{//斜体设置
    QTextCharFormat fmt = ui->txtEdit->currentCharFormat();
    fmt.setFontItalic(checked);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

void QWMainWind::on_actFontUnder_triggered(bool checked)
{//下划线设置
    QTextCharFormat fmt = ui->txtEdit->currentCharFormat();
    fmt.setFontUnderline(checked);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}

void QWMainWind::on_txtEdit_selectionChanged()
{//更新字体格式按钮状态
    QTextCharFormat fmt = ui->txtEdit->currentCharFormat();
    ui->actFontItalic->setChecked(fmt.fontItalic());
    ui->actFontBold->setChecked(fmt.font().bold());
    ui->actFontUnder->setChecked(fmt.fontUnderline());

    // 更新字体大小和字体选择控件
    spinFontSize->setValue(fmt.fontPointSize());
    comboFont->setCurrentFont(fmt.font());
}

void QWMainWind::on_acttool_triggered()
{//工具按钮对应的对话框
    QDialog *toolDialog = new QDialog(this);
    toolDialog->setWindowTitle("工具对话框");
    toolDialog->setFixedSize(300, 200);

    QVBoxLayout *layout = new QVBoxLayout(toolDialog);
    // 使用不同的变量名定义两个标签
    QLabel *label1 = new QLabel("学号：2023414290403", toolDialog);
    QLabel *label2 = new QLabel("姓名：陈铃如", toolDialog);

    // 设置标签居中对齐
    label1->setAlignment(Qt::AlignCenter);
    label2->setAlignment(Qt::AlignCenter);

    // 将两个标签都添加到布局中
    layout->addWidget(label1);
    layout->addWidget(label2);

    toolDialog->setLayout(layout);
    toolDialog->exec();  // 模态显示对话框
    delete toolDialog;   // 对话框关闭后释放内存
}

void QWMainWind::on_actToolbarLab_triggered()
{//工具栏显示样式切换的重载实现
    bool checked = ui->actToolbarLab->isChecked();
    ui->mainToolBar->setToolButtonStyle(checked ?
                                            Qt::ToolButtonTextUnderIcon : Qt::ToolButtonIconOnly);
}

// 字体大小改变槽函数
void QWMainWind::onFontSizeChanged(int size)
{
    QTextCharFormat fmt;
    fmt.setFontPointSize(size);
    ui->txtEdit->mergeCurrentCharFormat(fmt);
    progressBar1->setValue(size);
}

// 字体样式改变槽函数
void QWMainWind::onFontFamilyChanged(const QFont &font)
{
    QTextCharFormat fmt;
    fmt.setFontFamily(font.family());
    ui->txtEdit->mergeCurrentCharFormat(fmt);
}
