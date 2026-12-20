export function isValidBlobPath(pathname: string): boolean {
    return /^uploads\/[1-9][0-9]*\/[0-9a-f-]{36}\.(png|jpg|webp)$/.test(
        pathname
    );
}
