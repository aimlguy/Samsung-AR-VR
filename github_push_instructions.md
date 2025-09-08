# Instructions for Pushing to GitHub

Follow these steps to push your code to a new GitHub repository:

1. **Create a new repository on GitHub**:
   - Go to https://github.com/new
   - Name it "samsung-ar-vr"
   - Don't initialize with a README, .gitignore, or license
   - Click "Create repository"

2. **Add the GitHub repository as a remote**:
   ```
   git remote add origin https://github.com/YOUR_USERNAME/samsung-ar-vr.git
   ```
   Replace `YOUR_USERNAME` with your GitHub username.

3. **Push your code to GitHub**:
   ```
   git push -u origin master
   ```
   This pushes the main branch.

4. **Push the 4th_overlay branch**:
   ```
   git push -u origin 4th_overlay
   ```

5. **Creating a Pull Request (optional)**:
   - Go to your GitHub repository
   - Click on "Pull requests" tab
   - Click "New pull request"
   - Select "4th_overlay" as the compare branch and "master" as the base branch
   - Click "Create pull request"
   - Add a title and description
   - Click "Create pull request"

You now have a GitHub repository with your code in both the master branch and a separate 4th_overlay branch.
