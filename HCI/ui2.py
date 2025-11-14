import streamlit as st
import pandas as pd
import matplotlib.pyplot as plt
from datetime import date

st.set_page_config(page_title="Expense Tracker", layout="wide")

# ---------------------- SIDEBAR NAVIGATION ----------------------
page = st.sidebar.radio(
    "📂 Select Page",
    ["💰 Expense Tracker", "📝 Add Notes", "🎓 Budget Balancing Videos"]
)

# ---------------------- SESSION STORAGE ----------------------
if "data" not in st.session_state:
    st.session_state.data = []  # each item = {name, amount, category, date}

if "notes" not in st.session_state:
    st.session_state.notes = []  # each item = {title, content, date}


# ====================== PAGE 1: EXPENSE TRACKER ======================
if page == "💰 Expense Tracker":
    st.title("💰 Expense Tracker")

    with st.form("add_expense"):
        name = st.text_input("Expense Name")
        amount = st.number_input("Amount (₹)", min_value=0.0, step=10.0)
        category = st.selectbox("Category", ["Food", "Travel", "Shopping", "Rent", "Other"])
        exp_date = st.date_input("Date", value=date.today())

        if st.form_submit_button("Add"):
            st.session_state.data.append({
                "Expense": name,
                "Amount (₹)": amount,
                "Category": category,
                "Date": exp_date
            })
            st.success("✅ Expense Added!")
            st.rerun()

    if st.session_state.data:
        df = pd.DataFrame(st.session_state.data)
        st.dataframe(df, width='stretch')

        total = df["Amount (₹)"].sum()
        st.write(f"### 💵 Total Expense: ₹ {total}")

        fig, ax = plt.subplots()
        df.groupby("Category")["Amount (₹)"].sum().plot(kind="pie", ax=ax)
        st.pyplot(fig)

        idx = st.number_input("Enter row index to delete:", min_value=0, max_value=len(df)-1, step=1)
        if st.button("Delete Selected"):
            st.session_state.data.pop(idx)
            st.success("🗑️ Deleted Successfully!")
            st.rerun()

        if st.button("Clear All Expenses"):
            st.session_state.data.clear()
            st.success("All expenses cleared!")
            st.rerun()


# ====================== PAGE 2: ADD NOTES ======================
elif page == "📝 Add Notes":
    st.title("📝 Add Notes")

    with st.form("add_note"):
        note_title = st.text_input("Title")
        note_content = st.text_area("Write your note here...")
        note_date = date.today()

        if st.form_submit_button("Save Note"):
            st.session_state.notes.append({
                "Title": note_title,
                "Content": note_content,
                "Date": note_date
            })
            st.success("📝 Note Saved!")
            st.rerun()

    if st.session_state.notes:
        st.subheader("📚 Saved Notes")

        for i, note in enumerate(st.session_state.notes):
            st.write(f"### {i}. {note['Title']} ({note['Date']})")
            st.write(note["Content"])
            st.write("---")

        note_idx = st.number_input("Enter note index to delete:", min_value=0, max_value=len(st.session_state.notes)-1, step=1)
        if st.button("Delete Note"):
            st.session_state.notes.pop(note_idx)
            st.success("🗑️ Note Deleted!")
            st.rerun()

        if st.button("Clear All Notes"):
            st.session_state.notes.clear()
            st.success("All notes cleared!")
            st.rerun()


# ====================== PAGE 3: STATIC YOUTUBE VIDEOS ======================
elif page == "🎓 Budget Balancing Videos":
    st.title("🎓 Learn Budget Balancing")

    st.write("""
    💡 Here are some helpful videos to understand how to manage your money, 
    save better, and balance your budget effectively.
    """)

    # ---- Video 1 ----
    st.subheader("Chapter 1")
    st.write("### 🪙 1. How to Make a Budget and Stick to It")
    st.video("https://www.youtube.com/watch?v=mLso2nKIDic")

    # ---- Video 2 ----
    st.write("### 💼 2. 50/30/20 Rule of Budgeting Explained")
    st.video("https://www.youtube.com/watch?v=t9xYudtDq_Q")

    # ---- Video 3 ----
    st.subheader("Chapter 2")
    st.write("### 📊 3. How to Track Expenses Efficiently")
    st.video("https://www.youtube.com/watch?v=4_ly6s9W0Xg")

    # ---- Video 4 ----
    st.write("### 💳 4. Managing Debt and Savings Together")
    st.video("https://www.youtube.com/watch?v=2JvQJPmVwJ4")

    st.write("---")
    st.info("💬 Watch these videos to improve your financial management and apply these strategies in your daily expenses.")
