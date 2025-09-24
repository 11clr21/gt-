#ifndef QWMAINWIND_H
#define QWMAINWIND_H

#include <QMainWindow>
#include <QString>
#include <QAction>
#include <QLabel>
#include <QProgressBar>
#include <QSpinBox>
#include <QFontComboBox>

namespace Ui {
class QWMainWind;
}

class QWMainWind : public QMainWindow
{
    Q_OBJECT

public:
    explicit QWMainWind(QWidget *parent = nullptr);
    ~QWMainWind();

private slots:
    void on_txtEdit_copyAvailable(bool b);
    void on_actOpen_triggered();
    void on_actFont_triggered();
    void on_actNew_triggered();
    void on_actToolbarLab_triggered(bool checked);
    void on_actFontBold_triggered(bool checked);
    void on_actFontItalic_triggered(bool checked);
    void on_actFontUnder_triggered(bool checked);
    void on_txtEdit_selectionChanged();
    void on_acttool_triggered();
    void on_actToolbarLab_triggered();

    // 新增的字体控制槽函数
    void onFontSizeChanged(int size);
    void onFontFamilyChanged(const QFont &font);

private:
    Ui::QWMainWind *ui;
    QString fCurFileName;        // 当前文件名
    QLabel *fLabCurFile;         // 状态栏显示当前文件的标签
    QAction *acttool;            // 工具按钮动作
    QSpinBox *spinFontSize;      // 字体大小选择框
    QFontComboBox *comboFont;    // 字体样式选择框
    QProgressBar *progressBar1;  // 状态栏字体大小进度条

    void updateCurFile(QString aFile);  // 更新当前文件显示
    void iniUI();                      // 初始化UI
    void iniSignalSlots();             // 初始化信号与槽连接
};

#endif // QWMAINWIND_H
