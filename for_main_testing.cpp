int main() {
    ItemDLL lostList("Lost");
    ItemDLL foundList("Found");

    Student stu1("S001", "Dara Sok", "012-345-678");
    Student stu2("S002", "Bopha Chan", "098-765-432");

    // Pre-load sample items (showUpdate = false so it goes straight to the menu)
    lostList.addItem("iPhone 13", "Library", "2026-12-15", "Electronics", "Apple", "Black", "Cracked screen", "Glass", "N/A", stu1, false);
    lostList.addItem("Water Bottle", "Canteen", "2026-12-16", "Others", "N/A", "Blue", "Stickers on side", "Plastic", "N/A", stu2, false);

    foundList.addItem("Black Headset", "Library", "2026-12-05", "Electronics", "Sony", "Black", "Bluetooth", "Plastic", "N/A", stu2, false);
    foundList.addItem("Blue Hoodie", "Room 201", "2026-12-16", "Clothing", "Uniqlo", "Navy", "Zip-up", "Cotton", "N/A", stu1, false);

    // Open your Staff Category Management menu
    lostList.manageItemsByCategory(foundList);

    return 0;
}
