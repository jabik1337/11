#pragma once

#include <fstream>
#include <vector>
#include <string>

namespace Project15 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	private:
		// Масив для збереження чисел, зчитаних із файлу
		System::Collections::Generic::List<int>^ numbers = gcnew System::Collections::Generic::List<int>();
		long long product = 0; // Змінна для збереження результату обчислення
		bool isCalculated = false;

	public:
		MyForm(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::Button^ button1; // Читати з файла
	private: System::Windows::Forms::Button^ button2; // Обчислити
	private: System::Windows::Forms::Button^ button3; // Записати у файл
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;

	private:
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->listBox1 = (gcnew System::Windows::Forms::TextBox())->Parent == nullptr ? gcnew System::Windows::Forms::ListBox() : nullptr;
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->button3 = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->SuspendLayout();
			// 
			// listBox1
			// 
			this->listBox1->FormattingEnabled = true;
			this->listBox1->ItemHeight = 16;
			this->listBox1->Location = System::Drawing::Point(30, 40);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(200, 244);
			this->listBox1->TabIndex = 0;
			// 
			// button1 (Читати з файла дані)
			// 
			this->button1->Location = System::Drawing::Point(50, 300);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(150, 45);
			this->button1->TabIndex = 1;
			this->button1->Text = L"Читати з файла дані";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// button2 (Обчислити)
			// 
			this->button2->Location = System::Drawing::Point(300, 40);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(120, 35);
			this->button2->TabIndex = 2;
			this->button2->Text = L"Обчисли";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &MyForm::button2_Click);
			// 
			// label1 (Заголовок результату)
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(280, 100);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(160, 17);
			this->label1->Text = L"Добуток чисел кратних 5:";
			// 
			// label2 (Значення добутку)
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->label2->Location = System::Drawing::Point(340, 130);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(16, 20);
			this->label2->Text = L"-";
			// 
			// button3 (записати у файл)
			// 
			this->button3->Location = System::Drawing::Point(280, 200);
			this->button3->Name = L"button3";
			this->button3->Size = System::Drawing::Size(160, 40);
			this->button3->TabIndex = 3;
			this->button3->Text = L"записати у файл";
			this->button3->UseVisualStyleBackColor = true;
			this->button3->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(500, 380);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->listBox1);
			this->Name = L"MyForm";
			this->Text = L"Обробка файлів";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// 1. КНОПКА: Читати з файла дані
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ fileName = "numbers.txt";
		listBox1->Items->Clear();
		numbers->Clear();
		isCalculated = false;
		label2->Text = "-";

		if (!File::Exists(fileName)) {
			// Якщо файлу немає, створюємо його з тестовими числами
			StreamWriter^ sw = gcnew StreamWriter(fileName);
			sw->WriteLine("2\n5\n10\n3\n15\n7\n20\n8\n25\n12"); // Приклад чисел (серед них кратні 5: 5, 10, 15, 20, 25)
			sw->Close();
		}

		try {
			StreamReader^ sr = gcnew StreamReader(fileName);
			String^ line;
			while ((line = sr->ReadLine()) != nullptr) {
				line = line->Trim();
				if (!String::IsNullOrEmpty(line)) {
					int num = Convert::ToInt32(line);
					numbers->Add(num);
					listBox1->Items->Add(num);
				}
			}
			sr->Close();
			MessageBox::Show("Дані успішно зчитано з файлу numbers.txt!");
		}
		catch (...) {
			MessageBox::Show("Помилка при читанні файлу!");
		}
	}

		   // 2. КНОПКА: Обчислити добуток чисел кратних 5
	private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
		if (numbers->Count == 0) {
			MessageBox::Show("Спочатку зчитайте дані з файлу!");
			return;
		}

		product = 1;
		bool hasMultiplesOfFive = false;

		for (int i = 0; i < numbers->Count; i++) {
			// Перевірка умови подільності на 5 (завдання 10)
			if (numbers[i] % 5 == 0) {
				product *= numbers[i];
				hasMultiplesOfFive = true;
			}
		}

		if (hasMultiplesOfFive) {
			label2->Text = product.ToString();
			isCalculated = true;
		}
		else {
			product = 0;
			label2->Text = "Немає кратних 5";
			isCalculated = true;
		}
	}

		   // 3. КНОПКА: записати у файл
	private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!isCalculated) {
			MessageBox::Show("Спочатку виконайте обчислення!");
			return;
		}

		try {
			String^ outFileName = "output.txt";
			StreamWriter^ sw = gcnew StreamWriter(outFileName);

			sw->WriteLine("Числа, кратні 5, та їх добуток:");
			sw->WriteLine("---------------------------------");

			for (int i = 0; i < numbers->Count; i++) {
				if (numbers[i] % 5 == 0) {
					sw->WriteLine(numbers[i]);
				}
			}

			sw->WriteLine("---------------------------------");
			sw->WriteLine("Добуток: " + product.ToString());
			sw->Close();

			MessageBox::Show("Числа, кратні 5, та їх добуток було записано у файл output.txt");
		}
		catch (...) {
			MessageBox::Show("Помилка запису у файл!");
		}
	}
	};
}