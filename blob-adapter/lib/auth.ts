import { timingSafeEqual } from "node:crypto";

export function isAuthorized(request: Request): boolean {
    const secret = process.env.NEO_BLOB_ADAPTER_SECRET;

    if (!secret) {
        return false;
    }

    const authorization = request.headers.get("authorization");

    if (!authorization?.startsWith("Bearer ")) {
        return false;
    }

    const supplied = authorization.slice(7);

    const expectedBuffer = Buffer.from(secret);
    const suppliedBuffer = Buffer.from(supplied);

    if (expectedBuffer.length !== suppliedBuffer.length) {
        return false;
    }

    return timingSafeEqual(expectedBuffer, suppliedBuffer);
}
