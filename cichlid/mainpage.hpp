

simul/クラスに共通のメソッド


GeneticElementクラスオブジェクトの識別方法


/** \mainpage

\section what_is_it What is the Cichlid?

*/

/** \page usage Usage

\section install インストール

\section compiling コンパイル方法

\section class クラス構成の概略

クラス群は大きく以下のように分類される。

 \li \c 遺伝オブジェクトクラス 遺伝因子(GeneticElement), 個体、集団、および家系クラスからなる。
 \li \c 遺伝オブジェクトファクトりークラス 遺伝オブジェクトの生成を行う、いわゆるファクトりークラス。
 \li \c 一般ユーティリティークラス 型変換、行列計算、数値計算等、いろいろな場面で使われる汎用ユーティリティー。
 \li \c XMLユーティリティークラス XML形式の出力データのパースおよびデータアクセスを行う。

\subsection genetic_object_class 遺伝オブジェクトクラス


遺伝オブジェクトクラスが共通に持っているメソッド一覧

 \li \c asXML(void) オブジェクトの状態をXML形式の文字列(string型)で返す。
 \li \c clear(void) オブジェクトをメモリ上から消去する。
 \li \c copy(void)  オブジェクトをdeep copyし、新しく作られたオブジェクトへのポインタを返す。
 \li \c getID(void) オブジェクトの識別子(string型)を返す。
 \li \c getIndex(void) オブジェクトを識別するインデックス(index_type型；数値)を返す。

\subsection 

\section construct オブジェクトの生成法

\section output データ出力の方法

\section data_access メソッドを介したデータへのアクセス方法

\subsection identify_objects オブジェクトの識別方法
chromosome
  chromosomeは、染色体番号とその由来によって識別される。

locus
  locusはオブジェクトではない。chromosomeとchromosome上の位置が決まれ
  ば特定できる。

gene
  geneオブジェクトは、遺伝子名で特定される。オブジェクト自体はgene
  indexを持つ。gene indexとgene identifierとの間の対応は対応表を使って
  おこなわれる。

allele
  alleleは、geneオブジェクトの属性と考える。allele indexを使って識別す
  る。allele indexとallele IDとの間の対応は対応表を使っておこなわれる。

\section glossary 用語集

*/
