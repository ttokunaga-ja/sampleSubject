# saExperiment2 (Sanitized Public Version)

このリポジトリは、Sample Lecxture の実験レポート作成プロジェクトを再現するための公開版です。

公開版では、個人情報・所属情報・機微な識別情報・著作権上の懸念がある資料をサニタイズしています。

## 主な方針
- report/: 体裁を維持しつつ個人情報をプレースホルダ置換
- resume/: 元資料（Sample Lecxture 配布物）を削除し、ダミー資料へ差し替え
- expResult/: 実験ログの再現性を残しつつ識別子を一般化
- week6 pcapng: 生キャプチャは除外

## PDFについて
report/report1.pdf, report/report2.pdf は公開版ソースから再生成する想定です。

## Build
```bash
./build.sh
```

## 利用上の注意
本リポジトリは**サニタイズ済みの学習目的サンプル**です。  
レポート内容を無断で課題提出へ流用することを禁じます。
