# 計算機イプシロンと数値微分（C）

## 概要

このディレクトリでは、浮動小数点数の計算機イプシロンと、数値微分における刻み幅 `h`・丸め誤差の関係を試します。

- `check_epsilon.c`: `float` と `double` の計算機イプシロンを実測し、`FLT_EPSILON` / `DBL_EPSILON` と比較します。
- `numerical_derivative_sin.c`: `x = 1` で `sin(x)` と `f(x)=x` を前進差分し、`float` と `double` の絶対誤差を表示します。`--csv` を指定するとCSV形式で出力します。
- `plot_numerical_derivative.gnuplot`: CSVから対数軸のSVGグラフを作るgnuplotスクリプトです。
- `Makefile`: ビルド、CSV生成、グラフ生成、生成物の削除を行います。

## 使い方

```sh
# 2つの実行ファイルをビルド
make

# 計算機イプシロンを確認
./epsilon

# 数値微分の誤差を表で確認
./numerical_derivative_sin

# CSVとSVGグラフを生成
make plot

# ビルド生成物とグラフを削除
make clean
```

`make plot` は `numerical_derivative_sin.csv` と `numerical_derivative_sin.svg` を生成します。SVGはブラウザーなどで開いてください。CSVだけ必要な場合は `make data` を実行します。

## 実験内容

`x = 1` で前進差分を使い、2つの関数を比較します。

- `sin(x)`: 正確な微分値は `cos(1)`。有限の `h` による近似誤差と丸め誤差の両方が現れます。
- `f(x) = x`: 正確な微分値は `1`。数学上はどの `h` でも前進差分が `1` になるため、計算結果の誤差は主に浮動小数点の丸めによるものです。
- それぞれを `float` と `double` で計算し、同じグラフで比較します。`float` は `double` より早い段階で丸め誤差の影響が大きくなります。

どちらも前進差分 `(f(x + h) - f(x)) / h` で計算します。グラフは絶対誤差を対数軸で比較します。誤差が厳密に `0` の点は対数軸には表示されません。

## 必要なツール

- GCC（Cコンパイラー）
- GNU Make
- gnuplot（`make plot` に必要）

Cプログラムは数学関数を使うため、Makefileで `-lm` を指定しています。グラフ生成にはgnuplotを使い、Pythonは必要ありません。

## 確認した環境

確認日: 2026-12-03

| 項目 | バージョン・情報 |
| --- | --- |
| OS | Ubuntu 24.04.5 LTS（WSL2、x86_64） |
| Linuxカーネル | 6.18.58.1-microsoft-standard-WSL2 |
| GCC | 13.3.0 (`13.3.0-6ubuntu2~24.04.1`) |
| GNU Make | 4.3 |
| gnuplot | 6.0 patchlevel 0 |

環境を更新したときは、次のコマンドでバージョンを確認し、この表も更新してください。

```sh
gcc --version
make --version
gnuplot --version
```
