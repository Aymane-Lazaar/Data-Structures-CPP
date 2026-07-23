#pragma once

#include <iostream>
#include "../DS/clsMyQueueArr.h"

using namespace std;

template <class T>
class clsMyStackArr : public clsMyQueueArr<T>
{

public:
    void push(T Item)
    {
        // clsMyQueue<T>::InsertAtFront(Item);
        clsMyQueueArr<T>::_MyList.InsertAtBeginning(Item);

        /* Why this dosent work InsertAtFront(Item);
        هذا من أكثر الأشياء التي تربك في الـ Templates في C++.

            لنشرحها خطوة بخطوة.

            ---

            ## أولاً: ما الذي يحدث عندما تكتب؟

            ```cpp
            InsertAtFront(Item);
            ```

            أنت تتوقع أن المترجم يقول:

            > "لا توجد الدالة في `clsMyStack`، سأبحث عنها في `clsMyQueue`."

            لكن هذا **لا يحدث** في حالتك.

            لماذا؟

            لأن:

            ```cpp
            template <class T>
            class clsMyStack : public clsMyQueue<T>
            ```

            الكلاس الأب هو:

            ```cpp
            clsMyQueue<T>
            ```

            ولاحظ أنه يحتوي على `T`.

            أي أنه **Dependent Base Class** (كلاس أب يعتمد على نوع الـ Template).

            ---

            ## ماذا يفعل المترجم؟

            عندما يبدأ بقراءة هذا الكود:

            ```cpp
            template <class T>
            class clsMyStack : public clsMyQueue<T>
            {
            public:
                void push(T Item)
                {
                    InsertAtFront(Item);
                }
            };
            ```

            في هذه اللحظة **المترجم لا يعرف بعد ما هو `T`**.

            قد يصبح:

            ```cpp
            clsMyStack<int>
            ```

            أو

            ```cpp
            clsMyStack<string>
            ```

            أو أي نوع آخر.

            لذلك أثناء التحليل الأول للكود (**First Phase of Template Compilation**) لا يبحث داخل الأب الذي يعتمد على `T`.

            فيقول:

            > "داخل `clsMyStack` لا أرى أي دالة اسمها `InsertAtFront`."

            فتظهر رسالة الخطأ.

            ---

            # لماذا هذا يعمل؟

            ```cpp
            clsMyQueue<T>::InsertAtFront(Item);
            ```

            لأنك قلت له صراحة:

            > الدالة موجودة داخل `clsMyQueue<T>`.

            لم يعد يحتاج إلى البحث.

            ---

            # ولماذا هذا أيضاً يعمل؟

            ```cpp
            this->InsertAtFront(Item);
            ```

            هنا `this` هو مؤشر يشير إلى الكائن الحالي.

            أي أنه يعادل تقريباً:

            ```cpp
            clsMyStack<T>* this;
            ```

            عندما يرى المترجم:

            ```cpp
            this->InsertAtFront(Item);
            ```

            يفهم أنك تقصد:

            > "ابحث عن `InsertAtFront` داخل الكائن الحالي عند إنشاء الـ Template."

            ولأن الكائن الحالي يرث من:

            ```cpp
            clsMyQueue<T>
            ```

            فعند إنشاء:

            ```cpp
            clsMyStack<int>
            ```

            يصبح:

            ```cpp
            clsMyQueue<int>
            ```

            فيجد الدالة:

            ```cpp
            void InsertAtFront(T Value)
            ```

            ويعمل البرنامج.

            ---

            # لماذا لا يبحث تلقائياً داخل الأب؟

            هذه قاعدة في C++ اسمها **Two-Phase Name Lookup**.

            أي أن المترجم يمر بمرحلتين:

            ### المرحلة الأولى

            يحلل الكود قبل معرفة `T`.

            في هذه المرحلة **لا يبحث داخل الـ Dependent Base Classes**.

            ---

            ### المرحلة الثانية

            بعد أن يعرف:

            ```cpp
            T = int
            ```

            أو

            ```cpp
            T = string
            ```

            يبدأ بالبحث داخل الأب.

            لكن لكي يفعل ذلك يجب أن تعطيه إشارة، مثل:

            ```cpp
            this->InsertAtFront(Item);
            ```

            أو

            ```cpp
            clsMyQueue<T>::InsertAtFront(Item);
            ```

            ---

            # مثال بسيط

            تخيل أن لديك:

            ```cpp
            class A
            {
            public:
                void Print()
                {
                }
            };

            class B : public A
            {
            public:
                void Test()
                {
                    Print();   // ✅ يعمل
                }
            };
            ```

            هنا يعمل لأن `A` **ليس Template**.

            أما إذا كان:

            ```cpp
            template<class T>
            class A
            {
            public:
                void Print()
                {
                }
            };

            template<class T>
            class B : public A<T>
            {
            public:
                void Test()
                {
                    Print();   // ❌ خطأ
                }
            };
            ```

            فهنا `A<T>` يعتمد على `T`، لذلك لا يبحث المترجم داخله تلقائياً.

            الحل:

            ```cpp
            this->Print();              // ✅
            ```

            أو

            ```cpp
            A<T>::Print();              // ✅
            ```

            ---

            ## القاعدة التي احفظها

            إذا ورثت من **كلاس Template** مثل:

            ```cpp
            class Derived : public Base<T>
            ```

            فأي دالة من `Base<T>` يجب استدعاؤها بأحد الشكلين:

            ```cpp
            this->Function();
            ```

            أو

            ```cpp
            Base<T>::Function();
            ```

            أما كتابة:

            ```cpp
            Function();
            ```

            فلن تعمل لأن المترجم لا يبحث داخل **Dependent Base Class** أثناء المرحلة الأولى من ترجمة الـ Template.

        */
    }

    T Top()
    {
        return clsMyQueueArr<T>::front();
    }

    T Bottom()
    {
        return clsMyQueueArr<T>::back();
    }
};
